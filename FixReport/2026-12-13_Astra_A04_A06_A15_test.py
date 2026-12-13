"""Run at the repository root with VC8 SP1 configured via toolchain/env.cmd.
Extract the relevant source bodies and test them with isolated dependencies.
Only the temporary compiler output under build/fast is written.
"""
from pathlib import Path
import re
def edit(file):
 global path,s
 path=Path(file)
 s=path.read_bytes().decode('utf8').replace('\r\n','\n')
gs='SilkroadOnline/Server/SR_GameServer/'
cm='JMX_CommonServers/'
fw='JMX_ServerFramework/ServerFramework/'
cl='SilkroadOnline/Client/client/'

import tempfile,subprocess
def func(name):
 i=s.index(name)
 return s[i:s.index('\n}',i)+2]+'\n'
def run(code):
 with tempfile.TemporaryDirectory(dir=Path.cwd()/'build/fast',prefix='astra-') as d:
  p=Path(d)
  (p/'test.cpp').write_text(code,encoding='utf8')
  subprocess.run(['cl','/nologo','/EHsc','/O2','/W3','test.cpp','/link','user32.lib','gdi32.lib','pdh.lib'],cwd=d,check=True)
  subprocess.run([str(p/'test.exe')],cwd=d,check=True,timeout=30)
header=r"""
#define _WIN32_WINNT 0x0501
#include <windows.h>
#include <pdh.h>
#include <string>
#include <vector>
#include <memory>
#include <map>
#include <set>
#include <list>
#include <cassert>
#include <cstdio>
void BSAssertFail(){assert(false);}
"""

code=header
edit(cm+'GlobalManager/Billing/BaseBillingMgr.h')
code+=s[s.index('class CBillingPacket\n'):s.index('C_ASSERT(FIELD_OFFSET(CBillingPacket')]
edit(cm+'GlobalManager/Billing/BaseBillingMgr.cpp')
code+=s[s.index('WORD CBillingPacket::GetSize'):s.index('// ---',s.index('void CBillingPacket::WriteString'))]
edit(cm+'MachineManager/PerfCounter.cpp')
code+='struct PERF_COUNTER{}; PDH_HQUERY g_hPerfQuery; std::map<int,PERF_COUNTER*> g_mapPerfCounter;\n'+func('bool PerfCounter_OpenQuery()')+func('void PerfCounter_CloseAll()')
edit(fw+'MonitorGraph.cpp')
code+=r"""
int *g_pServerFrameWindow=(int*)1,*g_pMonitorGraphView;
int* ServerFrameWindow_GetMonitorView(){return g_pServerFrameWindow;}
HANDLE s_hStopEvent,s_hUpdateThread;
typedef std::map<int,int*> CounterMap;CounterMap s_mapCounter;
DWORD WINAPI MonitorGraph_UpdateThreadProc(LPVOID){WaitForSingleObject(s_hStopEvent,INFINITE);return 0;}
"""+func('void MonitorGraph_StartUpdateThread()')+func('void MonitorGraph_StopUpdateThreadAndFreeCounters()')
edit(cm+'Tools/ServiceManager/Plugins/Common/TabWindow2010.cpp')
code+='enum {SMC_TAB_STRIP_HEIGHT=16};\n'+func('static bool ResizeTabBuffer(')
edit('JMX_Library/gfx/gfxmainframe/LDDRAW.cpp')
code+=r"""
struct FakeDD{int calls,refs;void SetCooperativeLevel(HWND,int){} int Release(){++calls;return --refs;}};
typedef FakeDD* LPDIRECTDRAW7;
enum {DDSCL_NORMAL=0};
struct CLDDRAW {FakeDD *m_pDD,*m_pPrimary,*m_pBackBuffer;HWND m_hWnd;BOOL ReleaseDirectDraw();};
"""+func('BOOL CLDDRAW::ReleaseDirectDraw()')
code+=r"""
struct Mouse{int m_nMouseX,m_nMouseY;} mouse,*g_pControler=&mouse;
struct Thumb{void GetRect(RECT* r){ZeroMemory(r,sizeof(*r));}void MoveTo(int,int){}};
struct Slider {
 int m_nStep,m_nRange,m_nTrackLength,m_nMin,m_nMax,m_nThumbBase,m_nThumbOffset,result;
 bool m_bHorizontal;Thumb* m_pThumb;
 void GetRect(RECT* r){ZeroMemory(r,sizeof(*r));}
 void SetPos(int pos,BOOL){result=pos;}
};
struct CIFSliderCtrl: Slider {void UpdateThumbDrag();};
struct CNIFSliderCtrl: Slider {void UpdateThumbDrag();};
"""
for name in ['Controls/CIFSliderCtrl','Windows/CNIFSliderCtrl']:
 edit(cl+name+'.cpp')
 code+=func('void '+name.split('/')[1]+'::UpdateThumbDrag()')
code+=r"""
template<class T>void slider(){
 T t;Thumb b;t.m_pThumb=&b;t.m_nThumbBase=0;t.m_nRange=t.m_nTrackLength=100;
 t.m_nMin=-20;t.m_nMax=80;t.m_nStep=10;
 for(int a=0;a<2;a++){
  t.m_bHorizontal=a!=0;
  for(int i=0;i<=100;i++){
   mouse.m_nMouseX=a?i:0;mouse.m_nMouseY=a?0:i;
   t.UpdateThumbDrag();assert(t.result==-20+(i+5)/10*10);
  }
 }
 t.result=-123;t.m_nStep=0;t.UpdateThumbDrag();assert(t.result==-123);
 t.m_nStep=5;t.m_nTrackLength=0;t.UpdateThumbDrag();assert(t.result==-123);
}
int main(){
 for(int kind=0;kind<2;kind++)for(int room=0;room<=8;room++)for(int size=0;size<3;size++){
  CBillingPacket p;std::string str(size==0?0:size==1?4:65536,'a');
  p.m_wWritePos=4096-room;WORD old=p.m_wWritePos;*p.m_pwSize=old-4;
  bool thrown=false;
  try{if(kind)p.WriteString(str);else p.WriteString(str.c_str());}catch(int){thrown=true;}
  assert(thrown==(room<2));
  if(thrown)assert(p.m_wWritePos==old&&p.GetSize()==old-4);
  else {int len=(int)str.size()<room-2?(int)str.size():room-2;
   assert(p.m_wWritePos==old+len+2&&p.GetSize()==p.m_wWritePos-4&&*(WORD*)(p.m_abData+old)==len);
   assert(memcmp(p.m_abData+old+2,str.data(),len)==0);}
 }
 puts("A04 54 cases");
 slider<CIFSliderCtrl>();slider<CNIFSliderCtrl>();puts("A12 408 checks");
 for(int i=1;i<=2;i++){FakeDD dd={0,i},surface={0,1};CLDDRAW draw={&dd,&surface,NULL,NULL};
 assert(draw.ReleaseDirectDraw()==(i==1));assert(draw.ReleaseDirectDraw());assert(dd.calls==1&&surface.calls==1);}
 puts("A15 COM mock passed");
 DWORD before,after;
 assert(GetProcessHandleCount(GetCurrentProcess(),&before));
 for(int i=0;i<100;i++){
 MonitorGraph_StartUpdateThread();assert(s_hUpdateThread&&s_hStopEvent);HANDLE h=s_hUpdateThread;
 MonitorGraph_StartUpdateThread();assert(h==s_hUpdateThread);
 MonitorGraph_StopUpdateThreadAndFreeCounters();MonitorGraph_StopUpdateThreadAndFreeCounters();
 assert(!s_hUpdateThread&&!s_hStopEvent);
 }
 assert(GetProcessHandleCount(GetCurrentProcess(),&after));printf("A10 handles %lu -> %lu\n",before,after);assert(after==before);
 assert(PerfCounter_OpenQuery());PerfCounter_CloseAll();
 for(int i=0;i<100;i++){assert(PerfCounter_OpenQuery());PerfCounter_CloseAll();PerfCounter_CloseAll();assert(!g_hPerfQuery);}
 puts("A14 100 PDH cycles");
 HWND wnd=GetDesktopWindow();
 DWORD start=GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS);
 HDC dc=CreateCompatibleDC(NULL);HBITMAP bmp=NULL;assert(dc);
 for(int i=0;i<100;i++){
 assert(ResizeTabBuffer(wnd,dc,bmp,1+i%3));HBITMAP old=bmp;
 assert(ResizeTabBuffer(wnd,dc,bmp,1+i%3)&&bmp==old);}
 assert(DeleteDC(dc));assert(DeleteObject(bmp));
 DWORD end=GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS);
 printf("A11 GDI %lu -> %lu\n",start,end);assert(start==end);
}
"""
run(code)


code=header

edit(gs+'MakeStuff.cpp')
code+=r"""
int live;
struct PC_MAKESTUFF_ENTRY{DWORD dwSlot,dw4,dw8;PC_MAKESTUFF_ENTRY(){++live;}~PC_MAKESTUFF_ENTRY(){--live;}};
struct CGObj{WORD t; WORD* GetTID(WORD*w){*w=t;return w;}};
struct CGItem:CGObj{int GetStockCount(){return 42;}};
struct CGObjPC:std::vector<PC_MAKESTUFF_ENTRY*>{bool fail;void push_back(PC_MAKESTUFF_ENTRY*p){if(fail)throw 1;std::vector<PC_MAKESTUFF_ENTRY*>::push_back(p);}};
CGObjPC& GetItems(CGObjPC*p){return *p;}
enum {MAKESTUFF_ERR_ITEM=2};
bool RefTID_Is_3_3_11_3(WORD t){return t==3;}
bool RefTypeID_Is_3_3_11_4(WORD*t){return *t==4;}
bool RefTypeID_Is_3_3_11_5(WORD*t){return *t==5;}
struct CMakeStuff_Compound{CGObjPC*m_pPC;WORD AddItem(CGItem*,BYTE);};
struct CMakeStuff_ResolveMaterial{CGObjPC*m_pPC;WORD AddItem(CGItem*,BYTE);};
"""
for name in ['inline WORD AddEntry','WORD CMakeStuff_ResolveMaterial::AddItem','WORD CMakeStuff_Compound::AddItem']:code+=func(name)
edit(gs+'GameTriggerCondition.cpp')
code+=r"""
struct RefTriggerConditionParam{std::string n;};
struct CGameTriggerParam{std::string m_strName; CGameTriggerParam(const RefTriggerConditionParam&r):m_strName(r.n){++live;}~CGameTriggerParam(){--live;}};
struct CReferenceData{typedef std::multimap<std::string,RefTriggerConditionParam*> RefTriggerConditionParamMap;RefTriggerConditionParamMap m_mmapTriggerConditionParam;} data;
CReferenceData* GetSingleton_CGameReferenceData(){return &data;}
struct CGameTriggerCommon{void Clear(){}};
struct CGameTriggerCondition:CGameTriggerCommon{int m_dwOnTrue,m_dwOnFalse,m_wSequence;void*m_pTrigger;std::string m_strParamGroup;typedef std::map<std::string,CGameTriggerParam*> GameTriggerParamMap;GameTriggerParamMap m_mapParam;void Clear();BOOL LoadParams(const std::string&);};
""" +func('void CGameTriggerCondition::Clear')
edit(gs+'GameTriggerCondition_2.cpp')
code+=func('BOOL CGameTriggerCondition::LoadParams')
edit('SilkroadOnline/Server/SR_ShardManager/SiegeFortress.cpp')
code+=r"""
enum {OP_SIEGE_FORTRESS=1};
struct CMsg{BYTE buf[64];int n,pos;CMsg():n(0),pos(0){}void SetOpcode(int){}void WriteBytes(void*p,int k){memcpy(buf+n,p,k);n+=k;}template<class T>void operator>>(T&t){memcpy(&t,buf+pos,sizeof t);pos+=sizeof t;}};
struct Net{bool fail;CMsg* AllocMsg(BOOL){return fail?NULL:new CMsg;}} net,*g_pBSNet=&net;
CMsg out;int sent,g_pMainProcess=1;
struct CMainProcess{static void BroadcastToGameServers(CMsg*p,int){out=*p;delete p;sent++;}};
struct CGuildManager{static void ResetSiegeAuthority(DWORD){}};
struct CSiegeFortressMgr{void OnMsg_385F(CMsg*);};
""" +s[s.index('void CSiegeFortressMgr::OnMsg_385F'):s.index('    case 25:',s.index('void CSiegeFortressMgr::OnMsg_385F'))]+'}}\n'
edit(fw+'CertData.cpp')
code+=r"""
struct CERT_DATA_GROUP{BYTE byID;};struct CERT_DATA_GROUP_IP{BYTE byGroupID;DWORD dwIP;};
typedef std::list<CERT_DATA_GROUP*> CertDataGroupList;
typedef std::list<CERT_DATA_GROUP_IP*> CertDataGroupIPList;
struct PrivIPSet:std::set<DWORD>{PrivIPSet(){++live;}~PrivIPSet(){--live;}};
std::map<int,PrivIPSet*> g_hmapPrivIP;
void test13(){
CertDataGroupList groups,*g_pCertDataGroupList=&groups;CertDataGroupIPList ips,*pGroupIPs=&ips;
CERT_DATA_GROUP g={1},g2={2};groups.push_back(&g);groups.push_back(&g);groups.push_back(&g2);
CERT_DATA_GROUP_IP ip={1,42};ips.push_back(&ip);
""" +s[s.index('    for (CertDataGroupList::iterator'):s.index('\n    }',s.index('g_hmapPrivIP.insert'))+6]+r"""
assert(live==2&&g_hmapPrivIP.size()==2&&g_hmapPrivIP[1]->count(42)&&g_hmapPrivIP[2]->empty());delete g_hmapPrivIP[1];delete g_hmapPrivIP[2];assert(!live);}
int main(){
CGObjPC pc;pc.fail=false;CGItem i;CMakeStuff_Compound c={&pc};CMakeStuff_ResolveMaterial r={&pc};
i.t=5;assert(c.AddItem(&i,2)==2&&r.AddItem(&i,2)==2&&!live);i.t=3;assert(c.AddItem(&i,1)==1&&c.AddItem(&i,1)==2&&live==1);
i.t=5;assert(c.AddItem(&i,2)==1);i.t=4;pc.fail=true;try{r.AddItem(&i,3);assert(false);}catch(int){}assert(live==2);pc.fail=false;assert(r.AddItem(&i,3)==1&&pc[2]->dw8==42&&pc[2]->dwSlot==3);
while(pc.size()){delete pc.back();pc.pop_back();}assert(!live);puts("A06 OK");
CGameTriggerCondition cond;RefTriggerConditionParam row;row.n="x";for(int j=0;j<2;j++)data.m_mmapTriggerConditionParam.insert(std::make_pair(std::string("g"),&row));
for(int j=0;j<100;j++){assert(cond.LoadParams("g")&&live==1);cond.Clear();cond.Clear();assert(!live);}puts("A07 OK");
for(int j=0;j<2;j++)for(BYTE t=7;t<14;t++){if(t>8&&t<12)continue;net.fail=j!=0;CMsg msg;msg.n=t==7?7:t==8?14:10;for(int k=0;k<msg.n;k++)msg.buf[k]=k;msg.buf[0]=t;sent=0;CSiegeFortressMgr mgr;mgr.OnMsg_385F(&msg);assert(sent==1-j);if(j)continue;if(t==8){assert(out.n==9&&!memcmp(msg.buf,out.buf,5)&&!memcmp(msg.buf+6,out.buf+5,4));}else assert(out.n==msg.n&&!memcmp(msg.buf,out.buf,msg.n));}puts("A08 OK");
test13();puts("A13 OK");}
"""
run(code)


code=header

edit(cm+'MachineManager/MachineManagerMainProcess.cpp')
close=s[s.index('CloseHandle(pi.hThread);'):s.index('BYTE byResult = 1;',s.index('CloseHandle(pi.hThread);'))]
edit(cl+'Effects/CEFUpdater.cpp')
code+=r"""
struct CEFElement{int m_nFrame,life,queued;void QueueRetirement(){queued++;}};
struct Elements{CEFElement e[3];CEFElement*GetHead(){return e;}CEFElement*GetNext(CEFElement*p){return p==e+2?NULL:p+1;}};
struct Effect{int m_nFrameStep;};
struct CEFUpdater{Elements m_elements;Effect*m_pEffect;int GetElementLife(CEFElement*p){return p->life;}void AgeElementsLoop();};
""" +func('void CEFUpdater::AgeElementsLoop')+r"""
int main(){
CEFUpdater up={0};Effect eff={5};up.m_pEffect=&eff;CEFElement*e=up.m_elements.e;e[1].life=-1;e[2].life=3;up.AgeElementsLoop();assert(e[0].queued==1&&e[1].queued==1&&!e[2].queued&&e[2].m_nFrame==2);puts("effect OK");
DWORD a,b;GetProcessHandleCount(GetCurrentProcess(),&a);
for(int j=-1;j<20;j++){if(j==0)GetProcessHandleCount(GetCurrentProcess(),&a);
STARTUPINFOA si={sizeof(si)};PROCESS_INFORMATION pi={0};char path[MAX_PATH];GetSystemDirectoryA(path,MAX_PATH);lstrcatA(path,"\\cmd.exe");char args[]="cmd.exe /d /c exit 0";
assert(CreateProcessA(path,args,NULL,NULL,FALSE,CREATE_NO_WINDOW,NULL,NULL,&si,&pi));
HANDLE dup;assert(DuplicateHandle(GetCurrentProcess(),pi.hProcess,GetCurrentProcess(),&dup,0,FALSE,DUPLICATE_SAME_ACCESS));
""" +close+r"""
assert(WaitForSingleObject(dup,5000)==WAIT_OBJECT_0);CloseHandle(dup);DWORD v;assert(!GetHandleInformation(pi.hThread,&v)&&!GetHandleInformation(pi.hProcess,&v));GetProcessHandleCount(GetCurrentProcess(),&b);fprintf(stderr," %lu",b);}
GetProcessHandleCount(GetCurrentProcess(),&b);printf("A09 %lu -> %lu\n",a,b);assert(a==b);}
"""
run(code)
edit(gs+'GameTriggerCondition_2.cpp')
for t in ['KILL','RARITY_KILL','LEVEL_KILL']:assert func('int CGameTriggerCondition_MONSTER_'+t+'::Init').count('CGameTriggerCondition::Init(')==1
edit('Common/Framework/ClientNetBase.inl')
assert s.index('m_bUseMsgQueue = bUseMsgQueue')<s.index('return CLIENTNET_START_OK')
edit(cl+'Windows/CNIFWorldMap.cpp')
assert 'SetWorldPosition((float)dwX, 0.0f, (float)dwY)' in func('void CNIFWorldMap::LoadGuildMarks')
print('source checks OK')
