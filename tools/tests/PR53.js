// Run from repository root with node tools/tests/PR53.js
const fs = require('fs'), cp = require('child_process'), assert = require('assert');
const client = 'SilkroadOnline/Client/client/', gs = 'SilkroadOnline/Server/SR_GameServer/';
const read = file => fs.readFileSync(file, 'latin1').replace(/\r/g, '');
const src = read(client + 'FileSystem/MsgStreamBuffer.cpp');
const eda = read(gs + 'EDA_ShowMsg.cpp');
function body(s, signature) {
    const start = s.indexOf(signature);
    const end = s.indexOf('\n}', start);
    assert(start >= 0 && end > start, signature);
    return s.slice(start, end + 2);
}
const messages = read(gs + 'Object/GObjPC_MsgHandler.cpp');
const receivers = read(client + 'Network/CNetProcessIn.cpp') + read(client + 'Network/CNetProcessThird.cpp');
for (const [name, code] of Object.entries({PARTY_INVITE:'B062',GUILD_DISBAND:'B0F1',FMARKET_ENTER:'B0B3',CAMP_B471:'B471',CAMP_LEAVE:'B474'})) {
    assert(new RegExp('MSG_'+name+'_ACK\\s*= 0x'+code).test(messages));
    assert(receivers.includes('{ 0x'+code+', &'));
}
for (const line of ['MSG_PARTY_INVITE_ACK, wResult','MSG_GUILD_DISBAND_ACK, GUILD_ERROR_PERMISSION',
    'MSG_GUILD_DISBAND_ACK, GUILD_ERROR_DISBAND','MSG_GUILD_DISBAND_ACK, GUILD_ERROR_SIEGE_DISBAND',
    'MSG_FMARKET_ENTER_ACK, FMARKET_ERROR_BLOCKED2','MSG_CAMP_B471_ACK, wResult','MSG_CAMP_LEAVE_ACK, CAMP_ERROR_LEAVE'])
    assert(messages.includes(line), line);
assert(read(gs+'GObjPC.cpp').includes('SendError(0xB034, (WORD)pJob->m_n68)'));
assert(body(read(client+'Network/NetProcessInInner.cpp'),'void CNetProcessIn::OnItemMoveResult').includes('>> wError'));
assert.strictEqual(read(gs+'Enchant_SocketMaker.cpp').split('Params[19].Param').length, 3);
assert(read(client+'Network/CNIFSocketWnd.cpp').includes('kSocketCountParam = 19;'));
assert(read(gs+'AsyncQuery_ItemXChanger.cpp').includes('if (side.nGold < 0)'));
assert(read(client+'Windows/CIFInventory.cpp').includes('withdraw ? room->GetItem(page, slot)'));
assert(read(client+'Core/CGlobalDataManager.h').includes('LMap<DWORD, SEventZoneRecord*>'));
assert(read(client+'Windows/CNIFOption.cpp').includes('if ( i == 14 )'));
assert(read(client+'Windows/CIFMinimap.cpp').includes('if ( nRed > 255 )') || read(client+'Windows/CIFMinimap.cpp').includes('if ( nRed >= 255 )'));
const header = read(gs+'EDA_ShowMsg.h');
const gm = read('JMX_CommonServers/GlobalManager/ServiceManagerJobs.cpp');
const packed = gm.slice(gm.indexOf('static const size_t bounds[]',gm.indexOf('exec _GetUserInfo')),gm.indexOf('SM_PUNISHMENT_ROW row;',gm.indexOf('exec _GetUserInfo')));
assert(packed.includes('WriteString(field)'));
const smc = read('JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserPunishment/PunishmentWindow.cpp');
assert(/strName\);\s*ReadMassiveString\(pMassive, strTelP\);\s*ReadMassiveString\(pMassive, strTel\);\s*ReadMassiveString\(pMassive, strMobile\);\s*ReadMassiveString\(pMassive, strEmail\);/.test(smc));
const fields = header.slice(header.indexOf('    ED_POS  m_Pos;'),header.indexOf('\n};',header.indexOf('    ED_POS  m_Pos;')));
const parser = (type, name, file) => `
struct ${name} {
    const ${type}* m_pszLine;
    int m_nPos, m_nLen;
    bool m_bPositive;
    bool IsDigit(int c,bool){return c>='0' && c<='9';}
    void SkipBlanks(){while(m_pszLine[m_nPos]==' ')++m_nPos;}
    bool IsRealAhead(bool){return IsDigit(m_pszLine[m_nPos],false);}
    int ReadInt(bool* ok,bool){
        m_bPositive=m_pszLine[m_nPos]!='-';
        if(!m_bPositive) ++m_nPos;
        *ok=IsDigit(m_pszLine[m_nPos],false);
        int n=0;
        while(IsDigit(m_pszLine[m_nPos],false))n=n*10+m_pszLine[m_nPos++]-'0';
        return m_bPositive?n:-n;
    }
    double ReadDouble(bool*,bool);
};
${body(read(file),'double '+name+'::ReadDouble')}`;
const code = `
#include <assert.h>
#include <ctype.h>
#include <limits.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#define _countof(a) (sizeof(a)/sizeof(a[0]))
struct Reply {
    int count;
    void WriteString(const char* text){
        const int widths[]={20,6,16,16,70};
        assert(count<5 && strlen(text)==widths[count]);
        for(int j=0;j<widths[count];++j)assert(text[j]=='A'+count);
        ++count;
    }
};
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned long DWORD;
typedef int BOOL;
enum {TRUE=1,FALSE=0,MAX_REF_OBJ=140,g_szAssertFile=0,g_szFmtOverflow=0};
namespace ItemLinkCommon {enum {OpcodeInfoAck=5};}
bool BSAssertDialog(int,...){return true;}
void BSAssertFail(){assert(false);}
struct CMsgStreamBuffer {
    struct SMsgStreamNode { SMsgStreamNode* pNext; char abData[4096]; void* pData; };
    int m_nMode,m_nWritten,m_nRead,m_wMsgID,nodes;
    SMsgStreamNode *m_pHead,*m_pCur;
    SMsgStreamNode* AllocNode(){++nodes;SMsgStreamNode* p=new SMsgStreamNode;p->pNext=0;p->pData=p->abData;return p;}
    CMsgStreamBuffer():m_nMode(1),m_nWritten(0),m_nRead(0),m_wMsgID(0),nodes(0){m_pHead=m_pCur=AllocNode();}
    ~CMsgStreamBuffer(){while(m_pHead){SMsgStreamNode* p=m_pHead;m_pHead=p->pNext;delete p;}}
    void DumpContents(){}
    int ReadBytes(void*,int);
    void* WriteBytes(const void*,int);
};
${body(src,'int CMsgStreamBuffer::ReadBytes')}
${body(src,'void* CMsgStreamBuffer::WriteBytes')}
typedef int ED_POS;
struct CMsg : CMsgStreamBuffer {
    template<class T> void operator>>(T& x){assert(ReadBytes(&x,sizeof(x))==sizeof(x));}
};
void WritePos(ED_POS* x,CMsg* p){p->WriteBytes(x,sizeof(*x));}
void ReadPos(ED_POS* x,CMsg* p){*p>>*x;}
struct EDA_SpawnGObj {
${fields}
    BOOL Write(CMsg*); BOOL Read(CMsg*);
};
${body(eda,'BOOL EDA_SpawnGObj::Write')}
${body(eda,'BOOL EDA_SpawnGObj::Read')}
${parser('char','CStringProcess','JMX_Library/BSLib/Util/StringCheck.cpp')}
${parser('wchar_t','CStringProcessW','JMX_Library/gfx/gfxmainframe/StringProcessW.cpp')}
int main(){
    Reply reply={0}; Reply* m_pReply=&reply;
    struct {char ab[128];} info;
    const int offsets[]={0,20,26,42,58,128};
    for(int i=0;i<5;++i)memset(info.ab+offsets[i],'A'+i,offsets[i+1]-offsets[i]);
    ${packed}
    assert(reply.count==5);
    puts("PASS GM-006: 5 distinct full-width fields");
    char in[16386],out[16386];
    for(int i=0;i<16386;++i)in[i]=(char)(i%251);
    const int sizes[]={0,1,4095,4096,4097,8192,16385};
    for(int k=0;k<7;++k)for(int mode=0;mode<2;++mode){
        CMsg b;b.m_nMode=mode;int n=sizes[k];
        b.WriteBytes(in,n);
        assert(b.nodes==(n?(n+4095)/4096:1));
        assert(b.ReadBytes(out,n)==n && !memcmp(out,in,n));
        b.WriteBytes(in+n,1);
        assert(b.ReadBytes(out+n,1)==1 && out[n]==in[n]);
        assert(!b.ReadBytes(out,1) && !b.WriteBytes(in,-1));
    }
    CMsg split;
    for(int j=0;j<16385;++j)split.WriteBytes(in+j,1);
    assert(split.nodes==5 && split.ReadBytes(out,16385)==16385 && !memcmp(out,in,16385));
    for(int mode=0;mode<2;++mode){
        CMsg m;EDA_SpawnGObj x={0},y={0};
        x.m_dwMode=mode;x.m_byCount=1;x.m_adwRefObj[0]=42;
        x.m_dw270=0x12345678;x.m_by274=0xFA;x.m_dw278=0x76543210;
        assert(x.Write(&m) && x.Write(&m));
        for(int k=0;k<2;++k)assert(y.Read(&m) && y.m_dw270==x.m_dw270 && y.m_by274==x.m_by274 && y.m_dw278==x.m_dw278);
        assert(m.m_nRead==m.m_nWritten);
    }
    const char* a[]={"1e2","1.5E-2","1e","","12.5"};
    const wchar_t* w[]={L"1e2",L"1.5E-2",L"1e",L"",L"12.5"};
    double expected[]={100,0.015,-1,-1,12.5};
    for(int j=0;j<5;++j){
        CStringProcess p={a[j],0,(int)strlen(a[j]),true};
        CStringProcessW q={w[j],0,(int)wcslen(w[j]),true};
        bool ok=true,valid=j!=2 && j!=3;
        assert(fabs(p.ReadDouble(&ok,false)-expected[j])<1e-10 && ok==valid);
        assert(fabs(q.ReadDouble(&ok,false)-expected[j])<1e-10 && ok==valid);
    }
    puts("PASS PR53: packet contracts, 14 stream cases, fragmented writes, 4 event records, 10 numeric cases");
    return 0;
}`;
fs.mkdirSync('build/pr53',{recursive:true});
fs.writeFileSync('build/pr53/test.cpp', code, 'latin1');
cp.execSync('call toolchain\\env.cmd && cl /nologo /EHsc /MT /Fobuild\\pr53\\test.obj /Febuild\\pr53\\test.exe build\\pr53\\test.cpp && build\\pr53\\test.exe',{stdio:'inherit'});
