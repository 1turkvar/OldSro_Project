#include "../../SilkroadOnline/Server/ServerCommon/LiveTooltipFile.h"
#include <stdio.h>
#include <assert.h>

struct CMsgStreamBuffer {
 int m_nRead,m_nWritten; BYTE buf[8];
 CMsgStreamBuffer& operator>>(DWORD& v){assert(m_nRead+4<=m_nWritten);memcpy(&v,buf+m_nRead,4);m_nRead+=4;return *this;}
 void SkipRemaining(){m_nRead=m_nWritten;}
 CMsgStreamBuffer& operator>>(BYTE& v){assert(m_nRead<m_nWritten);v=buf[m_nRead++];return *this;}
};
int g_CIFSlotWithHelpRuntimeClass;
struct CGWnd{
 bool visible,kind; static CGWnd* hover;
 static CGWnd* GetHoverWindow(){return hover;}
 bool IsVisible(){return visible;}
 bool IsKindOf(int*){return kind;}
};
CGWnd* CGWnd::hover=NULL;
struct CIFSlotWithHelp:CGWnd{bool m_bRelatedTooltipShown;int count;void ShowTooltip(){++count;}};
struct CIFHelperBubbleWindow:CGWnd{CGWnd* m_pTargetWnd;};
struct UI{CIFHelperBubbleWindow* m_pHelperBubble; bool second; bool GetWindow103(){return second;}}*g_pCGInterface;
static DWORD received=0;
struct CUIWindowSwitch{bool bOldTooltip;
 void ReceiveProfile(unsigned int v,DWORD f){UIProfile::Decode(v,f,received);}
 static CUIWindowSwitch& Instance(){static CUIWindowSwitch s={true};return s;}};
struct CNetProcessIn{void OnLiveTooltip(CMsgStreamBuffer*);};
#include "ClientReceiver.inc"
struct CMsg {
 CMsgStreamBuffer data;
 void WriteBytes(const void* bytes,int count){
  assert(data.m_nWritten+count<=8);
  memcpy(data.buf+data.m_nWritten,bytes,count);
  data.m_nWritten+=count;
 }
};
struct CGObjPC {
 CMsg outgoing;
 int sent;
 CGObjPC():sent(0){}
 bool GetClientContext(){return true;}
 CMsg* AllocMsgForPeer(int id){
  assert(id==LiveTooltip::MessageId);
  outgoing.data.m_nRead=outgoing.data.m_nWritten=0;
  return &outgoing;
 }
 void SendMsgToPeer(CMsg* msg){
  if(msg->data.m_nWritten==5 && msg->data.buf[0]==2)
  {
   DWORD legacy=0;
   memcpy(&legacy,msg->data.buf+1,4);
   assert((legacy&UIProfile::Bit(UIProfile::Guild))==0);
  }
  CNetProcessIn net;
  net.OnLiveTooltip(&msg->data);
  assert(msg->data.m_nRead==msg->data.m_nWritten);
  ++sent;
 }
};
#include "ServerSender.inc"
int main(){
 CIFSlotWithHelp slot;slot.count=0; slot.visible=slot.kind=true;
 CIFHelperBubbleWindow bubble; bubble.visible=true;bubble.m_pTargetWnd=&slot;
 UI ui={&bubble,true};g_pCGInterface=&ui;CGWnd::hover=&slot;
 CNetProcessIn net;
 for(int i=0;i<13;++i){
  CMsgStreamBuffer msg={0,2,{1,0,0}};
  CUIWindowSwitch::Instance().bOldTooltip=true;
  CGWnd::hover=&slot;g_pCGInterface=&ui;ui.m_pHelperBubble=&bubble;bubble.visible=true;
  bubble.m_pTargetWnd=&slot;slot.visible=slot.kind=ui.second=true;slot.m_bRelatedTooltipShown=false;
  switch(i){
   case 1:msg.m_nWritten=1;break;case 2:msg.m_nWritten=3;break;
   case 3:CGWnd::hover=NULL;break;case 4:bubble.visible=false;break;
   case 5:bubble.m_pTargetWnd=NULL;break;case 6:slot.kind=false;break;
   case 7:slot.m_bRelatedTooltipShown=true;break;case 8:slot.visible=false;break;
   case 9:ui.second=false;break;case 10:g_pCGInterface=NULL;break;
   case 11:ui.m_pHelperBubble=NULL;break;case 12:msg.buf[1]=1;break;
  }
  net.OnLiveTooltip(&msg);
  assert(slot.count==1 && msg.m_nRead==msg.m_nWritten);
  assert(CUIWindowSwitch::Instance().bOldTooltip==(i==1||i==2||i==12));
 }
 puts("PASS 13 handler cases");
 g_pCGInterface=NULL;
 const std::string dir=LevelLimits::Directory();
 CGObjPC a,b;
 SendLiveTooltip(&a);
 assert(!a.sent);
 UIProfile::WindowStore::Profile windows;
 assert(UIProfile::WindowStore::Publish(dir,windows,UIProfile::Defaults()));
 assert(RefreshTooltipProfile());
 SendLiveTooltip(&a);
 assert(a.sent==3 && received==UIProfile::Defaults());
 assert(!RefreshTooltipProfile());
 LiveTooltip::Profile tip;
 assert(LiveTooltip::Publish(dir,tip,0) && RefreshTooltipProfile());
 SendLiveTooltip(&b);
 assert(b.sent==4 && !CUIWindowSwitch::Instance().bOldTooltip);
 assert(UIProfile::WindowStore::Read(dir,windows));
 assert(UIProfile::WindowStore::Publish(dir,windows,(UIProfile::Bit(UIProfile::UnderBar)|UIProfile::Bit(UIProfile::Guild))));
 assert(RefreshTooltipProfile());
 SendLiveTooltip(&a);
 assert(a.sent==7 && received==(UIProfile::Bit(UIProfile::UnderBar)|UIProfile::Bit(UIProfile::Guild)));
 for(int n=0;n<=6;++n){
  CMsgStreamBuffer invalid={0,n,{2,1,0,0,0,0,0,0}};
  net.OnLiveTooltip(&invalid);
  assert(invalid.m_nRead==n && received==(UIProfile::Bit(UIProfile::UnderBar)|UIProfile::Bit(UIProfile::Guild)));
 }
 assert(UIProfile::WindowStore::Read(dir,windows));
 DWORD changed=windows.old;
 assert(UIProfile::Set(changed,UIProfile::OldOption,0));
 assert(UIProfile::WindowStore::Publish(dir,windows,changed) && RefreshTooltipProfile());
 SendLiveTooltip(&b);
 assert(received==changed && !UIProfile::Enabled(received,UIProfile::OldOption));
 puts("PASS server sender / client receiver, v1 + v2 + v3 + v4, reconnect, malformed lengths and flags");
}
