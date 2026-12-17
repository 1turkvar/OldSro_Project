// VC8 x86 standalone exercise of the GameServer diagnostic helpers.
#include <windows.h>
#include <assert.h>
#include <stdio.h>
#include <stdarg.h>
#include <string>
#include <list>
#include <set>

static char line[1024];
static int records;
enum { GLOG_INFO, SKILLPTR_ovl2 };
void GameLog_Write(int, const char* tag, const char* fmt, ...)
{
    assert(!strcmp(tag, "BuffOverlap"));
    va_list args;
    va_start(args, fmt);
    int n = _vsnprintf(line, sizeof(line), fmt, args);
    va_end(args);
    assert(n > 0 && n < sizeof(line));
    ++records;
}
struct RefSkill {
    DWORD ID, Basic_Level, GroupID, Action_Overlap, extra;
    std::string Basic_Code;
};
typedef RefSkill CSkillData;
const RefSkill* Row(const CSkillData* s) { return s; }
const DWORD* SkillData_Ptr(const CSkillData* s,int) { return s->extra ? &s->extra : NULL; }
DWORD SkillData_GetOverlap(const CSkillData* s) { return s->Action_Overlap; }
struct CSkillAction { CSkillData* skill; };
BYTE* Data_Ptr(BYTE* a,int) { return (BYTE*)((CSkillAction*)a)->skill; }
const CSkillData* Actor_Skill(BYTE* a) { return (CSkillData*)a; }
struct ITimedJobCommonData {
    int category, id, d1, d2;
    int GetCategory(){return category;}
    int GetJobID(){return id;}
    int GetData1(){return d1;}
    int GetData2(){return d2;}
};
struct CTimedJob {
    ITimedJobCommonData data;
    ITimedJobCommonData* GetRecord(){return &data;}
};
struct CTimedJobManager { std::set<CTimedJob*> m_setJobs; };
struct CGObj {
    DWORD m_dwGameID;
    bool IsPC(){return true;}
    DWORD GetRefObjID(){return 81;}
    const char* GetCodeName(){return "TEST_ITEM";}
};
CGObj* GObj_Cast(CGObj* o){return o;}
struct CGItemExpendable:CGObj {};
struct CGObjChar:CGObj {};
struct CGObjPC:CGObjChar {
    DWORD GetCharID(){return 10;}
    CTimedJobManager jobs;
    CTimedJobManager* vf374(){return &jobs;}
    float m_fDropRate;
};
struct CGCharSkillBlock {
    typedef std::list<CSkillAction*> ActionList;
    ActionList m_listBuff;
    CGObjChar* m_pOwner;
    CSkillAction* m_pCasting;
    unsigned __int64 m_aqwOverlap[4];
};
#include "BuffOverlapTrace.inl"
#include "ItemOverlapTrace.inl"

int main()
{
    CGObjPC pc;
    pc.m_dwGameID=21;pc.m_fDropRate=1.5f;
    CGCharSkillBlock block;
    block.m_pOwner=&pc;block.m_pCasting=NULL;
    ZeroMemory(block.m_aqwOverlap,sizeof(block.m_aqwOverlap));
    RefSkill req={12,1,5,0x41231d,0,"REQUEST"};
    RefSkill active={25,2,5,0,0x4100,"ACTIVE"};
    CSkillAction a={&active};
    block.m_listBuff.push_back(NULL);
    block.m_listBuff.push_back(&a);
    block.m_aqwOverlap[0]=(1ui64<<29)|(1ui64<<35);
    TraceOverlapMask(&block,&pc,&req,req.Action_Overlap,false);
    assert(records==0);
    block.m_aqwOverlap[1]=2;
    TraceOverlapMask(&block,&pc,&req,req.Action_Overlap,false);
    assert(records==1 && strstr(line,"action.buff key=65") && strstr(line,"activeCode=ACTIVE"));
    block.m_listBuff.clear();
    TraceOverlapMask(&block,&pc,&req,65,true);
    assert(records==2 && strstr(line,"ovl2.bitOnly") && strstr(line,"activeCode=unknown"));
    block.m_aqwOverlap[1]=0;block.m_pCasting=&a;
    TraceOverlapMask(&block,&pc,&req,65,true);
    assert(records==3 && strstr(line,"ovl2.casting") && strstr(line,"activeSkill=25"));
    active.extra=0;active.Action_Overlap=255;
    TraceOverlapMask(&block,&pc,&req,0xff0000,false);
    assert(records==4 && strstr(line,"action.casting key=255"));
    CGItemExpendable item;
    CTimedJob first={{11,81,0,0}},other={{11,82,0,0}},stream={{5,90,70,42}};
    pc.jobs.m_setJobs.insert(&first);pc.jobs.m_setJobs.insert(&other);pc.jobs.m_setJobs.insert(&stream);
    WORD result=TraceItemOverlap(&item,&pc,"otherService",11);
    assert(result==0x1894 && strstr(line,"activeJob=82") && strstr(line,"code=TEST_ITEM"));
    TraceItemOverlap(&item,&pc,"BCS1",5,42,70,"TEST_STREAM");
    assert(strstr(line,"activeJob=90") && strstr(line,"stream=TEST_STREAM"));
    TraceItemOverlap(&item,&pc,"dropRate",-1);
    assert(strstr(line,"dropRate=1.5000"));
    assert(pc.jobs.m_setJobs.size()==3 && block.m_pCasting==&a);
    puts("PASS overlap masks, exclusions, cast, bit-only, timed jobs, streams and drop rate");
    return 0;
}
