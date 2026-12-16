#define SR_CONFIG_TEST
#include "../../SilkroadOnline/Server/ServerCommon/LevelProfileFile.h"
#include "../../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Config/ConfigStore.h"
#include <assert.h>
#include <stdio.h>
using namespace LevelLimits;

int main(int argc,char** argv)
{
    Profile p;
    assert(p.Valid() && !p.Custom() && p.value[Player]==110 && p.value[China]==330);
    assert(p.EuropeanLimit(109)==218 && p.EuropeanLimit(110)==220 && p.EuropeanLimit(120)==240);
    assert(p.MasteryLimit(118)==118 && p.AllowsSkill(1,120));
    assert(p.PartyRange(1,110) && !p.PartyRange(2,1) && !p.PartyRange(1,111));
    for(int i=0;i<Count;++i)
    {
        Profile bad;
        bad.value[i]=specs[i].low-1;
        assert(!bad.Valid());
        bad.value[i]=specs[i].high+1;
        assert(!bad.Valid());
        bad.value[i]=-1;
        assert(!bad.Valid());
        bad.value[i]=INT_MAX;
        assert(!bad.Valid());
    }
    p.value[Skill]=100;
    assert(p.Valid() && !p.AllowsSkill(2,101) && p.AllowsSkill(0,120) && p.AllowsSkill(1,100));
    p.value[Mastery]=99;
    assert(!p.Valid());
    p.value[Player]=p.value[Mastery]=p.value[Skill]=120;
    assert(p.Valid() && p.MasteryLimit(119)==119 && p.MasteryLimit(125)==120);
    assert(Profile().MatchesJoin(0,0,0,0));
    assert(!Profile().MatchesJoin(12,Format,1,0));
    p.revision=1;
    assert(p.MatchesJoin(12,Format,1,p.Digest()));
    assert(!p.MatchesJoin(0,0,0,0) && !p.MatchesJoin(11,Format,1,p.Digest()));
    assert(!p.MatchesJoin(12,Format,2,p.Digest()) && !p.MatchesJoin(12,0,1,p.Digest()));
    assert(!p.MatchesJoin(12,Format,1,p.Digest()+1));
    assert(329+1<=p.value[China] && 330+1>p.value[China]);
    char temp[MAX_PATH],dir[MAX_PATH];
    assert(GetTempPathA(MAX_PATH,temp) && GetTempFileNameA(temp,"LLT",0,dir));
    assert(DeleteFileA(dir) && CreateDirectoryA(dir,NULL));
    std::string folder=std::string(dir)+"\\";
    Profile q;
    assert(Read(folder,q) && !q.Custom());
    {
        Guard a,b,c;
        assert(a.Open(folder,false) && b.Open(folder,false) && !c.Open(folder,true));
    }
    {
        Guard a,b;
        assert(a.Open(folder,true) && !b.Open(folder,false));
        assert(Publish(folder,p) && Read(folder,q) && p.Digest()==q.Digest());
        ++p.revision;
        assert(p.Digest()!=q.Digest() && Publish(folder,p));
    }
    std::string file=folder+"LevelLimits.dat";
    FILE* f=NULL;
    assert(!fopen_s(&f,file.c_str(),"r+b"));
    fputc(0,f);
    fclose(f);
    assert(!Read(folder,q) && q.revision==1);
    assert(DeleteFileA(file.c_str()) && DeleteFileA((folder+"LevelLimits.lock").c_str()) && RemoveDirectoryA(dir));
    puts("PASS limits, legacy, invalid ranges, busy publish, file integrity, revision");
    if(argc==2)
    {
        assert(strncmp(argv[1],"LevelLimitsTest_",16)==0 && strspn(argv[1]+16,"abcdef0123456789")==32 && strlen(argv[1])==48);
        ConfigStore::Database db;
        assert(db.Open() && db.Fixture((std::string("USE ")+argv[1]).c_str()));
        int impact[6];
        Profile row;
        assert(db.Levels(0,row,impact) && !row.Custom() && row.revision==0);
        Profile low=row;
        low.value[Player]=low.value[Mastery]=low.value[Skill]=low.value[Pet]=60;
        assert(db.Levels(1,low,impact) && impact[0]==51);
        ConfigStore::BlockerPage page;
        assert(db.Blockers(0,60,0,page) && page.count==50 && page.more);
        assert(page.rows[0].id==1 && !wcscmp(page.rows[0].name,L"CurrentOnly"));
        assert(page.rows[0].current==100 && page.rows[0].maximum==10 && page.rows[0].deleted==0);
        assert(!wcscmp(page.rows[0].Reason(60),L"CurLevel"));
        assert(!wcscmp(page.rows[1].Reason(60),L"MaxLevel") && page.rows[1].deleted==1);
        assert(!wcscmp(page.rows[2].Reason(60),L"CurLevel + MaxLevel"));
        assert(page.rows[3].id==5 && wcslen(page.rows[3].name)==64 && page.rows[49].id==51);
        assert(db.Blockers(0,60,1,page) && page.count==1 && !page.more && page.rows[0].id==52);
        assert(db.Blockers(0,100,0,page) && page.count==0 && !page.more);
        assert(!db.Blockers(1,60,0,page) && wcsstr(db.Error(),L"51002") && wcsstr(db.Error(),L"Stale profile"));
        assert(!db.Levels(2,low,impact) && wcsstr(db.Error(),L"SQLSTATE") &&
               wcsstr(db.Error(),L"51005") && wcsstr(db.Error(),L"Review characters above cap"));
        assert(db.Levels(0,row,impact) && row.revision==0 && !*db.Error());
        puts("PASS 60 cap, 51 blockers, two pages, SQLSTATE, stale 51002 and guard 51005");
        row.value[Player]=row.value[Mastery]=row.value[Skill]=120;
        assert(db.Levels(1,row,impact) && row.revision==0);
        int hash=0;
        for(int i=1;i<=120;++i) hash=AddReference(hash,4000000000i64+i,i);
        assert(row.reference==hash);
        assert(db.Levels(2,row,impact) && row.revision==1);
        assert(db.Levels(2,row,impact) && row.revision==1);
        assert(db.Levels(3,row,impact) && row.value[Player]==120);
        puts("PASS ODBC preview, save, replay, validation, EXP hash");
    }
    return 0;
}
