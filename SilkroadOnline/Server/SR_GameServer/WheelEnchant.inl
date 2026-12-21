// Included inside the enchant translation unit's anonymous namespace.
bool ReadWheelRules(Wheel::Rules& rules)
{
    static volatile LONG busy=0;
    static Wheel::Rules last={0};
    if (InterlockedCompareExchange(&busy,1,0)) return false;
    char path[MAX_PATH];
    DWORD len=GetModuleFileNameA(NULL,path,MAX_PATH);
    char* file=len && len<MAX_PATH ? strrchr(path,'\\') : NULL;
    bool ok=false;
    if (file && file-path+sizeof("\\Wheel.cfg")<=MAX_PATH)
    {
        memcpy(file+1,"Wheel.cfg",sizeof("Wheel.cfg"));
        FILE* f=NULL;
        fopen_s(&f,path,"rt");
        if (f)
        {
            if (!Wheel::Parse(f,last))
                LogPrintf(0x2000001,"Wheel.cfg invalid, keeping previous rules");
            fclose(f);
            rules=last;
            ok=rules.degree!=0;
        }
    }
    InterlockedExchange(&busy,0);
    return ok;
}

WORD ApplyWheel(CGItem* target, int kind, Wheel::Detail* detail=NULL, Wheel::Result* staged=NULL)
{
    Wheel::Rules rules;
    if (!ReadWheelRules(rules)) return ENCHANT_ERR_WRONG_ITEM;
    if (target->GetDegree()!=rules.degree) return ENCHANT_ERR_MAGIC_DEGREE;
    const RefObjItem* ref=GetRefItem(target);
    CInstanceItem* rec=target->GetRecord();
    WORD tid=GetTypeID(target);
    int group=Wheel::Group((tid>>7)&15,tid>>11);
    if (group<0 || !ref->MaxMagicOptCount || rec->MagParamNum>12 || target->GetRentType())
        return ENCHANT_ERR_WRONG_ITEM;
    int tier=ref->Rarity && ref->ItemClass ? (ref->ItemClass-1)%3 : 3;
    static const char* const names[9][9]={
        {"STR","INT","DUR","HR","EVADE_BLOCK","CRITICAL"},
        {"STR","INT","DUR","EVADE_CRITICAL","BLOCKRATE"},
        {"STR","INT","DUR","ER","HP","MP"},
        {"STR","INT","DUR","ER","HP","MP","REGENHPMP"},
        {"STR","INT","DUR","ER","HP","MP"},
        {"STR","INT","DUR","ER"},
        {"STR","INT","RESIST_FROSTBITE","RESIST_BURN","RESIST_ESHOCK","RESIST_POISON","RESIST_ZOMBIE","RESIST_CSMP","RESIST_SLEEP"},
        {"STR","INT","RESIST_FROSTBITE","RESIST_BURN","RESIST_ESHOCK","RESIST_POISON","RESIST_ZOMBIE","RESIST_STUN"},
        {"STR","INT","RESIST_FROSTBITE","RESIST_BURN","RESIST_ESHOCK","RESIST_POISON","RESIST_ZOMBIE","RESIST_DISEASE","RESIST_FEAR"}
    };
    RefMagicOptLevel* options[9]={0};
    int weights[9]={0};
    int size=Wheel::Sizes[group];
    for (int i=0;i<size;++i)
    {
        std::string name=std::string("MATTR_")+names[group][i];
        RefMagicOptGroupByName* g=GameRef_GetMagicOpt().FindMagicOptByCodeName(name);
        RefMagicOptLevel* level=g ? MagOptEachLevel_FindByID(g,rules.degree) : NULL;
        if (!level || !level->pDesc || !level->ID || !level->CountApplicableParams(rec->m_pRefObj))
            continue;
        options[i]=level;
        weights[i]=rules.weights[group][i];
    }
    __int64 kept[12], result[12];
    int keep=0,previous=0,ordinary=0;
    bool first=!Wheel::Active(rec->MagParam,rec->MagParamNum);
    if (first && kind!=1) return ENCHANT_ERR_WRONG_ITEM;
    bool packed=Wheel::Packed(rec->MagParam,rec->MagParamNum);
    Wheel::Raw header=packed ? rec->MagParam[0] : Wheel::Marker;
    for (int i=packed?1:0;i<rec->MagParamNum;++i)
    {
        Wheel::Raw raw=rec->MagParam[i];
        bool tagged=Wheel::Tagged((DWORD)raw);
        if ((packed && tagged) || (!tagged && HIWORD((DWORD)raw))) return ENCHANT_ERR_WRONG_ITEM;
        mfunc_desc* desc=GameRef_GetMagicOpt().FindMagicOption((WORD)raw,NULL);
        if (!desc) return ENCHANT_ERR_WRONG_ITEM;
        DWORD code=desc->m_dwCode;
        int field=Wheel::Field(code);
        if(field>=0)
        {
            // The header stores counts only, so the original ID must be
            // recoverable from the type and the target degree.
            RefMagicOptGroupByName* groupRef=GameRef_GetMagicOpt().FindMagicOptByCodeName(
                std::string(Wheel::NamesA[field]));
            RefMagicOptLevel* level=groupRef ? MagOptEachLevel_FindByID(groupRef,rules.degree) : NULL;
            if(packed || tagged || !level || level->ID!=(WORD)raw || !(raw>>32) ||
               Wheel::Read(header,field) || !Wheel::Put(header,field,(DWORD)(raw>>32)))
                return ENCHANT_ERR_WRONG_ITEM;
        }
        else if(!tagged && (code==MAGPARAM_APE || code==MAGPARAM_REP ||
            code==MAGPARAM_DURA || code==0x6E726570 || code==0x7265696E))
            kept[keep++]=raw;
        else if(tagged || packed)
        {
            if(i!=previous+(packed?1:0)) return ENCHANT_ERR_WRONG_ITEM;
            bool valid=false;
            for(int j=0;j<size;++j)
                if(options[j] && options[j]->ID==(WORD)raw) valid=true;
            if(!valid || (raw>>32)>ENCHANT_MAX_PARAM_VALUE) return ENCHANT_ERR_WRONG_ITEM;
            result[previous++]=raw & 0xffffffff0000ffffui64;
        }
        else if(kind==1) ++ordinary;
        else return ENCHANT_ERR_WRONG_ITEM;
    }
    int count=Wheel::Count(rules,tier,kind,previous+ordinary,keep+1,first);
    if (!count) return ENCHANT_ERR_MAGOPT_UNAVAILABLE;
    int pick=kind==3 ? rand()%count : -1;
    for (int i=0;i<count;++i)
    {
        int index=-1;
        if (kind==3)
        {
            if (i!=pick) continue;
            for (int j=0;j<size;++j)
                if (options[j] && options[j]->ID==(WORD)result[i]) index=j;
        }
        else index=Wheel::Draw(weights,size);
        if (index<0) return ENCHANT_ERR_MAGOPT_UNAVAILABLE;
        DWORD value=options[index]->pDesc->Random();
        if (value<1) value=1;
        if (value>ENCHANT_MAX_PARAM_VALUE) return ENCHANT_ERR_MAX_VALUE;
        if (kind==3 && detail)
        {
            detail->mode=2;
            sprintf_s(detail->name,sizeof(detail->name),"MATTR_%s",names[group][index]);
            detail->before=(DWORD)(result[i]>>32);
            detail->after=value;
        }
        result[i]=((__int64)value<<32) | (WORD)options[index]->ID;
    }
    memmove(result+1,result,count*sizeof(result[0]));
    result[0]=header;
    ++count;
    for (int i=0;i<keep;++i) result[count++]=kept[i];
    if (staged)
    {
        staged->count=(BYTE)count;
        memset(staged->rows,0,sizeof(staged->rows));
        memcpy(staged->rows,result,count*sizeof(result[0]));
        return 1;
    }
    for (int i=0;i<count || i<rec->MagParamNum;++i)
        rec->SetMagParam(i,i<count ? result[i] : 0);
    DBRecord_SetColumn(rec,CInstanceItem::s_TableInfo,rec->MagParamNum,(BYTE)count,5);
    return 1;
}
