#include "GameRates.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <map>
#include <string>
static std::map<std::string,std::string> config;
const char* GameConfig_GetValue(const char* name)
{
    return config.count(name) ? config[name].c_str() : NULL;
}
void LogPrintf(int,const char*,...) {}
float g_fExpRatio,g_fExpRatio2,g_fDropItemRatio,g_fDropGoldAmountCoef;
#include "test-rate-load.inc"
static void TestKill(bool party,int nFlags,int extra,int premium,int expectedExp,int expectedSp)
{
    float fExp=100,fSP=100,fRate=1;
    __int64 nExp=0,nBonusExp=0,nBonusSP=0,nPremium=premium;
    int nSP=0,nExpBonus=extra,nSpBonus=extra;
    void* m_pParty=party ? &nSP : NULL;
    float g_fServerEventExpBonus=0,g_fServerEventSPBonus=0;
    #include "test-kill.inc"
    assert(nExp==expectedExp && nSP==expectedSp);
}
struct Owner {
    bool party;
    void* GetParty(){return party ? this : NULL;}
};
struct Pet {
    struct Params { int GetValue(int){return 0;} } m_Param;
};
struct Data {Pet* m_pCOS;};
static void TestPet(bool party,int expected)
{
    Owner owner={party};
    Owner* m_pOwner=&owner;
    Pet pet;
    Data data={&pet};
    Data* pData=&data;
    __int64 nExp=100;
    int nSp=100,byFlags=2,nExpBonus=0,nSpBonus=0;
    float fRate=1;
    #include "test-goldpet.inc"
    assert(nTotalExp==expected && nTotalSp==expected);
}
typedef unsigned long DWORD;
static DWORD Draw(float fRate,DWORD dwDraw)
{
    #include "test-item.inc"
    return dwValue;
}
int main()
{
    using namespace GameRates;
    assert(!Percent(NULL) && !Percent("") && !Percent("0") && !Percent("-1"));
    assert(!Percent("0,9") && !Percent("1.5") && !Percent("100x"));
    assert(Percent("  1000\t")==1000 && Percent("2147483647")==INT_MAX && !Percent("2147483648"));
    Load();
    assert(g_fExpRatio==1 && g_fExpRatio2==1 && g_fDropItemRatio==1 && g_fDropGoldAmountCoef==1);
    config["ExpRatio"]="1000";config["ExpRatioParty"]="5000";
    config["DropItemRatio"]="900";config["DropGoldAmountCoef"]="90";
    Load();
    assert(g_fExpRatio==10 && g_fExpRatio2==50 && g_fDropItemRatio==9);
    assert(Gold(100,goldPercent,0)==90 && Gold(1,1,0)==1 && Gold(100,300,0.5)==350);
    TestKill(false,2,0,0,1000,1000);
    TestKill(true,2,0,0,5000,5000);
    TestKill(false,0,0,0,100,100);
    TestKill(false,3,20,10,1020,1030);
    TestPet(false,1000);TestPet(true,5000);
    assert(Draw(g_fDropItemRatio,90000)==10000 && Draw(1.0f,90000)==90000);
    SetEvent(WorldEvent,true);SetEvent(WorldEvent,true);SetEvent(BusinessEvent,true);
    assert(g_fExpRatio==12 && g_fExpRatio2==60);
    SetEvent(WorldEvent,false);
    assert(g_fExpRatio==12 && g_fExpRatio2==60);
    SetEvent(BusinessEvent,false);
    assert(g_fExpRatio==10 && g_fExpRatio2==50);
    assert(Exp(experience.Scale(100,false))==1000 && Points(experience.Scale(100,true))==5000);
    config["ExpRatio"]="90";config["DropItemRatio"]="101";
    config["ExpRatioParty"]="2147483647";config["DropGoldAmountCoef"]="0,9";
    Load();
    assert(Exp(experience.Scale(100,false))==90 && g_fDropItemRatio==1.01f && goldPercent==100);
    assert(Points(experience.Scale(100000,true))==INT_MAX && Gold(UINT_MAX,INT_MAX,0)==INT_MAX);
    assert(Exp(experience.Scale(1.e16,true))==_I64_MAX);
    config.clear();
    FILE* file=NULL;
    if(fopen_s(&file,"BinOut/Server_Bin/server.cfg","r") || !file) return 2;
    bool active=false;
    char line[1024],key[64],value[64];
    while(fgets(line,sizeof(line),file))
    {
        int fields=sscanf_s(line,"%63s %63s",key,64u,value,64u);
        if(fields<1) continue;
        if(!active){active=strcmp(key,"SR_GameServer")==0;continue;}
        if(!strcmp(key,"}")) break;
        if(fields==2 && (!strcmp(key,"ExpRatio") || !strcmp(key,"ExpRatioParty") ||
            !strcmp(key,"DropItemRatio") || !strcmp(key,"DropGoldAmountCoef")))
            config.insert(std::make_pair(std::string(key),std::string(value)));
    }
    fclose(file);
    Load();
    printf("PASS rate policy + loader. server.cfg: solo %.2fx party %.2fx item %.2fx gold %.2fx\n",
        g_fExpRatio,g_fExpRatio2,g_fDropItemRatio,g_fDropGoldAmountCoef);
    return config.size()==4 ? 0 : 3;
}
