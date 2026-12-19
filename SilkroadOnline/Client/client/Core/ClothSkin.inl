// Runtime batches own the cache lifetime through ReleaseCpuBuffers.
// Only non-simulated LODs are eligible. Keep the last CPU-side palette
// so entering physics or falling back never requires a GPU readback.
namespace ClothSkin
{
    struct Entry
    {
        SCRTGeometryBatchElem* batch;
        IDirect3DVertexBuffer9* vb;
        Palette palette;
        D3DXMATRIX pose[Palette::Capacity];
        bool active;
        Entry* next;
    };

    static Entry* heads[1024];
    static Entry*& Find(SCRTGeometryBatchElem* batch)
    {
        Entry** link = &heads[((DWORD_PTR)batch >> 4) & 1023];
        while (*link && (*link)->batch != batch) link = &(*link)->next;
        return *link;
    }

    void Release(SCRTGeometryBatchElem* batch)
    {
        Entry*& link = Find(batch);
        Entry* e = link;
        if (!e) return;
        link = e->next;
        if (e->vb) e->vb->Release();
        delete e;
    }

    void Restore(SCRTGeometryBatchElem* batch)
    {
        Entry* e = Find(batch);
        if (!e || !e->active) return;
        e->active = false;
        const D3DXMATRIX* saved[256] = {0};
        for (unsigned i=0; i<e->palette.count; ++i)
            saved[e->palette.bones[i]] = e->pose+i;
        for (size_t i=0; i<batch->meshes.size(); ++i)
        {
            CRTMeshDynamic* mesh = static_cast<CRTMeshDynamic*>(batch->meshes[i]);
            if (!mesh->m_field10) continue;
            BlendClothPose(mesh, &mesh->m_primitive->m_meshBlock,
                reinterpret_cast<MeshBlockVertex*>(batch->vertexBuffer), NULL, FALSE, saved);
        }
    }

    void Reset()
    {
        for (unsigned i=0; i<1024; ++i)
            while (heads[i])
            {
                SCRTGeometryBatchElem* batch = heads[i]->batch;
                Restore(batch);
                Release(batch);
            }
    }

    static bool Build(Entry& e)
    {
        SCRTGeometryBatchElem* b = e.batch;
        const unsigned count = b->usedVertexCount;
        IDirect3DVertexBuffer9* vb = NULL;
        if (FAILED(g_GlobalObj.m_pDevice->CreateVertexBuffer(count*sizeof(Vertex),
            D3DUSAGE_WRITEONLY, 0, D3DPOOL_MANAGED, &vb, NULL))) return false;
        void* dest = NULL;
        if (FAILED(vb->Lock(0,0,&dest,0))) { vb->Release(); return false; }
        Vertex* out = static_cast<Vertex*>(dest);
        unsigned written = 0;
        bool ok = true;
        for (size_t i=0; ok && i<b->meshes.size(); ++i)
        {
            CRTMeshDynamic* mesh = static_cast<CRTMeshDynamic*>(b->meshes[i]);
            if (!mesh->m_field10) continue;
            const CPrimMesh* prim = mesh->m_primitive;
            const MeshBlock& block = prim->m_meshBlock;
            const size_t n = block.m_verts.size();
            if (block.m_state != 2 || !n || n > count-written || block.m_skin.size()!=n ||
                prim->m_vec8.size()!=n || prim->m_vec44.size()!=n || mesh->m_dynVertices.size()!=n ||
                (unsigned)mesh->m_field0C!=written)
            {
                ok = false;
                break;
            }
            for (size_t j=0; j<n; ++j)
            {
                const MeshBlockSkin& skin = block.m_skin[j];
                Vertex& v = out[written++];
                if (!e.palette.Encode(v,(BYTE)skin.bone[0],(BYTE)skin.bone[1],skin.weight0))
                {
                    ok = false;
                    break;
                }
                memcpy(v.pos,prim->m_vec44[j].pos,sizeof(v.pos));
                memcpy(v.normal,prim->m_vec44[j].normal,sizeof(v.normal));
                memcpy(v.uv,block.m_verts[j].uv,sizeof(v.uv));
            }
        }
        if (FAILED(vb->Unlock()) || !ok || written!=count)
        {
            vb->Release();
            return false;
        }
        e.vb = vb;
        return true;
    }

    static bool Prepare(SCRTGeometryBatchElem* b, CRTBranch* branch)
    {
        if (!branch || !b->vertexBuffer || b->usedVertexCount<=0 || b->usedVertexCount>65535 ||
            b->usedIndexCount<=0 || !g_GlobalObj.m_pDevice || g_GlobalObj.IsSoftwareSkinning() ||
            !(VertexPath::Current().flags & D3DCREATE_HARDWARE_VERTEXPROCESSING)) return false;
        Entry*& link = Find(b);
        if (!link)
        {
            Entry* created = new (std::nothrow) Entry;
            if (!created) return false;
            created->batch=b;
            created->next=NULL;
            created->active=false;
            created->vb=NULL;
            memset(&created->palette,0,sizeof(created->palette));
            link=created;
            Build(*created);
        }
        Entry& e=*link;
        if (!e.vb || e.palette.count>(unsigned)g_GlobalObj.m_nMaxSkinBones) return false;
        const D3DXMATRIX* sources[Palette::Capacity];
        for (unsigned i=0; i<e.palette.count; ++i)
        {
            sources[i]=GetBoneBlendMatrix(branch,e.palette.bones[i]);
            if (!sources[i]) return false;
        }
        for (unsigned i=0; i<e.palette.count; ++i) e.pose[i]=*sources[i];
        e.active=true;
        return true;
    }

    bool Bind(SCRTGeometryBatchElem* batch)
    {
        Entry* e=Find(batch);
        if (!e || !e->active) return false;
        float rows[Palette::Capacity*12];
        for (unsigned i=0; i<e->palette.count; ++i)
            CrowdRender::PackBone(rows+i*12,e->pose[i]);
        IDirect3DDevice9* d=g_GlobalObj.m_pDevice;
        if (FAILED(d->SetVertexShaderConstantF(CObjRendererVS::VSC_BONE_MATRICES,rows,e->palette.count*3)) ||
            FAILED(d->SetStreamSource(0,e->vb,0,sizeof(Vertex))))
        {
            Restore(batch);
            return false;
        }
        return true;
    }
}
