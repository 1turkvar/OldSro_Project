// Included in SInstanceStream. Stack-owned on the render thread. Only DrawSkinGroups
// shares this scope: its material callbacks leave streams, shaders, c0 and c32+ alone.
// Other draws use a one-draw scope. Get* references live until Restore, never past Reset.
struct DrawState
{
    struct Bindings
    {
        IDirect3DVertexShader9* vs;
        IDirect3DPixelShader9* ps;
        IDirect3DVertexDeclaration9* decl;
        IDirect3DIndexBuffer9* ib;
        IDirect3DVertexBuffer9* vb[2];
        UINT offset[2], stride[2], freq[2];
        float mode[16], pixel[8];
    } saved, current;
    IDirect3DDevice9* device;
    SInstanceStream* owner;
    UINT registers, boneRows;
    float bones[MAX_ROWS * 4];
    BonePalette::Registers activePalette;
    bool pixel, captured;
    DWORD fog, fogColor;
    bool fogKnown, materialKnown, textured;
    DWORD colorOp;

    DrawState() : device(NULL), owner(NULL), registers(0), boneRows(0), pixel(false),
        captured(false), fogKnown(false), materialKnown(false) {}
    ~DrawState() { Restore(); }

    void Material(bool present, DWORD op)
    {
        materialKnown = true;
        textured = present;
        colorOp = op;
    }

    bool Begin(SInstanceStream& stream, IDirect3DDevice9* d, UINT n, bool usePixel)
    {
        if (captured)
        {
            if (device != d || owner != &stream || registers != n || pixel != usePixel) return false;
            // Two frequencies, two streams, IB, VS, PS, declaration, VS c0, optional PS c0.
            const unsigned pairs = pixel ? 10 : 9;
            owner->stateGets += pairs;
            owner->stateSets += pairs;
            ++owner->stateReuses;
            return true;
        }
        device = d;
        owner = &stream;
        registers = n;
        pixel = usePixel;
        ZeroMemory(&saved,sizeof(saved));
        captured = SUCCEEDED(d->GetStreamSourceFreq(0,&saved.freq[0])) && saved.freq[0]==1 &&
            SUCCEEDED(d->GetStreamSourceFreq(1,&saved.freq[1])) && saved.freq[1]==1 &&
            SUCCEEDED(d->GetStreamSource(0,&saved.vb[0],&saved.offset[0],&saved.stride[0])) &&
            SUCCEEDED(d->GetStreamSource(1,&saved.vb[1],&saved.offset[1],&saved.stride[1])) &&
            SUCCEEDED(d->GetIndices(&saved.ib)) && SUCCEEDED(d->GetVertexShader(&saved.vs)) &&
            SUCCEEDED(d->GetPixelShader(&saved.ps)) && SUCCEEDED(d->GetVertexDeclaration(&saved.decl)) &&
            SUCCEEDED(d->GetVertexShaderConstantF(0,saved.mode,n)) &&
            (!pixel || SUCCEEDED(d->GetPixelShaderConstantF(0,saved.pixel,2)));
        if (!captured)
        {
            Restore();
            return false;
        }
        current = saved;
        return true;
    }

    void Restore()
    {
        if (!device) return;
        if (captured)
        {
            bool ok = true;
            ok &= SUCCEEDED(device->SetStreamSourceFreq(1,saved.freq[1]));
            ok &= SUCCEEDED(device->SetStreamSourceFreq(0,saved.freq[0]));
            for (int i=1; i>=0; --i)
                ok &= SUCCEEDED(device->SetStreamSource(i,saved.vb[i],saved.offset[i],saved.stride[i]));
            ok &= SUCCEEDED(device->SetIndices(saved.ib));
            ok &= SUCCEEDED(device->SetVertexShaderConstantF(0,saved.mode,registers));
            if (boneRows) ok &= SUCCEEDED(device->SetVertexShaderConstantF(FIRST_ROW,bones,boneRows));
            if (pixel) ok &= SUCCEEDED(device->SetPixelShaderConstantF(0,saved.pixel,2));
            ok &= SUCCEEDED(device->SetPixelShader(saved.ps));
            ok &= SUCCEEDED(device->SetVertexShader(saved.vs));
            ok &= SUCCEEDED(device->SetVertexDeclaration(saved.decl));
            if (!ok) owner->enabled = false;
        }
        Drop(saved.vb[0]); Drop(saved.vb[1]); Drop(saved.ib);
        Drop(saved.vs); Drop(saved.ps); Drop(saved.decl);
        device = NULL;
        captured = fogKnown = materialKnown = false;
        boneRows = 0;
        activePalette.valid = 0;
    }

    bool Palette(const float* data, UINT rows)
    {
        // Capture only the untouched tail on a larger subsequent upload.
        if (rows > boneRows)
        {
            if (FAILED(device->GetVertexShaderConstantF(FIRST_ROW+boneRows,bones+4*boneRows,rows-boneRows)))
                return false;
        }
        else ++owner->stateGets;
        if (boneRows) ++owner->stateSets;
        if (rows > boneRows) boneRows = rows;
        const unsigned before = BonePalette::Counters().savedRows;
        const bool ok = activePalette.Upload(device,FIRST_ROW,data,rows / 3);
        if (ok && PerformancePanel::MeasuringModel())
            PerformancePanel::cpuGroups.ticks[PerformancePanel::PoseConstBytes] +=
                (rows - (BonePalette::Counters().savedRows - before)) * 16;
        return ok;
    }

    bool Pixel(const float* values)
    {
        if (!memcmp(current.pixel,values,sizeof(current.pixel))) { ++owner->stateSets; return true; }
        if (FAILED(device->SetPixelShaderConstantF(0,values,2))) return false;
        memcpy(current.pixel,values,sizeof(current.pixel));
        return true;
    }

    bool MeshPixel(float op)
    {
        if (!fogKnown)
        {
            if (FAILED(device->GetRenderState(D3DRS_FOGENABLE,&fog)) ||
                FAILED(device->GetRenderState(D3DRS_FOGCOLOR,&fogColor))) return false;
            fogKnown = true;
        }
        else owner->stateGets += 2;
        if (materialKnown) owner->stateGets += 2;
        else
        {
            IDirect3DBaseTexture9* tex = NULL;
            if (FAILED(device->GetTextureStageState(0,D3DTSS_COLOROP,&colorOp)) ||
                FAILED(device->GetTexture(0,&tex))) return false;
            textured = tex != NULL;
            Drop(tex);
        }
        const float values[8] = {
            ((fogColor>>16)&255)/255.0f, ((fogColor>>8)&255)/255.0f, (fogColor&255)/255.0f,
            fog ? 1.0f : 0.0f, textured ? 1.0f : 0.0f,
            colorOp==D3DTOP_MODULATE2X ? 2.0f : 1.0f, op, 0
        };
        return Pixel(values);
    }

    bool Stream(UINT i, IDirect3DVertexBuffer9* vb, UINT offset, UINT stride)
    {
        if (current.vb[i]==vb && current.offset[i]==offset && current.stride[i]==stride)
        {
            ++owner->stateSets;
            return true;
        }
        if (FAILED(device->SetStreamSource(i,vb,offset,stride))) return false;
        current.vb[i]=vb; current.offset[i]=offset; current.stride[i]=stride;
        return true;
    }

    bool Bind(IDirect3DVertexDeclaration9* decl, IDirect3DVertexShader9* vs,
              IDirect3DPixelShader9* ps, const float* mode, IDirect3DIndexBuffer9* ib,
              IDirect3DVertexBuffer9* vb, UINT size, UINT start, UINT stride, UINT count)
    {
        if (current.decl==decl) ++owner->stateSets;
        else if (FAILED(device->SetVertexDeclaration(decl))) return false;
        current.decl = decl;
        if (current.vs==vs) ++owner->stateSets;
        else if (FAILED(device->SetVertexShader(vs))) return false;
        current.vs = vs;
        if (current.ps==ps) ++owner->stateSets;
        else if (FAILED(device->SetPixelShader(ps))) return false;
        current.ps = ps;
        const UINT bytes = registers*4*sizeof(float);
        if (!memcmp(current.mode,mode,bytes)) ++owner->stateSets;
        else
        {
            if (FAILED(device->SetVertexShaderConstantF(0,mode,registers))) return false;
            memcpy(current.mode,mode,bytes);
        }
        if (current.ib==ib) ++owner->stateSets;
        else if (FAILED(device->SetIndices(ib))) return false;
        current.ib = ib;
        if (!Stream(0,vb,0,size) || !Stream(1,owner->data,start,stride)) return false;
        const UINT freq[2] = {D3DSTREAMSOURCE_INDEXEDDATA | count,D3DSTREAMSOURCE_INSTANCEDATA | 1u};
        for (unsigned i=0; i<2; ++i)
        {
            if (current.freq[i]==freq[i]) ++owner->stateSets;
            else if (FAILED(device->SetStreamSourceFreq(i,freq[i]))) return false;
            current.freq[i]=freq[i];
        }
        return true;
    }
private:
    DrawState(const DrawState&);
    DrawState& operator=(const DrawState&);
};
