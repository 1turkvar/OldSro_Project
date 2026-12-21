// VC8 offline test. Use a private directory with Wheel.cfg next to this executable.
#include <windows.h>
#include <assert.h>
#include <string>
#include "../../SilkroadOnline/Wheel.h"
#include "../../SilkroadOnline/Server/SR_GameServer/WheelRules.h"

enum { ENCHANT_ERR_WRONG_ITEM=2, ENCHANT_ERR_MAGIC_DEGREE=3,
    ENCHANT_ERR_MAGOPT_UNAVAILABLE=4, ENCHANT_ERR_MAX_VALUE=5,
    MAGPARAM_ATHA=1,MAGPARAM_ASTR,MAGPARAM_SOLI,MAGPARAM_LUCK,MAGPARAM_APE,
    MAGPARAM_REP,MAGPARAM_DURA,ENCHANT_MAX_PARAM_VALUE=1700 };
struct RefObjItem { int MaxMagicOptCount,Rarity,ItemClass; };
struct CInstanceItem
{
    enum { s_TableInfo=1 };
    BYTE MagParamNum;
    __int64 MagParam[12];
    RefObjItem* m_pRefObj;
    void SetMagParam(int i,__int64 value) { assert(i>=0 && i<12); MagParam[i]=value; }
};
struct CGItem
{
    CInstanceItem rec;
    int degree;
    int GetDegree() {return degree;}
    int GetRentType() {return 0;}
    CInstanceItem* GetRecord() {return &rec;}
};
static int roll=3;
struct mfunc_desc { DWORD m_dwCode; DWORD Random() {return roll;} };
struct RefMagicOptLevel
{
    mfunc_desc* pDesc;
    WORD ID;
    bool CountApplicableParams(RefObjItem*) {return true;}
};
typedef RefMagicOptLevel RefMagicOptGroupByName;
static mfunc_desc desc[32];
static RefMagicOptLevel levels[32];
static std::string keys[32];
struct Table
{
    RefMagicOptLevel* FindMagicOptByCodeName(std::string key)
    {
        for(int k=0;k<4;++k)
            if(key==Wheel::NamesA[k]) return &levels[k+1];
        for (int i=8;i<32;++i)
            if (keys[i].empty() || keys[i]==key)
            {
                keys[i]=key; levels[i].ID=(WORD)i; levels[i].pDesc=&desc[i];
                return &levels[i];
            }
        return NULL;
    }
    mfunc_desc* FindMagicOption(WORD id,void*) {return id<32 ? &desc[id] : NULL;}
};
Table& GameRef_GetMagicOpt() {static Table t; return t;}
RefMagicOptLevel* MagOptEachLevel_FindByID(RefMagicOptLevel* p,int d) {return d==7 ? p : NULL;}
RefObjItem* GetRefItem(CGItem* p) {return p->rec.m_pRefObj;}
static WORD tid;
WORD GetTypeID(CGItem*) {return tid;}
void DBRecord_SetColumn(CInstanceItem*,int,BYTE& field,BYTE value,int) {field=value;}
void LogPrintf(int,const char*) {}
#include "../../SilkroadOnline/Server/SR_GameServer/WheelEnchant.inl"

int main()
{
    Wheel::Rules r;
    assert(ReadWheelRules(r) && r.degree==7);
    FILE* bad=tmpfile();
    assert(bad);
    fputs("Degree=13\nMax=9,10,12\n",bad);
    rewind(bad);
    assert(!Wheel::Parse(bad,r) && r.degree==7);
    fclose(bad);
    for (int i=1;i<=7;++i) desc[i].m_dwCode=i;
    const DWORD codes[]={0x61746861,0x736f6c69,0x6c75636b,0x61737472};
    for(int k=0;k<4;++k)
    {
        desc[k+1].m_dwCode=codes[k];
        levels[k+1].ID=(WORD)(k+1);
        levels[k+1].pDesc=&desc[k+1];
    }
    srand(79);
    const int types[]={6,4,1,2,3,9,10,11,5,12};
    int tests=0;
    for (int type=0;type<10;++type)
    for (int slot=1;slot<=6;++slot)
    for (int tier=0;tier<3;++tier)
    {
        if (Wheel::Group(types[type],slot)<0) continue;
        tid=(WORD)((types[type]<<7)|(slot<<11));
        RefObjItem ref={9,2,19+tier};
        CGItem obj={0}; obj.rec.m_pRefObj=&ref; obj.degree=7;
        assert(ApplyWheel(&obj,2)!=1 && ApplyWheel(&obj,3)!=1);
        obj.rec.MagParamNum=4;
        for (int i=0;i<4;++i) obj.rec.MagParam[i]=((__int64)6<<32)|(i+1);
        obj.degree=8;
        assert(ApplyWheel(&obj,1)==ENCHANT_ERR_MAGIC_DEGREE);
        obj.degree=7;
        roll=3;
        assert(ApplyWheel(&obj,1)==1);
        int n=obj.rec.MagParamNum;
        assert(n>=3 && n<=12 && ref.MaxMagicOptCount==9);
        assert(ApplyWheel(&obj,2)==1 && obj.rec.MagParamNum==n);
        CGItem before=obj;
        roll=1701;
        assert(ApplyWheel(&obj,1)!=1 && !memcmp(&obj,&before,sizeof(obj)));
        roll=4;
        Wheel::Detail d;
        Wheel::Result plan;
        assert(ApplyWheel(&obj,3,&d,&plan)==1 && !memcmp(&obj,&before,sizeof(obj)));
        assert(d.mode==2 && !strncmp(d.name,"MATTR_",6) && d.before==3 && d.after==4);
        assert(plan.count==n);
        assert(ApplyWheel(&obj,3,&d)==1 && obj.rec.MagParamNum==n);
        assert(d.before==3 && d.after==4);
        int changes=0;
        for (int i=0;i<n;++i)
        {
            assert((DWORD)obj.rec.MagParam[i]==(DWORD)before.rec.MagParam[i]);
            if(i==0) assert(obj.rec.MagParam[0]==(Wheel::Marker|0xdb6));
            if (obj.rec.MagParam[i]!=before.rec.MagParam[i]) ++changes;
        }
        assert(changes==1);
        ++tests;
    }
    {
        tid=(WORD)(6<<7);
        RefObjItem ref={9,0,19};
        CGItem item={0};
        item.degree=7;
        item.rec.m_pRefObj=&ref;
        item.rec.MagParamNum=7;
        WORD str=GameRef_GetMagicOpt().FindMagicOptByCodeName("MATTR_STR")->ID;
        for(int j=0;j<7;++j) item.rec.MagParam[j]=((__int64)4<<32)|str;
        Wheel::Result plan;
        Wheel::Detail detail;
        for(int n=0;n<100;++n)
            assert(ApplyWheel(&item,1,&detail,&plan)==1 && plan.count>=8 && plan.count<=10);
        item.rec.MagParamNum=10;
        for(int j=7;j<10;++j) item.rec.MagParam[j]=((__int64)4<<32)|str;
        assert(ApplyWheel(&item,1,&detail,&plan)!=1);
        item.rec.MagParamNum=2;
        for(int j=0;j<2;++j) item.rec.MagParam[j]|=Wheel::Tag;
        roll=4;
        assert(ApplyWheel(&item,3,&detail,&plan)==1 && detail.mode==2 &&
            !strcmp(detail.name,"MATTR_STR") && detail.before==4 && detail.after==4);
        assert(plan.rows[0]==Wheel::Marker && plan.count==3);
        assert((plan.rows[1]|Wheel::Tag)==item.rec.MagParam[0] && (plan.rows[2]|Wheel::Tag)==item.rec.MagParam[1]);
        roll=5;
        assert(ApplyWheel(&item,3,&detail,&plan)==1 && detail.before==4 && detail.after==5);
        assert(((plan.rows[1]|Wheel::Tag)!=item.rec.MagParam[0])!=((plan.rows[2]|Wheel::Tag)!=item.rec.MagParam[1]));
        ref.Rarity=2;
        ref.ItemClass=21;
        item.rec.MagParamNum=4;
        for(int j=0;j<4;++j) item.rec.MagParam[j]=((__int64)(j+1)<<32)|(j+1);
        CGItem saved=item;
        // A full legacy item: eight tagged lines and four physical protections.
        CGItem legacy=item;
        legacy.rec.MagParamNum=12;
        for(int j=0;j<8;++j) legacy.rec.MagParam[j]=((__int64)5<<32)|Wheel::Tag|str;
        for(int j=0;j<4;++j) legacy.rec.MagParam[8+j]=item.rec.MagParam[j];
        CGItem original=legacy;
        assert(ApplyWheel(&legacy,3,&detail,&plan)==1 && plan.count==9);
        assert(!memcmp(&legacy,&original,sizeof(legacy)));
        assert(plan.rows[0]==(Wheel::Marker|0x8d1));
        for(int j=1;j<=8;++j) assert(plan.rows[j]==(((__int64)5<<32)|str));
        for(int j=9;j<12;++j) assert(!plan.rows[j]);
        assert(ApplyWheel(&legacy,2)==1 && legacy.rec.MagParamNum==9);
        assert(legacy.rec.MagParam[0]==(Wheel::Marker|0x8d1));
        for(unsigned bits=0;bits<4096;++bits)
        {
            Wheel::Raw raw=Wheel::Marker|bits;
            for(int field=0;field<4;++field)
            {
                Wheel::Raw changed=raw;
                assert(Wheel::Read(raw,field)==((bits>>(field*3))&7));
                assert(Wheel::Put(changed,field,0));
                assert(changed==(raw & ~(7ui64<<(field*3))));
            }
        }
        puts("PASS legacy 8+4 conversion, all 4096 headers and 16384 field removals");
        item.rec.MagParam[1]=item.rec.MagParam[0];
        assert(ApplyWheel(&item,1,&detail,&plan)!=1);
        item=saved;
        item.rec.MagParam[0]=((__int64)8<<32)|1;
        assert(ApplyWheel(&item,1,&detail,&plan)!=1);
        item=saved;
        for(int attempt=0;attempt<50000;++attempt)
        {
            assert(ApplyWheel(&item,1,&detail,&plan)==1);
            if(plan.count==12) break;
        }
        assert(plan.count==12 && !memcmp(&item,&saved,sizeof(item)));
        assert(plan.rows[0]==(Wheel::Marker|0x8d1));
        item.rec.MagParamNum=12;
        memcpy(item.rec.MagParam,plan.rows,sizeof(plan.rows));
        assert(ApplyWheel(&item,2)==1 && item.rec.MagParamNum==12);
        roll=6;
        assert(ApplyWheel(&item,3)==1 && item.rec.MagParamNum==12);
        assert(item.rec.MagParam[0]==(Wheel::Marker|0x8d1));
        Wheel::Raw h=item.rec.MagParam[0];
        for(int k=0;k<4;++k)
        {
            assert(Wheel::Read(h,k)==k+1);
            assert(Wheel::Put(h,k,0) && !Wheel::Read(h,k));
            assert(Wheel::Put(h,k,k+1) && h==item.rec.MagParam[0]);
        }
        assert(!Wheel::Put(h,0,8) && !Wheel::Put(h,4,1));
        DWORD total=6;
        for(int i=1;i<=11;++i) item.rec.MagParam[i]=((__int64)6<<32)|str;
        assert(!Wheel::Total(item.rec.MagParam,12,0,total));
        assert(Wheel::Total(item.rec.MagParam,12,1,total) && total==66);
        assert(!Wheel::Total(item.rec.MagParam,12,2,total));
        puts("PASS packed 11+4 Fate Fortune Pen, field isolation, duplicate and overflow rejection");
        puts("PASS first Fate, cap, duplicate STR, unchanged Pen");
    }
    __int64 rows[]={((__int64)2<<32)|Wheel::Tag|68,((__int64)4<<32)|Wheel::Tag|68};
    DWORD v=2;
    assert(Wheel::Total(rows,2,0,v) && v==6 && !Wheel::Total(rows,2,1,v));
    for (int t=0;t<3;++t)
    {
        int hits=0;
        for (int i=0;i<100000;++i)
        {
            int n=Wheel::Count(r,t,1,0,0);
            assert(n>=2 && n<=9+t);
            if (n==9+t) ++hits;
        }
        printf("tier %d max hits %d/100000\n",t,hits);
        assert(hits>0);
    }
    assert(Wheel::Count(r,2,2,11,4)==0);
    assert(r.limit[3]==r.limit[0] && !memcmp(r.lines[3],r.lines[0],sizeof(r.lines[0])));
    memset(r.lines[2],0,sizeof(r.lines[2]));
    r.lines[2][1]=10000;
    assert(Wheel::Count(r,2,1,7,4,true)==7);
    assert(Wheel::Count(r,2,1,7,4,false)==2);
    assert(Wheel::Count(r,2,1,9,4,true)==0);
    r.limit[2]=2;
    assert(Wheel::Count(r,2,1,0,0)==2);
    FILE* source=fopen("Wheel.cfg","rt");
    assert(source);
    std::string config;
    char buf[512];
    while (fgets(buf,sizeof(buf),source)) config+=buf;
    fclose(source);
    for (int mode=0;mode<4;++mode)
    {
        std::string changed=config;
        changed.replace(changed.find("Degree=7"),8,"Degree=8");
        if (mode==1) changed.replace(changed.find("3050"),4,"3051");
        if (mode==2) changed.replace(changed.find("Max=9"),5,"Max=12");
        if (mode==3) changed.replace(changed.find("Weapon=2000"),11,"Weapon=-100");
        FILE* input=tmpfile();
        assert(input);
        fputs(changed.c_str(),input);
        rewind(input);
        Wheel::Rules original=r;
        assert(Wheel::Parse(input,r)==(mode==0));
        if (mode) assert(!memcmp(&original,&r,sizeof(r)));
        assert(r.degree==8);
        fclose(input);
    }
    assert(!Wheel::Kind("ITEM_ETC_ARCHEMY_MAGICSTONE_STR_07"));
    assert(Wheel::Kind("ITEM_ETC_WHEEL_FATE")==1);
    assert(Wheel::Kind("ITEM_ETC_WHEEL_FORTUNE")==2);
    assert(Wheel::Kind("ITEM_ETC_WHEEL_PEN")==3);
    printf("PASS %d cases\n",tests);
}
