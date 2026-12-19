#include "NavMesh_new/RegionManagerBody.h"
#include "CNIFMacroWnd.h"
#include "SilkroadOnline/VipBuff.h"
#include "CIFTitleWnd.h"
#include <math.h>
#include "CGInterface.h"
#include "CICMonster.h"
#include "CTextureCache.h"
#include "Data/CCharacterData.h"
#include "CICPlayer.h"
#include "CIFMainPopup.h"
#include "CIFInventory.h"
#include "CIFEquipment.h"
#include "CIFMessageBox.h"
#include "ItemReuseDelayManager.h"
#include "CMessageBoxManager.h"
#include "NearestItemSearch.h"
#include "PetFilter.h"
#include "CSOItem.h"
#include "Data/CItemData.h"
#include "TypeID.h"
#include "CIFSkill.h"
#include "CIFMagicStateBoard.h"
#include "SMagicState.h"
#include "CTextStringManager.h"
#include "CIFSlotWithHelp.h"
#include "CIFHelperBubbleWindow.h"
#include "CIFUnderBar.h"
#include "CNIFButton.h"
#include "CNIFFrame.h"
#include "CNIFNormalTile.h"
#include "CNIFCheckBox.h"
#include "CNIFComboBox.h"
#include "CNIFEdit.h"
#include "CNIFSpinButtonCtrl.h"
#include "CNIFSliderCtrl.h"
#include "CNIFDragableArea.h"
#include "CNIFUnderMenuBar.h"
#include "CRStateMgr.h"
#include "IFDrawHelpers.h"
#include "CNGFontCharManager.h"
#include "CGlobalDataManager.h"
#include "CInterfaceNetSender.h"
#include "Data/CSkillData.h"
#include "CUIWindowSwitch.h"
#include "SGWndRuntimeClass.h"
#include "SkillCoolTimeManager.h"
#include "CGame.h"
#include "MsgStreamBuffer.h"
#include "CGFXMainFrame.h"
#include "SNInterfaceFileRecord.h"
#include "GFXFileManager/FileManager.h"
#include <vector>
#include "EngineCommon/MemPoolManager.h"
#include <new>
#include <stdio.h>

SGWndRuntimeClass g_CNIFMacroWndRuntimeClass("CNIFMacroWnd", CNIFMacroWnd::CreateObject,
    CNIFMacroWnd::DestroyObject, &g_CNIFMainFrameRuntimeClass, sizeof(CNIFMacroWnd), 0);

namespace
{
    enum
    {
        PAGE_POTION = 10,
        PAGE_SKILL,
        PAGE_HUNTING,
        CONTROL_APPLY,
        CONTROL_ADVANCED,
        CONTROL_DESCRIPTION,
        CONTROL_STATUS,
        CONTROL_THRESHOLD_TITLE,
        CONTROL_SHORTCUT_TITLE,
        CONTROL_PANEL,
        CONTROL_POTION_ROW = 30,
        POTION_ROW_CONTROL_COUNT = 4,
        CONTROL_SKILL_TITLE = 50,
        CONTROL_SKILL_SLOT = 51,
        CONTROL_RANGE_TITLE = 60,
        CONTROL_RANGE,
        CONTROL_START,
        CONTROL_STOP,
        TIMER_MACRO = 1, TIMER_TRIP=2,
        MACRO_TICK_MS = 750,
        DEFAULT_RANGE_TENS = 7,
        MAX_RANGE_TENS = 10,
        STATE_ALIVE = 1,
        STATE_DEAD = 2,
        HUNT_OPTION = 400,
        HUNT_LABEL = 420,
        HUNT_MODE = 430, FILTER_LABEL = 434, FILTER_LIST, SEARCH_LABEL, SEARCH_LIST
    };

    enum { MENU_POTION = 110, MENU_SKILL, MENU_HUNT, MENU_HUNT_SWITCH,
           MENU_POTION_SWITCH, MENU_SKILL_SWITCH, MENU_LAST = MENU_SKILL_SWITCH, MENU_LABEL = 120,
           MENU_BOX = 125, MENU_ICON_BG = 128, MENU_OUTER = 131, MENU_TITLE, MENU_CLOSE, MENU_DRAG,
           MENU_FILTER_BOX, MENU_FILTER_LABEL, MENU_FILTER_BG, MENU_FILTER_SWITCH, MENU_FILTER_OPTIONS, FILTER_ROW_HEIGHT=58 };
    enum { GRID_ATTACK = 200, GRID_BUFF, GRID_PREV, GRID_NEXT, GRID_LEARNED_LABEL,
           GRID_CATALOG = 220, GRID_ORDER = 260 };
    enum { MENU_TILE = 300, MENU_FRAME, SETTINGS_TILE, SETTINGS_FRAME, DESCRIPTION_FRAME,
           POTION_FRAME, SKILL_FRAME, LEARNED_FRAME, ORDER_FRAME, HUNT_TILE, HUNT_FRAME };

    enum { HUNT_GENERAL=600, HUNT_MAP, MAP_HERE, MAP_CLEAR, MAP_MINUS, MAP_PLUS, MAP_SHAPE, MAP_UNDO,
           MAP_VIEW, MAP_CHASE_TITLE, MAP_CHASE, MAP_INFO, MAP_NAME_LABEL=MAP_INFO+4,
           MAP_NAME, MAP_STORE, MAP_LIST_LABEL, MAP_LIST, MAP_LOAD, MAP_ERASE, MAP_HISTORY, MAP_LAST=MAP_HISTORY+2 };
    enum { HUNT_TARGET=MAP_LAST+1, RULE_TITLE, RULE_CLASS=RULE_TITLE+4,
           RULE_MODE=RULE_CLASS+HuntRules::CLASSES, RULE_BERSERK=RULE_MODE+HuntRules::CLASSES,
           RULE_SKILL=RULE_BERSERK+HuntRules::CLASSES, RULE_REFRESH=RULE_SKILL+HuntRules::CLASSES,
           RULE_ALLOW, RULE_DENY, RULE_REMOVE, RULE_NEAR, RULE_LIST, RULE_FLAG, RULE_HINT=RULE_FLAG+3,
           RULE_LAST=RULE_HINT+2 };
    // Fixed-width local profile. Never serialize NavPlace pointers or change the wire profile.
    struct HuntMapRecord
    {
        DWORD options[6], enabled, region, count, corners[HuntPolygon::MAX_CORNERS];
        bool ReadArea(HuntPolygon& area) const
        {
            if (enabled>1 || count>HuntPolygon::MAX_CORNERS || region>=0x8000 ||
                (!count && (region || enabled))) return false;
            HuntPolygon draft={0};
            for (DWORD i=0;i<count;++i)
                if (!draft.Add(region,LOWORD(corners[i]),HIWORD(corners[i]))) return false;
            if (count && !draft.Valid()) return false;
            area=draft;
            return true;
        }
    };
    C_ASSERT(sizeof(HuntMapRecord)==41*sizeof(DWORD));
    struct HuntProfileV4 { HuntMapRecord map; HuntRules rules; };
    struct HuntProfileV5 { HuntMapRecord map; HuntRules rules; DWORD pickup; };
    const float kTileSize=1920.0f;

    bool FieldPoint(WORD region,float x,float z)
    {
        return region && !(region&0x8000) && x>=0 && x<kTileSize && z>=0 && z<kTileSize;
    }

    bool ResolvePoint(WORD region,float x,float z,NavPlace& point)
    {
        if (!g_pLocalPlayer || !g_pRegionManager || !region || region!=g_pLocalPlayer->m_wRegionId)
            return false;
        if (!(region&0x8000) && !FieldPoint(region,x,z))
            return false;
        point=g_pLocalPlayer->GetCurrentPlace();
        point.dw00=point.dw04=0;
        point.x=x;
        point.z=z;
        return g_pRegionManager->ResolveCell(&point,NULL) && point.wRegionID==region && point.dw00;
    }

    int MapX(WORD region,float x) { return (LOBYTE(region)-135)*192+int(x/10); }
    int MapY(WORD region,float z) { return (HIBYTE(region)-92)*192+int(z/10); }

    class CNIFHuntMap : public CNIFStatic
    {
    public:
        CNIFHuntMap() : region(0), cellX(0), cellY(0), cellOriginX(0.0f), cellOriginZ(0.0f),
            floorKey(NULL), zoom(1), left(0), top(0), span(kTileSize), updated(0),
            centerX(0), centerZ(0), radius(0), chase(0), hasCenter(false), count(0)
        {
            m_bConsumeMouse=TRUE;
            polygon.Clear();
            validArea=false;
            ZeroMemory(tiles,sizeof(tiles));
            ZeroMemory(tileNames,sizeof(tileNames));
            m_dwPreOverlayColor=0xFF162229;
        }
        static CNIFHuntMap* CreateObject()
        {
            void* p=MemCacheAlloc(sizeof(CNIFHuntMap));
            return p ? new (p) CNIFHuntMap() : NULL;
        }
        static void DestroyObject(CNIFHuntMap* p)
        {
            if (p) { p->~CNIFHuntMap(); MemCacheFree(p); }
        }
        virtual void* GetClassMetadataAddress();
        virtual int GetClassMetadataValue();
        WORD region;
        int cellX,cellY;
        float cellOriginX,cellOriginZ;
        const LString* floorKey;
        int zoom;
        float left,top,span;
        DWORD updated;
        float centerX,centerZ,radius,chase;
        bool hasCenter;
        struct Marker { float x,z; };
        Marker mobs[96];
        unsigned count;

        // Tile rows run south, while region Y increases northward.
        IDirect3DTexture9* tiles[9];
        char tileNames[9][256];
        ~CNIFHuntMap() { SetRegion(0,0.0f,0.0f,NULL); }

        void SetRegion(WORD next,float px,float pz,const LString* nextFloor)
        {
            for (int i=0;i<9;++i)
            {
                if (tiles[i])
                {
                    if (tileNames[i][0])
                        ReleaseCachedTextureByName(LString(tileNames[i]));
                    tiles[i]=NULL;
                    tileNames[i][0]=0;
                }
            }
            const bool inDungeon=(next&0x8000)!=0;
            int nextCellX=0,nextCellY=0;
            char prefix[256]={0};
            if (next)
            {
                if (!inDungeon)
                {
                    nextCellX=LOBYTE(next);
                    nextCellY=HIBYTE(next);
                    cellOriginX=0.0f;
                    cellOriginZ=0.0f;
                    sprintf_s(prefix,sizeof(prefix),"minimap\\");
                }
                else
                {
                    const int cx=(int)floor(px/kTileSize);
                    const int cy=(int)floor(pz/kTileSize);
                    nextCellX=cx+128;
                    nextCellY=cy+128;
                    cellOriginX=(float)cx*kTileSize;
                    cellOriginZ=(float)cy*kTileSize;
                    char floorName[192]={0};
                    if (nextFloor && !nextFloor->empty())
                    {
                        _snprintf_s(floorName,sizeof(floorName),_TRUNCATE,"%s",nextFloor->c_str());
                        _strlwr_s(floorName,sizeof(floorName));
                    }
                    if (g_pLocalPlayer && g_pRegionManager)
                    {
                        const NavPlace place=g_pLocalPlayer->GetCurrentPlace();
                        const char* infoName=g_pRegionManager->GetRegionInfoName(&place);
                        if (infoName && infoName[0])
                            sprintf_s(prefix,sizeof(prefix),"minimap_d\\%s\\%s_",infoName,floorName);
                    }
                }
                if (prefix[0])
                {
                    for (int i=0;i<9;++i)
                    {
                        const int col=i%3-1,row=i/3-1;
                        const int x=nextCellX+col,y=nextCellY-row;
                        if (!inDungeon && (x<0 || x>255 || y<0 || y>=128))
                            continue;
                        sprintf_s(tileNames[i],sizeof(tileNames[i]),"%s%dx%d.ddj",prefix,x,y);
                        tiles[i]=AcquireCachedTextureByName(LString(tileNames[i]));
                        if (!tiles[i])
                            tileNames[i][0]=0;
                    }
                }
            }
            else
            {
                cellOriginX=0.0f;
                cellOriginZ=0.0f;
            }
            region=next;
            cellX=nextCellX;
            cellY=nextCellY;
            floorKey=nextFloor;
            updated=0;
        }

        void DrawTiles(const RECT& r)
        {
            g_RStateMgr.SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_SELECTARG1);
            g_RStateMgr.SetTextureStageState(0,D3DTSS_COLORARG1,D3DTA_TEXTURE);
            g_RStateMgr.SetTextureStageState(0,D3DTSS_ALPHAOP,D3DTOP_SELECTARG1);
            g_RStateMgr.SetTextureStageState(0,D3DTSS_ALPHAARG1,D3DTA_TEXTURE);
            for (int i=0;i<9;++i)
            {
                if (!tiles[i]) continue;
                const float x=(i%3-1)*kTileSize,y=(i/3-1)*kTileSize;
                const float x0=left>x ? left : x,y0=top>y ? top : y;
                const float x1=left+span<x+kTileSize ? left+span : x+kTileSize;
                const float y1=top+span<y+kTileSize ? top+span : y+kTileSize;
                if (x1<=x0 || y1<=y0) continue;
                SIFVertex q[4]={m_aVertices[0],m_aVertices[1],m_aVertices[2],m_aVertices[3]};
                for (int k=0;k<4;++k)
                {
                    const float tx=(k==0 || k==3) ? x0 : x1,ty=k<2 ? y0 : y1;
                    q[k].x=r.left+(tx-left)*r.right/span-0.5f;
                    q[k].y=r.top+(ty-top)*r.bottom/span-0.5f;
                    q[k].u=(tx-x)/kTileSize;
                    q[k].v=(ty-y)/kTileSize;
                }
                g_RStateMgr.SetTexture(0,tiles[i]);
                IFDraw::DrawQuadFan(q);
            }
        }
        virtual int StubReturnZero30(int,int x,int y)
        {
            RECT r;
            GetRect(&r);
            if (region && r.right>0 && r.bottom>0 && (tiles[4] || (region&0x8000)))
                static_cast<CNIFMacroWnd*>(GetParent())->MarkHuntPoint(region,
                    left+(x-r.left)*span/r.right+cellOriginX,
                    kTileSize-top-(y-r.top)*span/r.bottom+cellOriginZ);
            return 1;
        }

        // Draw in tile coordinates. Clip every marker to the visible crop.
        void Dot(const RECT& r,float x,float z,float size)
        {
            const float px=(x-cellOriginX-left)*r.right/span;
            const float py=(kTileSize-(z-cellOriginZ)-top)*r.bottom/span;
            if (px<size || py<size || px>r.right-size || py>r.bottom-size)
                return;
            SIFVertex q[4]={m_aVertices[5],m_aVertices[6],m_aVertices[7],m_aVertices[8]};
            q[0].x=q[3].x=r.left+px-size;
            q[1].x=q[2].x=r.left+px+size;
            q[0].y=q[1].y=r.top+py-size;
            q[2].y=q[3].y=r.top+py+size;
            IFDraw::DrawQuadFan(q);
        }
        HuntPolygon polygon;
        bool validArea;
        CNGFontTexture numbers[HuntPolygon::MAX_CORNERS];

        void DrawOutline(const RECT& r)
        {
            g_RStateMgr.SetRenderState(D3DRS_TEXTUREFACTOR,validArea ? 0xFFFFD45A : 0xFFFF5349);
            for (unsigned i=0;i<polygon.count;++i)
            {
                const HuntPolygon::Point a=polygon.points[i], b=polygon.points[(i+1)%polygon.count];
                Dot(r,(float)a.x,(float)a.z,3);
                if (polygon.count<3 && i+1==polygon.count) continue;
                // Clip the segment to the zoomed map before expanding it into a thin quad.
                float x=(a.x-left)*r.right/span, y=(kTileSize-a.z-top)*r.bottom/span;
                const float dx=(b.x-a.x)*r.right/span,dy=(a.z-b.z)*r.bottom/span;
                const float len=(float)sqrt(dx*dx+dy*dy);
                if (!len) continue;
                float first=0,last=1;
                const float pos[]={x,y},delta[]={dx,dy},size[]={(float)r.right,(float)r.bottom};
                for (int axis=0;axis<2;++axis)
                {
                    if (delta[axis]==0)
                    {
                        if (pos[axis]<1 || pos[axis]>size[axis]-1) last=-1;
                        continue;
                    }
                    float lo=(1-pos[axis])/delta[axis],hi=(size[axis]-1-pos[axis])/delta[axis];
                    if (lo>hi) { float tmp=lo; lo=hi; hi=tmp; }
                    if (lo>first) first=lo;
                    if (hi<last) last=hi;
                }
                if (first>=last) continue;
                x+=r.left; y+=r.top;
                SIFVertex q[4]={m_aVertices[5],m_aVertices[6],m_aVertices[7],m_aVertices[8]};
                for (int k=0;k<4;++k)
                {
                    const float t=k==0 || k==3 ? first : last;
                    const float side=k<2 ? 0.85f/len : -0.85f/len;
                    q[k].x=x+dx*t-dy*side;
                    q[k].y=y+dy*t+dx*side;
                }
                IFDraw::DrawQuadFan(q);
            }
        }

        void DrawNumbers(const RECT& r)
        {
            for (unsigned i=0;i<polygon.count;++i)
            {
                int x=int((polygon.points[i].x-left)*r.right/span);
                int y=int((kTileSize-polygon.points[i].z-top)*r.bottom/span);
                if (x<0 || x>=r.right || y<0 || y>=r.bottom) continue;
                if (!numbers[i].HasText())
                {
                    wchar_t text[4];
                    swprintf_s(text,_countof(text),L"%u",i+1);
                    numbers[i].SetFont(g_NGFontCharManager.m_fonts[0]);
                    numbers[i].SetColorSlot(CNGFontTexture::SLOT_NORMAL,0xFFFFFFFF);
                    numbers[i].SetText(text);
                }
                numbers[i].DrawTextAt(r.left+x+(x+23<r.right ? 4 : -18),
                                      r.top+y+(y>=17 ? -16 : 1),255);
                RestoreTextRenderState();
            }
        }
        void Ring(const RECT& r,float x,float z,float distance,int steps)
        {
            for (int i=0;i<steps;++i)
            {
                const double angle=6.283185307179586*i/steps;
                Dot(r,x+distance*(float)cos(angle),z+distance*(float)sin(angle),1.0f);
            }
        }
        virtual int DispatchEnabledPhases()
        {
            if (!g_pLocalPlayer)
                return 0;
            const WORD current=g_pLocalPlayer->m_wRegionId;
            const D3DXVECTOR3 p=g_pLocalPlayer->m_vLocalPos;
            const LString* curFloor=(current&0x8000) ? g_pLocalPlayer->GetInteriorFloorKey() : NULL;
            const int curCellX=(current&0x8000) ? ((int)floor(p.x/kTileSize)+128) : LOBYTE(current);
            const int curCellY=(current&0x8000) ? ((int)floor(p.z/kTileSize)+128) : HIBYTE(current);
            if (region!=current || cellX!=curCellX || cellY!=curCellY || floorKey!=curFloor)
                SetRegion(current,p.x,p.z,curFloor);
            span=kTileSize/zoom;
            left=(p.x-cellOriginX)-span*0.5f;
            top=kTileSize-(p.z-cellOriginZ)-span*0.5f;
            const DWORD now=GetTickCount();
            if (!updated || now-updated>=250)
            {
                updated=now;
                static_cast<CNIFMacroWnd*>(GetParent())->UpdateHuntMap();
            }
            const int result=CNIFStatic::DispatchEnabledPhases();
            if (!region)
                return result;
            RECT r;
            GetRect(&r);
            DWORD factor=0xFFFFFFFF;
            g_RStateMgr.GetRenderState(D3DRS_TEXTUREFACTOR,&factor);
            ApplyTextRenderState(0);
            g_RStateMgr.SetFVF(IFDraw::IF_FVF);
            DrawTiles(r);
            g_RStateMgr.SetTexture(0,NULL);
            g_RStateMgr.SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_SELECTARG1);
            g_RStateMgr.SetTextureStageState(0,D3DTSS_COLORARG1,D3DTA_TFACTOR);
            g_RStateMgr.SetTextureStageState(0,D3DTSS_ALPHAOP,D3DTOP_SELECTARG1);
            g_RStateMgr.SetTextureStageState(0,D3DTSS_ALPHAARG1,D3DTA_TFACTOR);
            g_RStateMgr.SetRenderState(D3DRS_TEXTUREFACTOR,0xFFFF5656);
            for (unsigned i=0;i<count;++i)
                Dot(r,mobs[i].x,mobs[i].z,1.8f);
            if (polygon.count) DrawOutline(r);
            if (hasCenter)
            {
                g_RStateMgr.SetRenderState(D3DRS_TEXTUREFACTOR,0xFFFFD45A);
                Ring(r,centerX,centerZ,radius,96);
                Dot(r,centerX,centerZ,4);
            }
            g_RStateMgr.SetRenderState(D3DRS_TEXTUREFACTOR,0xFF56EFFF);
            if (chase>0) Ring(r,p.x,p.z,chase,40);
            Dot(r,p.x,p.z,2.7f);
            g_RStateMgr.SetTextureStageState(0,D3DTSS_COLORARG1,D3DTA_TEXTURE);
            g_RStateMgr.SetTextureStageState(0,D3DTSS_ALPHAARG1,D3DTA_TEXTURE);
            RestoreTextRenderState();
            if (polygon.count) DrawNumbers(r);
            g_RStateMgr.SetRenderState(D3DRS_TEXTUREFACTOR,factor);
            return result;
        }
    };
    SGWndRuntimeClass huntMapClass("CNIFHuntMap",CNIFHuntMap::CreateObject,CNIFHuntMap::DestroyObject,
        &g_CNIFStaticRuntimeClass,sizeof(CNIFHuntMap),0);
    void* CNIFHuntMap::GetClassMetadataAddress() { return &huntMapClass; }
    int CNIFHuntMap::GetClassMetadataValue() { return (int)huntMapClass.pParent; }

    enum { SETTINGS_OUTER = 440, SETTINGS_TITLE, SETTINGS_CLOSE, SAVE_PAGE, CANCEL_PAGE,
           GUIDE_TEXT, POTION_TAB, PET_TAB, POTION_ICON = 450, POTION_BG = 455,
           POTION_SLOT_HEADER = 465, HUNT_HEADING = 470, HUNT_CARD = 471, HUNT_CARD_TITLE = 473,
           SETTINGS_DRAG = 485, EQUIP_BG = 490, EQUIP_ICON = 492, EQUIP_NAME = 494, EQUIP_PANEL = 496,
           GRID_BORDER = 500, POTION_SLIDER = 564, POTION_PERCENT = 566,
           PET_FIRST = 570, PET_CHECK = 581, PET_SLIDER = 586, PET_PERCENT = 588,
           PET_LAST = 594, PET_ICON = 590, VIGOR_TAB=RULE_LAST+1, VIGOR_NAME,
           VIGOR_CHECK, VIGOR_LABEL=VIGOR_CHECK+2, VIGOR_BAR=VIGOR_LABEL+2,
           VIGOR_PERCENT=VIGOR_BAR+2, VIGOR_LAST=VIGOR_PERCENT+1,
           PICK_LABEL, PICK_RADIUS, MAP_TRIP, HUNT_SESSION, STATS, LAST_WIDGET=STATS+6 };

    const DWORD kHuntReturnHours[]={0,1,3,5,10};
    // TRSRO macro range uses 300, 500, 700 and 1000 world units for 30, 50, 70 and 100 m.
    const float kHuntRangeUnitsPerStep=100.0f;

    bool MacroProfilePath(wchar_t* path, size_t capacity, bool createDirectory, const wchar_t* file)
    {
        if (!g_pMainFrame)
            return false;
        wchar_t program[MAX_PATH], directory[MAX_PATH];
        if (!MultiByteToWideChar(CP_ACP,0,g_pMainFrame->m_szProgramDir,-1,program,_countof(program)) ||
            swprintf_s(directory,_countof(directory),L"%s\\Setting",program)<0)
            return false;
        if (createDirectory && !CreateDirectoryW(directory,NULL) && GetLastError()!=ERROR_ALREADY_EXISTS)
            return false;
        return swprintf_s(path,capacity,L"%s\\%s",directory,file)>=0;
    }

    bool DecodeSkillProfile(const wchar_t* text, DWORD* ids, size_t count)
    {
        if (wcslen(text)!=count*9-1)
            return false;
        for (size_t i=0;i<count;++i)
        {
            DWORD id=0;
            for (int n=0;n<8;++n)
            {
                const wchar_t c=*text++;
                if (c>=L'0' && c<=L'9')
                    id=(id<<4)+(c-L'0');
                else if (c>=L'A' && c<=L'F')
                    id=(id<<4)+(c-L'A'+10);
                else
                    return false;
            }
            ids[i]=id;
            if (i+1<count && *text++!=L',')
                return false;
        }
        return true;
    }

    const wchar_t* MacroText(const wchar_t* key, const wchar_t* fallback)
    {
        const LWString* text=g_TextStringManager.GetText(key);
        return text && !text->empty() ? text->c_str() : fallback;
    }

    SPlayerSkillLists* LearnedSkills()
    {
        CIFMainPopup* popup = g_pCGInterface ? g_pCGInterface->GetMainPopup() : NULL;
        CIFSkill* wnd = popup ? popup->GetSkillWnd() : NULL;
        return wnd ? &wnd->m_skillLists : NULL;
    }

    int SkillKind(DWORD id)
    {
        SPlayerSkillLists* list = LearnedSkills();
        if (!list || !id || list->skills.find(id) == list->skills.end())
            return 0;
        CSkillData* skill = g_GlobalDataManager.FindSkillDataOnDemand(id);
        if (!skill || skill->m_params.pTele || skill->m_params.pTel2)
            return 0;
        const SSkillRecord* r = skill->GetRecord();
        if (r->strUIIconFile.empty() || r->strUIIconFile == "xxx" || !r->byBasicActivity || r->byTargetTypeLand || r->byTargetEtcSelectDeadBody)
            return 0;
        if (r->byTargetRequired && r->byTargetGroupEnemyM)
            return GRID_ATTACK;
        if (skill->m_params.pDura && *skill->m_params.pDura && !skill->HasActiveEffects() &&
            !r->byTargetGroupEnemyM && !r->byTargetGroupEnemyP &&
            (!r->byTargetRequired || r->byTargetGroupSelf))
            return GRID_BUFF;
        return 0;
    }

    // Saved IDs refer to individual levels. Keep the slot when the learned level changes.
    void ResolveSkillOrder(DWORD* order,int expected)
    {
        SPlayerSkillLists* list=LearnedSkills();
        if (!list || list->skills.empty()) return;
        for (int i=0;i<CNIFMacroWnd::ORDER_SIZE;++i)
        {
            const DWORD id=order[i];
            if (!id || list->skills.find(id)!=list->skills.end()) continue;
            CSkillData* old=g_GlobalDataManager.FindSkillDataOnDemand(id);
            if (!old || !old->GetRecord()->dwGroupID) continue;
            const DWORD current=list->FindSkillByGroup(old->GetRecord()->dwGroupID);
            if (current && SkillKind(current)==expected)
                order[i]=current;
        }
    }

    void ResolveClassOrders(HuntRules& rules)
    {
        for (int i=0;i<HuntRules::CLASSES;++i)
            ResolveSkillOrder(rules.skills[i],GRID_ATTACK);
    }

    enum { MACRO_HOVER_ENTER = 0x4009, MACRO_HOVER_LEAVE = 0x400A, ICON_DRAG_THRESHOLD = 3 };

    class CNIFMacroDragCell : public CNIFStatic
    {
    public:
        CNIFMacroDragCell() : m_startX(0), m_startY(0), m_firstRelease(false),
                            m_moved(false), m_removePressed(false) {}

        virtual int SetVisible(unsigned char visible)
        {
            if (!visible)
            {
                m_removePressed=false;
                if (s_pDragWindow==this)
                    SetDragWindow(NULL);
            }
            return CNIFStatic::SetVisible(visible);
        }

        virtual int StubReturnZero30(int, int x, int y)
        {
            if (!m_primaryTextureName.empty() && !s_pDragWindow && !GetCaptureWindow())
            {
                m_startX=x;
                m_startY=y;
                m_firstRelease=true;
                m_moved=false;
                m_removePressed=false;
                SetDragWindow(this);
            }
            return 1;
        }

        virtual int StubReturnZero32(int, int, int)
        {
            m_removePressed=!s_pDragWindow;
            return 1;
        }

        virtual char RejectMessageArgument(const MSG* message)
        {
            const UINT event=message->message;
            if (event==WM_MOUSEMOVE && m_firstRelease &&
                (abs(message->pt.x-m_startX)>=ICON_DRAG_THRESHOLD ||
                 abs(message->pt.y-m_startY)>=ICON_DRAG_THRESHOLD))
                m_moved=true;

            if (event==WM_LBUTTONUP)
            {
                const bool drop=!m_firstRelease || m_moved ||
                    abs(message->pt.x-m_startX)>=ICON_DRAG_THRESHOLD ||
                    abs(message->pt.y-m_startY)>=ICON_DRAG_THRESHOLD;
                m_firstRelease=false;
                if (drop)
                {
                    SetDragWindow(NULL);
                    DropAt(message->pt.x,message->pt.y);
                }
                return 1;
            }
            if (event==WM_RBUTTONDOWN || (event==WM_KEYDOWN && message->wParam==VK_ESCAPE))
            {
                SetDragWindow(NULL);
                return 1;
            }
            return event==WM_LBUTTONDOWN || event==WM_LBUTTONDBLCLK;
        }

    protected:
        virtual void DropAt(int x, int y)=0;
        bool TakeRemoveClick()
        {
            const bool pressed=m_removePressed;
            m_removePressed=false;
            return pressed;
        }

    private:
        int m_startX;
        int m_startY;
        bool m_firstRelease;
        bool m_moved;
        bool m_removePressed;
    };

    class CNIFMacroSkillCell : public CNIFMacroDragCell
    {
    public:
        CNIFMacroSkillCell() : m_skill(0) {}
        virtual ~CNIFMacroSkillCell() { HideDetails(); }
        static CNIFMacroSkillCell* CreateObject()
        {
            void* p=MemCacheAlloc(sizeof(CNIFMacroSkillCell));
            return p ? new (p) CNIFMacroSkillCell() : NULL;
        }
        static void DestroyObject(CNIFMacroSkillCell* p)
        {
            if (p)
            {
                p->~CNIFMacroSkillCell();
                MemCacheFree(p);
            }
        }
        virtual void* GetClassMetadataAddress();
        virtual int GetClassMetadataValue();
        void SetSkill(DWORD skill) { m_skill=skill; }

        virtual int DispatchEnabledPhases()
        {
            const int id=GetControlId();
            if ((id!=EQUIP_ICON && id!=EQUIP_ICON+1) || (m_dwStyle & STYLE_NO_DRAW))
                return CNIFStatic::DispatchEnabledPhases();

            const SItemRecord* record=UpdateEquipmentPreview(id==EQUIP_ICON+1);
            const int result=CNIFStatic::DispatchEnabledPhases();
            if (record && CSOItem::IsRarity2Or6(record) && m_bTextureReady)
                DrawEquipmentSeal();
            return result;
        }

        virtual int SetVisible(unsigned char visible)
        {
            if (!visible)
                HideDetails();
            return CNIFMacroDragCell::SetVisible(visible);
        }

        virtual void OnWndMessage(const MSG* message)
        {
            if (message->message==MACRO_HOVER_ENTER)
                ShowDetails();
            else if (message->message==MACRO_HOVER_LEAVE)
                HideDetails();
            else
                CNIFStatic::OnWndMessage(message);
        }

        virtual int StubReturnZero30(int, int x, int y)
        {
            CNIFMacroWnd* owner=static_cast<CNIFMacroWnd*>(GetParent());
            if (!m_skill || !owner->IsRunning())
            {
                HideDetails();
                return CNIFMacroDragCell::StubReturnZero30(0,x,y);
            }
            return 1;
        }

        virtual void DropAt(int x, int y)
        {
            if (m_skill)
                static_cast<CNIFMacroWnd*>(GetParent())->DropSkill(this,x,y);
        }

        virtual char DefaultReject(CGWnd* source, int, int)
        {
            const int id=GetControlId();
            if (id<GRID_ORDER || id>=GRID_ORDER+CNIFMacroWnd::ORDER_SIZE)
                return 0;
            static_cast<CNIFMacroWnd*>(GetParent())->DropSkillOnCell(source,id);
            return 1;
        }

        virtual int StubReturnZero33(int, int, int)
        {
            if (TakeRemoveClick())
                static_cast<CNIFMacroWnd*>(GetParent())->RemoveSlot(GetControlId());
            return 1;
        }

    private:
        const SItemRecord* UpdateEquipmentPreview(bool shield)
        {
            CIFMainPopup* popup=g_pCGInterface ? g_pCGInterface->GetMainPopup() : NULL;
            CIFEquipment* equipment=popup ? popup->GetEquipment() : NULL;
            const int slot=shield ? CIFEquipment::EQUIP_SLOT_SHIELD : CIFEquipment::EQUIP_SLOT_WEAPON;
            CSOItem* item=equipment ? equipment->GetEquipSlotObject(slot) : NULL;
            const SItemRecord* record=item && item->IsValid() ? item->GetRefObjData() : NULL;
            if (record && !(shield ? STypeID(record->wTypeBits).IsShield() : record->IsWeapon()))
                record=NULL;

            if (record && m_primaryTextureName!=record->strAssocFileIcon)
                SetPrimaryTextureName(record->strAssocFileIcon,0,0);
            else if (!record && !m_primaryTextureName.empty())
                SetPrimaryTextureName(LString(),0,0);
            return record;
        }

        void DrawEquipmentSeal()
        {
            if (m_auxTextureName.empty())
                SetAuxTextureByName(LString("icon\\item\\etc\\icon_edge_rare.ddj"));
            if (!m_auxCachedTexture)
                return;

            // The inventory seal sheet has 32 frames (8 columns by 4 rows) at 40 ms per frame.
            const DWORD frame=(GetTickCount()/40)%32;
            const float u=(frame%8)/8.0f;
            const float v=(frame/8)/4.0f;
            SIFVertex quad[4]={m_aVertices[0],m_aVertices[1],m_aVertices[2],m_aVertices[3]};
            quad[0].u=u;        quad[0].v=v;
            quad[1].u=u+0.125f; quad[1].v=v;
            quad[2].u=u+0.125f; quad[2].v=v+0.25f;
            quad[3].u=u;        quad[3].v=v+0.25f;

            ApplyTextRenderState(0);
            g_RStateMgr.SetFVF(IFDraw::IF_FVF);
            g_RStateMgr.SetTexture(0,static_cast<IDirect3DBaseTexture9*>(m_auxCachedTexture));
            IFDraw::DrawQuadFan(quad);
            RestoreTextRenderState();
        }

        void HideDetails()
        {
            if (s_detailsOwnerId!=GetWindowId() || !s_detailsOwnerId)
                return;
            s_detailsOwnerId=0;
            CIFHelperBubbleWindow* bubble=g_pCGInterface ? g_pCGInterface->GetHelperBubble() : NULL;
            if (bubble && !bubble->m_pTargetWnd)
                bubble->SetVisible(0);
        }

        void ShowDetails()
        {
            if (!g_pCGInterface || s_pDragWindow || IsCapture())
                return;
            CIFHelperBubbleWindow* bubble=g_pCGInterface->GetHelperBubble();
            if (!bubble || !bubble->m_pTextBox)
                return;
            const int id=GetControlId();
            CIFSlotWithHelp* equipmentSlot=NULL;
            if (id==EQUIP_ICON || id==EQUIP_ICON+1)
            {
                CIFMainPopup* popup=g_pCGInterface->GetMainPopup();
                CIFEquipment* equipment=popup ? popup->GetEquipment() : NULL;
                const bool shield=id==EQUIP_ICON+1;
                const int slot=shield ? CIFEquipment::EQUIP_SLOT_SHIELD : CIFEquipment::EQUIP_SLOT_WEAPON;
                CSOItem* item=equipment ? equipment->GetEquipSlotObject(slot) : NULL;
                SItemRecord* record=item && item->IsValid() ? item->GetRefObjData() : NULL;
                if (!record || !(shield ? STypeID(record->wTypeBits).IsShield() : record->IsWeapon()))
                    return;
                equipmentSlot=equipment->GetEquipSlotWnd(slot);
                if (!equipmentSlot || !equipmentSlot->GetSlotObject() ||
                    !equipmentSlot->GetSlotObject()->IsSameItem(item))
                    return;
            }
            else if (!m_skill)
                return;

            bubble->SetVisible(0);
            bubble->m_pTargetWnd=NULL;
            bubble->m_pTextBox->SetExtentAlias(200,1);
            bubble->ResetBubble();
            if (equipmentSlot)
                equipmentSlot->AppendItemHelp(bubble);
            else
                CIFSlotWithHelp::AppendSkillDetailsForId(bubble,m_skill,true);
            bubble->ResizeToText();
            if (!bubble->m_nTextWidth)
                return;
            RECT rect;
            GetRect(&rect);
            bubble->PositionNear(&rect,0);
            bubble->RequestTailReorder();
            bubble->SetVisible(1);
            s_detailsOwnerId=GetWindowId();
        }

        DWORD m_skill;
        static DWORD s_detailsOwnerId;
    };
    DWORD CNIFMacroSkillCell::s_detailsOwnerId=0;
    SGWndRuntimeClass cellClass("CNIFMacroSkillCell", CNIFMacroSkillCell::CreateObject,
        CNIFMacroSkillCell::DestroyObject, &g_CNIFStaticRuntimeClass, sizeof(CNIFMacroSkillCell), 0);
    void* CNIFMacroSkillCell::GetClassMetadataAddress() { return &cellClass; }
    int CNIFMacroSkillCell::GetClassMetadataValue() { return (int)cellClass.pParent; }
    struct MacroLayout
    {
        std::vector<SNInterfaceFileRecord> records;
        bool Read(const char* path)
        {
            IFileManager* fm = g_Game.m_pMediaFM;
            if (!fm)
                return false;
            HANDLE file = fm->Open(path, GENERIC_READ, 0);
            if (file == INVALID_HANDLE_VALUE)
            {
                OutputDebugStringA("Macro layout missing: ");
                OutputDebugStringA(path);
                OutputDebugStringA("\n");
                return false;
            }
            DWORD count = 0, bytes = 0;
            fm->Read(file, &count, sizeof(count), &bytes);
            bool valid = bytes == sizeof(count) && count && count <= 256 &&
                fm->GetFileSize(file, NULL) == sizeof(count) + count * sizeof(SNInterfaceFileRecord);
            if (valid)
            {
                records.resize(count);
                const DWORD size = count * sizeof(SNInterfaceFileRecord);
                fm->Read(file, &records[0], size, &bytes);
                valid = bytes == size;
            }
            fm->Close(file);
            if (!valid)
                records.clear();
            OutputDebugStringA(valid ? "Macro layout loaded: " : "Macro layout invalid: ");
            OutputDebugStringA(path);
            OutputDebugStringA("\n");
            return valid;
        }
        // The files use absolute editor coordinates, including the two detached pages.
        bool CreateSurface(CNIFWnd* owner, int parent, int id, int localId, int x = 0, int y = 0) const
        {
            RECT rect;
            if (!Rect(parent, id, rect))
                return false;
            for (size_t i = 0; i < records.size(); ++i)
            {
                const SNInterfaceFileRecord& row = records[i];
                if (row.nParentId != parent || row.nControlId != id)
                    continue;
                if ((row.nType != 1 && row.nType != 2) || !row.szFrameTexture[0] ||
                    !memchr(row.szFrameTexture, 0, sizeof(row.szFrameTexture)))
                    return false;
                rect.left += x;
                rect.top += y;
                SGWndRuntimeClass* type = row.nType == 1 ? &g_CNIFFrameRuntimeClass : &g_CNIFNormalTileRuntimeClass;
                CNIFTileWnd* surface = static_cast<CNIFTileWnd*>(CGWnd::CreateWnd(owner, type, &rect, localId, 0));
                if (!surface || owner->GetChildById(localId) != surface)
                    return false;
                surface->LoadFrameTextures(LString(row.szFrameTexture));
                surface->RebuildGeometry();
                surface->SetVisible(0);
                return true;
            }
            return false;
        }
        const SNInterfaceFileRecord* Find(int parent, int id, int grandParent = -1) const
        {
            for (size_t i = 0; i < records.size(); ++i)
                if (records[i].nParentId == parent && records[i].nControlId == id &&
                    (grandParent < 0 || records[i].nGrandParentId == grandParent))
                    return &records[i];
            return NULL;
        }

        const char* Texture(int parent, int id, int grandParent = -1) const
        {
            const SNInterfaceFileRecord* record = Find(parent, id, grandParent);
            return record && record->szTexture[0] &&
                memchr(record->szTexture, 0, sizeof(record->szTexture)) ? record->szTexture : NULL;
        }

        bool Rect(int parent, int id, RECT& rect, int grandParent = -1) const
        {
            const SNInterfaceFileRecord* record = Find(parent, id, grandParent);
            if (!record)
                return false;
            rect = record->rc;
            rect.left -= records[0].rc.left;
            rect.top -= records[0].rc.top;
            return rect.right > 0 && rect.right <= 2048 && rect.bottom > 0 && rect.bottom <= 2048;
        }
    };

    void PlaceControl(CNIFWnd* control, const RECT& rect, const POINT& origin)
    {
        control->SetExtent(rect.right, rect.bottom);
        control->MoveTo(origin.x + rect.left, origin.y + rect.top);
    }

    void SetDefaultFont(CNIFWnd* pWnd)
    {
        SNGFont* pFont = g_NGFontCharManager.m_fonts[0];
        pWnd->m_fontContextHandle = reinterpret_cast<DWORD>(pFont);
        pWnd->m_font.SetFont(pFont);
    }

    CNIFComboBox* CreateHuntCombo(CGWnd* owner, int id, const RECT& rect)
    {
        RECT bounds=rect;
        CNIFComboBox* combo=static_cast<CNIFComboBox*>(
            CGWnd::CreateWnd(owner,&g_CNIFComboBoxRuntimeClass,&bounds,id,0));
        if (combo)
        {
            SetDefaultFont(combo);
            SetDefaultFont(combo->m_pLabel);
            // Preserve the arrow texture while the running hunt locks the list.
            combo->m_pArrowButton->SetDisabledTexture(combo->m_pArrowButton->m_primaryTextureName);
        }
        return combo;
    }

    void CloseComboList(CNIFComboBox* range)
    {
        CGWnd* popup=range ? range->GetChildById(CNIFComboBox::CONTROL_DROPDOWN) : NULL;
        if (popup && popup->IsVisible())
        {
            popup->SetVisible(0);
            CGWnd::ScheduleWindowDelete(popup);
        }
    }

    CNIFStatic* CreateLabel(CGWnd* pParent, int nId, int x, int y, int cx, const wchar_t* pszText)
    {
        RECT rc = { x, y, cx, 18 };
        CNIFStatic* pLabel = static_cast<CNIFStatic*>(
            CGWnd::CreateWnd(pParent, &g_CNIFStaticRuntimeClass, &rc, nId, 0));
        if (pLabel)
        {
            SetDefaultFont(pLabel);
            pLabel->SetText(pszText);
        }
        return pLabel;
    }

    class CNIFMacroButton : public CNIFButton
    {
    public:
        static CNIFMacroButton* CreateObject()
        {
            void* block=MemCacheAlloc(sizeof(CNIFMacroButton));
            return block ? new (block) CNIFMacroButton() : NULL;
        }

        static void DestroyObject(CNIFMacroButton* button)
        {
            if (button)
            {
                button->~CNIFMacroButton();
                MemCacheFree(button);
            }
        }

        virtual void* GetClassMetadataAddress();
        virtual int GetClassMetadataValue();
        virtual int DispatchEnabledPhases()
        {
            const DWORD overlay=m_dwPostOverlayColor;
            if (m_bButtonEnabled && IsCapture() && (m_byState & STATE_PRESSED))
                m_dwPostOverlayColor=0x50000000;
            const int result=CNIFButton::DispatchEnabledPhases();
            m_dwPostOverlayColor=overlay;
            return result;
        }
    };

    SGWndRuntimeClass macroButtonClass("CNIFMacroButton", CNIFMacroButton::CreateObject,
        CNIFMacroButton::DestroyObject, &g_CNIFButtonRuntimeClass, sizeof(CNIFMacroButton), 0);
    void* CNIFMacroButton::GetClassMetadataAddress() { return &macroButtonClass; }
    int CNIFMacroButton::GetClassMetadataValue() { return (int)macroButtonClass.pParent; }

    CNIFButton* CreateButton(CGWnd* pParent, int nId, int x, int y, int cx, const wchar_t* pszText)
    {
        RECT rc = { x, y, cx, 24 };
        CNIFButton* pButton = static_cast<CNIFButton*>(
            CGWnd::CreateWnd(pParent, &macroButtonClass, &rc, nId, 0));
        if (pButton)
        {
            SetDefaultFont(pButton);
            pButton->SetPrimaryTextureName(LString("interface\\ifcommon\\com_button.ddj"), 0, 0);
            pButton->SetText(pszText);
        }
        return pButton;
    }

    void Skin(CNIFButton* button, const LString& name)
    {
        if (!button || button->m_primaryTextureName == name)
            return;
        // These static textures have no _press, _focus or _disable variants.
        button->CNIFTextBoard::SetPrimaryTextureName(name, 0, 0);
        button->m_savedPrimaryTexture = button->m_currentPrimaryTexture;
        button->SetAuxTextureByName(name);
        button->SetPressedTexture(name);
        button->SetDisabledTexture(name);
    }

    CNIFStatic* Picture(CGWnd* parent, int id, RECT rc, const char* path)
    {
        CNIFStatic* pic = static_cast<CNIFStatic*>(CGWnd::CreateWnd(parent, &g_CNIFStaticRuntimeClass, &rc, id, 0));
        if (pic && path)
            pic->SetPrimaryTextureName(LString(path), 0, 0);
        return pic;
    }

    enum { POTION_ARROW_SIZE = 20, POTION_THUMB_WIDTH = 14, POTION_RAIL_INSET = POTION_ARROW_SIZE+2 };

    CNIFSliderCtrl* CreatePotionSlider(CGWnd* parent, int id, RECT track)
    {
        CNIFSliderCtrl* slider = static_cast<CNIFSliderCtrl*>(CGWnd::CreateWnd(
            parent, &g_CNIFSliderCtrlRuntimeClass, &track, id, 0));
        if (!slider)
            return NULL;
        // The 336px classic rail already contains end buttons. Draw only its middle section.
        RECT railRect = {POTION_ARROW_SIZE, 0, track.right-2*POTION_ARROW_SIZE, track.bottom};
        CNIFStatic* rail = Picture(slider,13,railRect,"interface\\recovery\\re_selectbar.ddj");
        if (!rail)
            return NULL;
        const float first = 24.0f/336.0f;
        const float last = 312.0f/336.0f;
        rail->SetUVRect(first,0.0f,last,0.0f,last,1.0f,first,1.0f);
        rail->m_bConsumeMouse=FALSE;
        rail->RequestHeadReorder();
        Skin(slider->m_pDecButton,LString("interface\\ifcommon\\com_qst_lefttarrow_button.ddj"));
        Skin(slider->m_pIncButton,LString("interface\\ifcommon\\com_qst_rightarrow_button.ddj"));
        Skin(slider->GetThumb(),LString("interface\\ifcommon\\com_scroll_button.ddj"));
        slider->m_pDecButton->SetPressedTexture(LString("interface\\ifcommon\\com_qst_lefttarrow_button_press.ddj"));
        slider->m_pIncButton->SetPressedTexture(LString("interface\\ifcommon\\com_qst_rightarrow_button_press.ddj"));
        slider->GetThumb()->SetPressedTexture(LString("interface\\ifcommon\\com_scroll_button_press.ddj"));
        POINT pos;
        slider->GetPosition(&pos);
        const int arrowY=pos.y+(track.bottom-POTION_ARROW_SIZE)/2;
        slider->m_pDecButton->SetExtent(POTION_ARROW_SIZE,POTION_ARROW_SIZE);
        slider->m_pIncButton->SetExtent(POTION_ARROW_SIZE,POTION_ARROW_SIZE);
        slider->GetThumb()->SetExtent(POTION_THUMB_WIDTH,16);
        slider->m_pDecButton->MoveTo(pos.x,arrowY);
        slider->m_pIncButton->MoveTo(pos.x+track.right-POTION_ARROW_SIZE,arrowY);
        slider->GetThumb()->MoveTo(pos.x+POTION_RAIL_INSET,pos.y+(track.bottom-16)/2);
        slider->m_nThumbBase=POTION_RAIL_INSET;
        const int travel = track.right-2*POTION_RAIL_INSET-POTION_THUMB_WIDTH;
        slider->SetTrackLength(travel > 0 ? travel : 1);
        slider->SetRange(1, 100, 1, FALSE);
        return slider;
    }

    CNIFStatic* CreateThresholdLabel(CGWnd* owner, int id, const RECT& caption)
    {
        CNIFStatic* label=CreateLabel(owner,id,caption.left+caption.right+8,caption.top,42,L"");
        if (label)
        {
            label->m_dwPreOverlayColor=0xFF202328;
            label->m_bConsumeMouse=FALSE;
        }
        return label;
    }

    void UpdateThresholdLabel(CNIFSliderCtrl& slider, CNIFStatic& label)
    {
        wchar_t value[12];
        swprintf_s(value,_countof(value),L"%d%%",slider.GetPos());
        label.SetText(value);
    }

    class CNIFMacroPotionCell : public CNIFMacroDragCell
    {
    public:
        static CNIFMacroPotionCell* CreateObject()
        {
            void* block = MemCacheAlloc(sizeof(CNIFMacroPotionCell));
            return block ? new (block) CNIFMacroPotionCell() : NULL;
        }
        static void DestroyObject(CNIFMacroPotionCell* cell)
        {
            if (cell)
            {
                cell->~CNIFMacroPotionCell();
                MemCacheFree(cell);
            }
        }
        virtual void* GetClassMetadataAddress();
        virtual int GetClassMetadataValue();
        virtual void DropAt(int x, int y)
        {
            static_cast<CNIFMacroWnd*>(GetParent())->DropPotionItem(this,x,y);
        }
        virtual char DefaultReject(CGWnd* source, int, int)
        {
            static_cast<CNIFMacroWnd*>(GetParent())->AssignPotionItem(GetControlId(),source);
            return 1;
        }
        virtual int StubReturnZero33(int, int, int)
        {
            if (TakeRemoveClick())
                static_cast<CNIFMacroWnd*>(GetParent())->AssignPotionItem(GetControlId(),NULL);
            return 1;
        }
    };

    SGWndRuntimeClass potionCellClass("CNIFMacroPotionCell", CNIFMacroPotionCell::CreateObject,
        CNIFMacroPotionCell::DestroyObject, &g_CNIFStaticRuntimeClass, sizeof(CNIFMacroPotionCell), 0);
    void* CNIFMacroPotionCell::GetClassMetadataAddress() { return &potionCellClass; }
    int CNIFMacroPotionCell::GetClassMetadataValue() { return (int)potionCellClass.pParent; }

    bool CreatePotionCell(CGWnd* owner, int id, RECT rect)
    {
        CNIFWnd* cell=static_cast<CNIFWnd*>(CGWnd::CreateWnd(owner,&potionCellClass,&rect,id,0));
        if (!cell)
            return false;
        cell->AddStyle(CNIFWnd::STYLE_TOOLTIP);
        return true;
    }

    bool OuterFrame(CGWnd* owner, int id, RECT rc)
    {
        rc.left = rc.top = 0;
        CNIFFrame* frame = static_cast<CNIFFrame*>(CGWnd::CreateWnd(owner, &g_CNIFFrameRuntimeClass, &rc, id, 0));
        if (!frame)
            return false;
        frame->m_bConsumeMouse = FALSE;
        frame->LoadFrameTextures(LString("interface\\frame\\mframe_wnd_"));
        frame->RebuildGeometry();
        return true;
    }

    CNIFSpinButtonCtrl* CreateSpinner(CGWnd* pParent, int nId, int x, int y, int nMaximum)
    {
        RECT rc = { x, y, 50, 16 };
        CNIFSpinButtonCtrl* pSpinner = static_cast<CNIFSpinButtonCtrl*>(
            CGWnd::CreateWnd(pParent, &g_CNIFSpinButtonCtrlRuntimeClass, &rc, nId, 0));
        if (pSpinner)
        {
            // CNIFSpinButtonCtrl displays m_nValue + 1.
            pSpinner->m_nMin = -1;
            pSpinner->m_nMax = nMaximum - 1;
            SetDefaultFont(pSpinner->m_pLabel);
        }
        return pSpinner;
    }

    void SetSpinner(CNIFSpinButtonCtrl* pSpinner, DWORD dwValue)
    {
        const DWORD dwMaximum = static_cast<DWORD>(pSpinner->m_nMax + 1);
        if (dwValue > dwMaximum)
            dwValue = dwMaximum;
        pSpinner->m_nValue = static_cast<int>(dwValue) - 1;
        wchar_t szValue[12];
        swprintf_s(szValue, _countof(szValue), L"%u", static_cast<unsigned int>(dwValue));
        pSpinner->m_pLabel->SetText(szValue);
    }
}

namespace
{
    PetFilter::Settings filterSettings;
    DWORD filterOwner=0;
    wchar_t filterName[MAX_PATH]={0};
    C_ASSERT(sizeof(HuntProfileV5)==876);
    C_ASSERT(sizeof(PetFilter::Settings)==40);
    struct DbSettings
    {
        DWORD gid;
        bool present[SroMacro::EndArea],busy[SroMacro::EndArea];
        NamedHuntArea area[HUNT_AREA_LIMIT];
    };
    DbSettings dbSettings={0};
    bool SubmitSetting(BYTE key,const void* data,unsigned count,bool seed)
    {
        if(!g_pLocalPlayer || dbSettings.gid!=g_pLocalPlayer->m_dwGID ||
           key>=SroMacro::EndArea || dbSettings.busy[key]) return false;
        CMsgStreamBuffer msg(SroMacro::Request);
        msg << BYTE(seed?SroMacro::SeedSetting:SroMacro::StoreSetting) << key;
        if(count) msg.WriteBytes(data,count);
        dbSettings.busy[key]=true;
        SendNetMessage(&msg);
        return true;
    }
    int ReadDbArea(int slot,NamedHuntArea& out)
    {
        if(slot<0 || slot>=HUNT_AREA_LIMIT || !g_pLocalPlayer || dbSettings.gid!=g_pLocalPlayer->m_dwGID)
            return HuntAreaLibrary::DAMAGED;
        out=dbSettings.area[slot];
        return out.name[0]?HuntAreaLibrary::VALID:HuntAreaLibrary::EMPTY;
    }

    bool CurrentFilterOwner()
    {
        return g_pLocalPlayer && filterOwner && g_pLocalPlayer->m_dwGID==filterOwner &&
               filterName[0] && g_pLocalPlayer->GetCharName()==filterName;
    }

    // Store all settings in one checksummed INI record, never in the server profile.
    void LoadPetFilter()
    {
        if (CurrentFilterOwner()) return;
        filterSettings.Reset();
        filterOwner=g_pLocalPlayer ? g_pLocalPlayer->m_dwGID : 0;
        const LWString name=g_pLocalPlayer ? g_pLocalPlayer->GetCharName() : LWString();
        filterName[0]=0;
        if (name.size()<_countof(filterName))
            wcscpy_s(filterName,_countof(filterName),name.c_str());
        wchar_t path[MAX_PATH];
        PetFilter::Settings saved;
        if (filterName[0] && MacroProfilePath(path,_countof(path),false,L"MacroHunt.ini") &&
            GetPrivateProfileStructW(L"Pet Filter v1",filterName,&saved,sizeof(saved),path) &&
            saved.Valid())
            filterSettings=saved;
        PetFilter::Install(filterOwner,filterSettings);
    }

    bool SavePetFilter(const PetFilter::Settings& draft)
    {
        return CurrentFilterOwner() && draft.Valid() &&
            SubmitSetting(SroMacro::FilterSettings,&draft,sizeof(draft),false);
    }
}

class CNIFPetFilterWnd : public CNIFMainFrame
{
public:
    enum { WIDTH=594, HEIGHT=482, ENABLE=100, ALL_ITEMS, VALUABLE, RESET, SAVE, CANCEL,
           CHECK=120, SELECT=150, STATUS=170 };
    CNIFCheckBox* checks[2][PetFilter::COUNT];
    CNIFComboBox* choices[PetFilter::RULES];
    CNIFStatic* status;
    DWORD owner;
    CNIFPetFilterWnd() : status(NULL),owner(0)
    {
        ZeroMemory(checks,sizeof(checks));
        ZeroMemory(choices,sizeof(choices));
    }
    static CNIFPetFilterWnd* CreateObject()
    {
        void* p=MemCacheAlloc(sizeof(CNIFPetFilterWnd));
        return p ? new (p) CNIFPetFilterWnd() : NULL;
    }
    static void DestroyObject(CNIFPetFilterWnd* p)
    {
        if (p) { p->~CNIFPetFilterWnd(); MemCacheFree(p); }
    }
    virtual void* GetClassMetadataAddress();
    virtual int GetClassMetadataValue();
    virtual void* GetSharedDispatchMetadata();
    virtual char OnCreate(int param);
    virtual char CloseWindow()
    {
        for (int i=0;i<PetFilter::RULES;++i) CloseComboList(choices[i]);
        owner=0;
        return CNIFMainFrame::CloseWindow();
    }
    void OnAction();
    void ShowSettings();
    void SetControls(const PetFilter::Settings& settings);
    void UpdateSwitch();
};

SGWndRuntimeClass petFilterClass("CNIFPetFilterWnd",CNIFPetFilterWnd::CreateObject,
    CNIFPetFilterWnd::DestroyObject,&g_CNIFMainFrameRuntimeClass,sizeof(CNIFPetFilterWnd),0);
BEGIN_MSGMAP(CNIFPetFilterWnd, CNIFMainFrame)
    MSGMAP_ENTRY(0x1,0x0,CNIFPetFilterWnd::ALL_ITEMS,CNIFPetFilterWnd::CANCEL,MSGSIG_V,CNIFPetFilterWnd::OnAction)
END_MSGMAP()
void* CNIFPetFilterWnd::GetClassMetadataAddress() { return &petFilterClass; }
int CNIFPetFilterWnd::GetClassMetadataValue() { return (int)petFilterClass.pParent; }
void* CNIFPetFilterWnd::GetSharedDispatchMetadata() { return &g_CNIFPetFilterWndMessageMap; }

char CNIFPetFilterWnd::OnCreate(int param)
{
    if (!CNIFMainFrame::OnCreate(param)) return 0;
    LoadFrameTextures(LString("interface\\frame\\mframe_wnd_"));
    RebuildGeometry();
    SetText(L"Pet Filter");
    CNIFStatic* panel=CreateLabel(this,199,10,35,WIDTH-20,L"");
    if (!panel) return 0;
    panel->SetExtent(WIDTH-20,HEIGHT-46);
    panel->m_dwPreOverlayColor=0xFA111619;
    panel->m_bConsumeMouse=FALSE;
    const wchar_t* names[]={L"Alt\u0131n",L"Nadir ekipman",L"Silah",L"Z\u0131rh",L"Kalkan",L"Aksesuar",
        L"Di\u011fer ekipman",L"\u0130ksir",L"Par\u015f\u00f6men",L"Simya",L"Di\u011fer e\u015fyalar"};
    const wchar_t* labels[]={L"\u00d6ncelik",L"Sahiplik",L"En az alt\u0131n",L"Ekipman seviyesi",
        L"Karakter mesafesi",L"Pet mesafesi",L"Bo\u015f yuva b\u0131rak"};
    C_ASSERT(_countof(names)==PetFilter::COUNT);
    C_ASSERT(_countof(labels)==PetFilter::RULES);
    for (int i=0;i<2;++i)
    {
        CNIFStatic* card=CreateLabel(this,200+i,i ? 297 : 15,76,i ? 282 : 275,L"");
        if (!card) return 0;
        card->SetExtent(i ? 282 : 275,300);
        card->m_dwPreOverlayColor=0xEE1C232A;
        card->m_bConsumeMouse=FALSE;
    }
    RECT box={23,46,16,16};
    if (!CGWnd::CreateWnd(this,&g_CNIFCheckBoxRuntimeClass,&box,ENABLE,0) ||
        !CreateLabel(this,202,42,44,118,L"Filtreyi etkinle\u015ftir") ||
        !CreateButton(this,ALL_ITEMS,221,41,106,L"T\u00fcm\u00fcn\u00fc se\u00e7") ||
        !CreateButton(this,VALUABLE,332,41,125,L"Nadir ve alt\u0131n") ||
        !CreateButton(this,RESET,462,41,115,L"Varsay\u0131lan") ||
        !CreateLabel(this,203,25,84,118,L"E\u015fya t\u00fcr\u00fc") ||
        !CreateLabel(this,204,147,84,78,L"Karakter") ||
        !CreateLabel(this,205,230,84,48,L"Pet") ||
        !CreateLabel(this,206,306,84,263,L"Toplama kurallar\u0131")) return 0;
    for (int i=0;i<PetFilter::COUNT;++i)
    {
        int y=110+i*23;
        CNIFStatic* label=CreateLabel(this,210+i,30,y,117,names[i]);
        if (!label) return 0;
        label->SetLayoutValue1(0);
        for (int who=0;who<2;++who)
        {
            RECT r={who ? 246 : 178,y+1,16,16};
            checks[who][i]=static_cast<CNIFCheckBox*>(CGWnd::CreateWnd(this,&g_CNIFCheckBoxRuntimeClass,
                &r,CHECK+who*PetFilter::COUNT+i,0));
            if (!checks[who][i]) return 0;
        }
    }
    for (int i=0;i<PetFilter::RULES;++i)
    {
        const int y=110+i*36;
        CNIFStatic* label=CreateLabel(this,230+i,307,y+2,124,labels[i]);
        if (!label) return 0;
        label->SetLayoutValue1(0);
        RECT r={432,y,136,22};
        CNIFComboBox* combo=choices[i]=CreateHuntCombo(this,SELECT+i,r);
        if (!combo) return 0;
        const wchar_t* priority[]={L"En yak\u0131n",L"\u00d6nce nadir",L"\u00d6nce alt\u0131n"};
        const wchar_t* owners[]={L"Oyun kural\u0131",L"Yaln\u0131z benim",L"Ben ve parti"};
        for (DWORD k=0;k<PetFilter::limits[i];++k)
        {
            wchar_t text[24];
            if (i==PetFilter::PRIORITY) combo->AppendItem(priority[k]);
            else if (i==PetFilter::OWNERSHIP) combo->AppendItem(owners[k]);
            else
            {
                DWORD value=k;
                if (i==PetFilter::GOLD_MIN) value=PetFilter::goldSteps[k];
                if (i==PetFilter::LEVEL_MIN) value=PetFilter::levelSteps[k];
                if (i==PetFilter::PLAYER_RANGE) value=PetFilter::playerMeters[k];
                if (i==PetFilter::PET_RANGE) value=PetFilter::petMeters[k];
                swprintf_s(text,_countof(text),i==PetFilter::PLAYER_RANGE || i==PetFilter::PET_RANGE ?
                    L"%lu m" : L"%lu",value);
                combo->AppendItem(text);
            }
        }
    }
    status=CreateLabel(this,STATUS,15,405,564,L"");
    return status && CreateLabel(this,240,15,382,564,
        L"Nadir ekipman ayr\u0131 se\u00e7ilir. Bo\u015f yuva kural\u0131 karakter \u00e7antas\u0131 i\u00e7indir.") &&
        CreateButton(this,SAVE,178,437,115,L"Kaydet") &&
        CreateButton(this,CANCEL,301,437,115,L"\u0130ptal");
}

void CNIFPetFilterWnd::SetControls(const PetFilter::Settings& data)
{
    static_cast<CNIFCheckBox*>(GetChildById(ENABLE))->SetChecked(data.enabled!=0);
    for (int who=0;who<2;++who)
        for (int i=0;i<PetFilter::COUNT;++i)
            checks[who][i]->SetChecked((data.mask[who]&(1UL<<i))!=0);
    for (int i=0;i<PetFilter::RULES;++i)
    {
        CloseComboList(choices[i]);
        choices[i]->SetSelection(data.rule[i]);
    }
}

void CNIFPetFilterWnd::UpdateSwitch()
{
    static_cast<CNIFCheckBox*>(GetChildById(ENABLE))->SetChecked(filterSettings.enabled!=0);
    status->SetText(filterSettings.enabled ?
        L"Filtre a\u00e7\u0131k. Auto Hunt ve pet toplama ayarlar\u0131 ayr\u0131ca a\u00e7\u0131k olmal\u0131." :
        L"Filtre kapal\u0131. Mevcut toplama kurallar\u0131 ge\u00e7erli.");
}

void CNIFPetFilterWnd::ShowSettings()
{
    owner=filterOwner;
    SetControls(filterSettings);
    UpdateSwitch();
    SetVisible(1);
    RequestTailReorder();
}

void CNIFPetFilterWnd::OnAction()
{
    const int id=GetMessageSenderControlId();
    if (id==CANCEL || !g_pCGInterface || owner!=filterOwner || !CurrentFilterOwner()) { CloseWindow(); return; }
    PetFilter::Settings data=filterSettings;
    data.enabled=static_cast<CNIFCheckBox*>(GetChildById(ENABLE))->IsChecked()!=0;
    if (id==RESET)
    {
        data.Reset();
        SetControls(data);
    }
    else if (id==ALL_ITEMS || id==VALUABLE)
    {
        for (int who=0;who<2;++who)
            for (int i=0;i<PetFilter::COUNT;++i)
                checks[who][i]->SetChecked(id==ALL_ITEMS || i==PetFilter::RARE || i==PetFilter::GOLD);
    }
    else if (id==SAVE)
    {
        for (int who=0;who<2;++who)
        {
            data.mask[who]=0;
            for (int i=0;i<PetFilter::COUNT;++i)
                if (checks[who][i]->IsChecked()) data.mask[who]|=1UL<<i;
        }
        for (int i=0;i<PetFilter::RULES;++i)
            data.rule[i]=choices[i]->GetSelection();
        if (!SavePetFilter(data))
        {
            status->SetText(L"Kaydedilemedi. \u00d6nceki ayarlar korunuyor.");
            return;
        }
        CGWnd* macro=g_pCGInterface->GetChildById(CNIFMacroWnd::WINDOW_ID);
        if (macro && macro->IsKindOf(&g_CNIFMacroWndRuntimeClass))
            static_cast<CNIFMacroWnd*>(macro)->RefreshFilterSwitch();
        UpdateSwitch();
        return;
    }
    status->SetText(L"De\u011fi\u015fiklikleri uygulamak i\u00e7in Kaydet'e bas\u0131n.");
}

static CNIFPetFilterWnd* GetFilterWindow()
{
    CGWnd* wnd=g_pCGInterface ? g_pCGInterface->GetChildById(CNIFMacroWnd::FILTER_WINDOW_ID) : NULL;
    return wnd && wnd->IsKindOf(&petFilterClass) ? static_cast<CNIFPetFilterWnd*>(wnd) : NULL;
}

bool CNIFMacroWnd::ClosePetFilter()
{
    CNIFPetFilterWnd* wnd=GetFilterWindow();
    if (!wnd || !wnd->IsVisible()) return false;
    wnd->CloseWindow();
    return true;
}

void CNIFMacroWnd::RefreshFilterSwitch()
{
    CNIFButton* button=static_cast<CNIFButton*>(GetChildById(MENU_FILTER_SWITCH));
    if (!button) return;
    const bool enabled=PetFilter::Active()!=NULL;
    Skin(button,LString(enabled ? "interface\\macro\\macro_icon_item_on.ddj" :
                                   "interface\\macro\\macro_icon_item_off.ddj"));
    if (!button->m_currentPrimaryTexture)
        Skin(button,LString(enabled ? "interface\\macro\\macro_icon_hunting_on.ddj" :
                                       "interface\\macro\\macro_icon_hunting_off.ddj"));
}

void CNIFMacroWnd::OnPetFilter()
{
    if (!g_pCGInterface || !g_pLocalPlayer) return;
    LoadPetFilter();
    CNIFPetFilterWnd* wnd=GetFilterWindow();
    if (GetMessageSenderControlId()==MENU_FILTER_SWITCH)
    {
        PetFilter::Settings data=filterSettings;
        data.enabled=!data.enabled;
        if (!SavePetFilter(data))
        {
            g_pCGInterface->ShowSystemMessageColorFormat(255,0xFFDBC99B,1,L"Pet Filter kaydedilemedi.");
            return;
        }
        RefreshFilterSwitch();
        if (wnd && wnd->IsVisible()) wnd->UpdateSwitch();
        return;
    }
    if (!wnd)
    {
        if (g_pCGInterface->GetChildById(FILTER_WINDOW_ID)) return;
        const SDisplayConfig* display=GetCurrentDisplayConfig();
        int x=(display->nScreenWidth-CNIFPetFilterWnd::WIDTH)/2;
        int y=(display->nScreenHeight-CNIFPetFilterWnd::HEIGHT)/2;
        RECT r={x>0 ? x : 0,y>0 ? y : 0,CNIFPetFilterWnd::WIDTH,CNIFPetFilterWnd::HEIGHT};
        wnd=static_cast<CNIFPetFilterWnd*>(CGWnd::CreateWnd(g_pCGInterface,&petFilterClass,&r,FILTER_WINDOW_ID,0));
    }
    if (wnd)
    {
        if (wnd->IsVisible() && wnd->owner==filterOwner) wnd->RequestTailReorder();
        else wnd->ShowSettings();
    }
}


BEGIN_MSGMAP(CNIFMacroWnd, CNIFMainFrame)
    MSGMAP_ENTRY(0x1,0x0,MENU_FILTER_SWITCH,MENU_FILTER_OPTIONS,MSGSIG_V,CNIFMacroWnd::OnPetFilter)
    MSGMAP_ENTRY(0x1, 0x0, HUNT_TARGET, HUNT_TARGET, MSGSIG_V, CNIFMacroWnd::OnHuntMapAction)
    MSGMAP_ENTRY(0x1, 0x0, RULE_SKILL, RULE_REMOVE, MSGSIG_V, CNIFMacroWnd::OnRuleAction)
    MSGMAP_ENTRY(0x1, 0x0, HUNT_GENERAL, MAP_UNDO, MSGSIG_V, CNIFMacroWnd::OnHuntMapAction)
    MSGMAP_ENTRY(0x1, 0x0, MAP_TRIP, MAP_TRIP, MSGSIG_V, CNIFMacroWnd::OnTrip)
    MSGMAP_ENTRY(0x1, 0x0, HUNT_SESSION, HUNT_SESSION, MSGSIG_V, CNIFMacroWnd::OnSession)
    MSGMAP_ENTRY(0x1, 0x0, MAP_STORE, MAP_STORE, MSGSIG_V, CNIFMacroWnd::OnAreaAction)
    MSGMAP_ENTRY(0x1, 0x0, MAP_LOAD, MAP_ERASE, MSGSIG_V, CNIFMacroWnd::OnAreaAction)
    MSGMAP_ENTRY(0x1, 0x0, VIGOR_TAB, VIGOR_TAB, MSGSIG_V, CNIFMacroWnd::OnPotionTab)
    MSGMAP_ENTRY(0x2, 0x806C, VIGOR_BAR, VIGOR_BAR+1, MSGSIG_V_MESSAGE_HWND, CNIFMacroWnd::OnPotionThreshold)
    MSGMAP_ENTRY(0x1, 0x0, POTION_TAB, PET_TAB, MSGSIG_V, CNIFMacroWnd::OnPotionTab)
    MSGMAP_ENTRY(0x2, 0x806C, POTION_SLIDER, POTION_SLIDER+1, MSGSIG_V_MESSAGE_HWND, CNIFMacroWnd::OnPotionThreshold)
    MSGMAP_ENTRY(0x2, 0x806C, PET_SLIDER, PET_SLIDER+1, MSGSIG_V_MESSAGE_HWND, CNIFMacroWnd::OnPotionThreshold)
    MSGMAP_ENTRY(0x1, 0x0, SAVE_PAGE, SAVE_PAGE, MSGSIG_V, CNIFMacroWnd::OnSavePage)
    MSGMAP_ENTRY(0x1, 0x0, CANCEL_PAGE, CANCEL_PAGE, MSGSIG_V, CNIFMacroWnd::OnCancelPage)
    MSGMAP_ENTRY(0x1, 0x0, SETTINGS_CLOSE, SETTINGS_CLOSE, MSGSIG_V, CNIFMacroWnd::OnCancelPage)
    MSGMAP_ENTRY(0x1, 0x0, MENU_CLOSE, MENU_CLOSE, MSGSIG_V, CNIFMacroWnd::OnCloseMenu)
    MSGMAP_ENTRY(0x1, 0x0, GRID_ATTACK, GRID_NEXT, MSGSIG_V, CNIFMacroWnd::OnGridAction)
    MSGMAP_ENTRY(0x1, 0x0, MENU_POTION, MENU_LAST, MSGSIG_V, CNIFMacroWnd::OnMenuAction)
    MSGMAP_ENTRY(0x1, 0x0, PAGE_POTION, PAGE_HUNTING, MSGSIG_V, CNIFMacroWnd::OnSelectPage)
    MSGMAP_ENTRY(0x1, 0x0, CONTROL_APPLY, CONTROL_APPLY, MSGSIG_V, CNIFMacroWnd::OnApply)
    MSGMAP_ENTRY(0x1, 0x0, CONTROL_START, CONTROL_START, MSGSIG_V, CNIFMacroWnd::OnStart)
    MSGMAP_ENTRY(0x1, 0x0, CONTROL_STOP, CONTROL_STOP, MSGSIG_V, CNIFMacroWnd::OnStop)
END_MSGMAP()

CNIFMacroWnd::CNIFMacroWnd()
    : m_pThresholdTitle(NULL), m_pDescription(NULL), m_pStatus(NULL),
      m_pApply(NULL), m_pSkillTitle(NULL), m_pRangeTitle(NULL),
      m_pRange(NULL), m_filter(NULL), m_search(NULL), m_pStart(NULL), m_pStop(NULL), m_nPage(PAGE_POTION),
      m_buffEnabled(false), m_huntEnabled(false), m_dwOwner(0), m_wHuntingRegion(0),
      m_vHuntingCenter(0.0f, 0.0f, 0.0f), m_huntSelection(0), m_fHuntingRange(0.0f), m_bReady(false),
      m_hasLayout(false), m_showMenu(false)
{
    m_chase=NULL;
    m_areaList=NULL;
    m_areaName=NULL;
    m_areaCount=m_areaConfirm=0;
    m_areaConfirmAt=0;
    m_mapPage=m_targetPage=m_sessionPage=false;
    m_travel=false;
    m_tripOwner=m_tripAt=0;
    ZeroMemory(&m_session,sizeof(m_session));
    m_editClass=-1;
    m_nearCount=m_ruleCount=0;
    m_ruleDraft.Clear();
    m_hits.Reset();
    m_usePolygon=false;
    ZeroMemory(&m_draftPolygon,sizeof(m_draftPolygon));
    ZeroMemory(&m_preferences,sizeof(m_preferences));
    m_draftPoint=m_preferences.point;
    m_synced=false;
    m_applyingReply=false;
    m_syncOwner=0;
    m_requestTime=0;
    m_pending=-1;
    m_gridOwner = 0;
    ZeroMemory(m_nNextSkill,sizeof(m_nNextSkill));
    m_vigorPage=m_petPotionPage = false;
    ZeroMemory(m_characterItems,sizeof(m_characterItems));
    ZeroMemory(m_petItems,sizeof(m_petItems));
    ZeroMemory(m_thresholdSliders, sizeof(m_thresholdSliders));
    ZeroMemory(m_savedOrder, sizeof(m_savedOrder));
    ZeroMemory(&m_savedHunt,sizeof(m_savedHunt));
    ZeroMemory(&m_activeHunt,sizeof(m_activeHunt));
    m_savedHunt.range=DEFAULT_RANGE_TENS;
    m_preferences.filter=CICMonster::ALL_MOBS;
    m_preferences.search=SWEEP;
    m_preferences.pickup=5;
    m_preferences.rules.Clear();
    m_pendingPreferences=m_activePreferences=m_preferences;
    m_huntOwner=0;
    m_huntStartTime=0;
    ZeroMemory(m_huntHistory,sizeof(m_huntHistory));
    ZeroMemory(m_historyAt,sizeof(m_historyAt));
    m_outside=m_filtered=m_skippedCount=0;
    m_huntSwitchTime=GetTickCount()-3000U;
    m_energyAttemptTime=0;
    m_energyAttempted=false;
    m_catalogPage = 0;
    m_buffCatalog = false;
    m_gridReady = false;
    ZeroMemory(m_catalog, sizeof(m_catalog));
    ZeroMemory(m_order, sizeof(m_order));
    ZeroMemory(m_huntOptions, sizeof(m_huntOptions));
    ZeroMemory(m_huntModes, sizeof(m_huntModes));
}

CNIFMacroWnd::~CNIFMacroWnd()
{
    EndTrip(L"");
}

CNIFMacroWnd* CNIFMacroWnd::CreateObject()
{
    void* pBlock = MemCacheAlloc(sizeof(CNIFMacroWnd));
    return pBlock ? new (pBlock) CNIFMacroWnd() : NULL;
}

void CNIFMacroWnd::DestroyObject(CNIFMacroWnd* pWnd)
{
    if (pWnd)
    {
        pWnd->~CNIFMacroWnd();
        MemCacheFree(pWnd);
    }
}

void* CNIFMacroWnd::GetClassMetadataAddress()
{
    return &g_CNIFMacroWndRuntimeClass;
}

int CNIFMacroWnd::GetClassMetadataValue()
{
    return reinterpret_cast<int>(g_CNIFMacroWndRuntimeClass.pParent);
}

void* CNIFMacroWnd::GetSharedDispatchMetadata()
{
    return &g_CNIFMacroWndMessageMap;
}

char CNIFMacroWnd::OnCreate(int nParam)
{
    if (g_NGFontCharManager.m_fonts.empty() || !g_NGFontCharManager.m_fonts[0] ||
        !CNIFMainFrame::OnCreate(nParam))
        return 0;

    SetText(MacroText(L"UIIT_OLDSRO_MACRO_TITLE", L"SRO Macro"));
    RECT rcPanel = { 12, 32, 396, 210 };
    CNIFStatic* pPanel = static_cast<CNIFStatic*>(
        CGWnd::CreateWnd(this, &g_CNIFStaticRuntimeClass, &rcPanel, CONTROL_PANEL, 0));
    if (!pPanel)
        return 0;
    pPanel->m_dwPreOverlayColor = 0xEE18232F;

    MacroLayout menu, settings, skills, hunt, timeLayout;
    const bool hasMenu = menu.Read("res_ui\\macro_start.2dt");
    const bool hasTime = timeLayout.Read("res_ui\\macro_1_time.2dt");
    if (!settings.Read("res_ui\\macro_1.2dt") && hasTime)
        settings = timeLayout;
    const bool hasSkills = skills.Read("res_ui\\macro_2.2dt");
    const bool hasHunt = hunt.Read("res_ui\\macro_3.2dt");
    RECT anchor;
    const bool hasAnchor = settings.Rect(240, 95, anchor);
    if (hasMenu && hasAnchor)
    {
        if (!menu.Rect(0, 90, m_menuRoot) || !settings.Rect(0, 240, m_settingsRoot))
            return 0;
        m_menuRoot.bottom+=FILTER_ROW_HEIGHT;
        if (!OuterFrame(this, MENU_OUTER, m_menuRoot) || !OuterFrame(this, SETTINGS_OUTER, m_settingsRoot))
            return 0;
        if (!menu.CreateSurface(this, 90, 3, MENU_TILE) ||
            !menu.CreateSurface(this, 90, 2, MENU_FRAME) ||
            !settings.CreateSurface(this, 240, 8, SETTINGS_TILE) ||
            !settings.CreateSurface(this, 240, 2, SETTINGS_FRAME) ||
            !settings.CreateSurface(this, 240, 9, DESCRIPTION_FRAME) ||
            !settings.CreateSurface(this, 95, 12, POTION_FRAME))
            return 0;
        for (int id=MENU_TILE;id<=MENU_FRAME;++id)
        {
            CNIFWnd* surface=static_cast<CNIFWnd*>(GetChildById(id));
            RECT r;
            surface->GetRect(&r);
            surface->SetExtent(r.right,r.bottom+FILTER_ROW_HEIGHT);
            surface->RebuildGeometry();
        }
        if (hasSkills && (!skills.CreateSurface(this, 215, 242, SKILL_FRAME, anchor.left, anchor.top) ||
            !skills.CreateSurface(this, 215, 32, LEARNED_FRAME, anchor.left, anchor.top) ||
            !skills.CreateSurface(this, 215, 33, ORDER_FRAME, anchor.left, anchor.top)))
            return 0;
        if (hasHunt && (!hunt.CreateSurface(this, 98, 99, HUNT_TILE, anchor.left, anchor.top) ||
            !hunt.CreateSurface(this, 47, 45, HUNT_FRAME, anchor.left, anchor.top)))
            return 0;
    }

    if (hasMenu && hasAnchor)
    {
        m_pTitle->SetVisible(0);
        m_pCloseButton->SetVisible(0);
        m_pDragArea->SetVisible(0);
        for (int j=0; j<2; ++j)
        {
            const int width = j ? m_settingsRoot.right : m_menuRoot.right;
            RECT caption = { 8, 4, width-36, 29 };
            CNIFWnd* drag = static_cast<CNIFWnd*>(CGWnd::CreateWnd(
                this, &g_CNIFDragableAreaRuntimeClass, &caption, j ? SETTINGS_DRAG : MENU_DRAG, 0));
            CNIFButton* close = CreateButton(this, j ? SETTINGS_CLOSE : MENU_CLOSE, width-26, 10, 16, L"");
            CNIFStatic* title = CreateLabel(this, j ? SETTINGS_TITLE : MENU_TITLE, 10, 8, width-21, MacroText(L"UIIT_OLDSRO_MACRO_TITLE", L"SRO Macro"));
            if (!drag || !close || !title)
                return 0;
            title->m_bConsumeMouse = FALSE;
            close->SetExtent(16,16);
            close->SetPrimaryTextureName(LString("interface\\ifcommon\\com_windowclose.ddj"),0,0);
        }
        for (int i=0; i<3; ++i)
        {
            RECT box, bg, item, icon;
            const int parent = i==2 ? 61 : 103+i;
            if (!menu.Rect(21+i,5,box) || !menu.Rect(21+i,9,bg) ||
                !settings.Rect(parent,16,item) || !settings.Rect(parent,17,icon) ||
                !Picture(this,MENU_BOX+i,box,"interface\\macro\\macro_box.ddj") ||
                !Picture(this,MENU_ICON_BG+i,bg,"interface\\macro\\macro_iconbg.ddj") ||
                !Picture(this,POTION_BG+i,item,settings.Texture(parent,16)) ||
                !CreatePotionCell(this,POTION_ICON+i,icon))
                return 0;
        }
    }
    else
    {
        LoadFrameTextures(LString("interface\\frame\\mframe_wnd_"));
        RebuildGeometry();
    }
    if (!CreateButton(this, PAGE_POTION, 16, 36, 124, MacroText(L"UIIT_OLDSRO_MACRO_TAB_POTION", L"Otomatik iksir")) ||
        !CreateButton(this, PAGE_SKILL, 148, 36, 124, MacroText(L"UIIT_OLDSRO_MACRO_TAB_SKILL", L"Otomatik beceri")) ||
        !CreateButton(this, PAGE_HUNTING, 280, 36, 124, MacroText(L"UIIT_OLDSRO_MACRO_TAB_HUNT", L"Otomatik av")))
        return 0;

    m_pDescription = CreateLabel(this, CONTROL_DESCRIPTION, 20, 74, 380, L"");
    m_pThresholdTitle = CreateLabel(this, CONTROL_THRESHOLD_TITLE, 170, 101, 90, MacroText(L"UIIT_OLDSRO_MACRO_ESIK", L"E\u015fik (%)"));
    m_pStatus = CreateLabel(this, CONTROL_STATUS, 20, 199, 380, L"");
    m_pApply = CreateButton(this, CONTROL_APPLY, 294, 218, 108, MacroText(L"UIIT_OLDSRO_MACRO_APPLY", L"Uygula"));
    if (!m_pDescription || !m_pThresholdTitle || !m_pStatus || !m_pApply)
        return 0;

    const wchar_t* const aPotionNames[AUTO_POTION_COUNT] = { MacroText(L"UIIT_OLDSRO_MACRO_CHARACTER_HP", L"HP iksiri"), MacroText(L"UIIT_OLDSRO_MACRO_CHARACTER_MP", L"MP iksiri"), MacroText(L"UIIT_OLDSRO_MACRO_CHARACTER_CURE", L"Tedavi") };
    for (int i = 0; i < AUTO_POTION_COUNT; ++i)
    {
        SPotionControls& row = m_aPotion[i];
        const int nId = CONTROL_POTION_ROW + i * POTION_ROW_CONTROL_COUNT;
        const int y = 122 + i * 24;
        RECT rcEnabled = { 20, y, 16, 16 };
        row.pName = CreateLabel(this, nId, 44, y, 110, aPotionNames[i]);
        row.pEnabled = static_cast<CNIFCheckBox*>(
            CGWnd::CreateWnd(this, &g_CNIFCheckBoxRuntimeClass, &rcEnabled, nId + 1, 0));
        row.pThreshold = i == AUTO_POTION_CURE ? NULL : CreateSpinner(this, nId + 2, 174, y, 100);
        if (!row.pName || !row.pEnabled || (i != AUTO_POTION_CURE && !row.pThreshold))
            return 0;
    }

    if (!hasMenu || !hasAnchor)
    {
        for (int k=0;k<AUTO_POTION_COUNT;++k)
        {
            RECT icon={304,118+k*24,22,22};
            if (!CreatePotionCell(this,POTION_ICON+k,icon))
                return 0;
        }
    }

    m_pSkillTitle = CreateLabel(this, CONTROL_SKILL_TITLE, 20, 102, 370, MacroText(L"UIIT_OLDSRO_MACRO_SALDIRI_BECERISI_KISAYOLLARI_0_BOS", L"Sald\u0131r\u0131 becerisi k\u0131sayollar\u0131 (0: bo\u015f)"));
    m_pRangeTitle = CreateLabel(this, CONTROL_RANGE_TITLE, 20, 166, 220, MacroText(L"UIIT_OLDSRO_MACRO_HUNT_RADIUS_METRES", L"Av yar\u0131\u00e7ap\u0131 (m)"));
    RECT range={250,163,128,22};
    m_pRange = CreateHuntCombo(this,CONTROL_RANGE,range);
    m_pStart = CreateButton(this, CONTROL_START, 174, 218, 108, MacroText(L"UIIT_OLDSRO_MACRO_START", L"Ba\u015flat"));
    m_pStop = CreateButton(this, CONTROL_STOP, 294, 218, 108, MacroText(L"UIIT_OLDSRO_MACRO_STOP", L"Durdur"));
    if (!m_pSkillTitle || !m_pRangeTitle || !m_pRange || !m_pStart || !m_pStop)
        return 0;

    // The fallback skill picker uses absolute slots, independent of packed potion settings.
    const int nLastAttackSlot = CUIWindowSwitch::Instance().bNewExtQuickSlot
        ? CNIFUnderMenuBar::QUICKSLOT_COUNT - 1
        : (CNIFUnderMenuBar::PAGE_COUNT + 1) * CNIFUnderMenuBar::SLOTS_PER_PAGE;
    for (int i = 0; i < ATTACK_SLOT_COUNT; ++i)
    {
        m_apAttackSlot[i] = CreateSpinner(this, CONTROL_SKILL_SLOT + i, 24 + 84 * i, 130,
                                         nLastAttackSlot);
        if (!m_apAttackSlot[i])
            return 0;
        SetSpinner(m_apAttackSlot[i], 0);
    }
    for (int step=1; step<=MAX_RANGE_TENS; ++step)
    {
        wchar_t value[8];
        swprintf_s(value,_countof(value),L"%d m",step*10);
        m_pRange->AppendItem(value);
    }
    m_pRange->SetSelection(DEFAULT_RANGE_TENS-1);
    RECT options[3], labels[3], tabs[3], huntSwitch, actions[2];
    if (hasMenu && hasAnchor &&
        settings.Rect(0, 240, m_settingsRoot) &&
        menu.Rect(23, 10, huntSwitch) && settings.Rect(240, 3, actions[0]) &&
        settings.Rect(240, 4, actions[1]))
    {
        m_hasLayout = true;
        for (int i = 0; i < 3; ++i)
            if (!menu.Rect(21+i, 8, options[i]) || !menu.Rect(21+i, 6, labels[i]) ||
                !settings.Rect(240, 5+i, tabs[i]))
                m_hasLayout = false;
        if (m_hasLayout)
        {
            POINT origin;
            GetPosition(&origin);
            const wchar_t* titles[] = { MacroText(L"UIIT_OLDSRO_MACRO_MENU_POTION", L"\u0130ksir"), MacroText(L"UIIT_OLDSRO_MACRO_MENU_SKILL", L"Beceri"), MacroText(L"UIIT_OLDSRO_MACRO_MENU_HUNT", L"Auto Hunt") };
            for (int i = 0; i < 3; ++i)
            {
                const RECT& r = options[i];
                if (!CreateButton(this, MENU_POTION+i, r.left, r.top, r.right, MacroText(L"UIIT_OLDSRO_MACRO_OPTIONS", L"Ayarlar")) ||
                    !CreateLabel(this, MENU_LABEL+i, labels[i].left, labels[i].top, labels[i].right, titles[i]))
                    return 0;
                PlaceControl(static_cast<CNIFWnd*>(GetChildById(PAGE_POTION+i)), tabs[i], origin);
            }
            RECT filterBox,filterBg;
            if (!menu.Rect(23,5,filterBox) || !menu.Rect(23,9,filterBg)) return 0;
            filterBox.top+=FILTER_ROW_HEIGHT;
            filterBg.top+=FILTER_ROW_HEIGHT;
            huntSwitch.top+=FILTER_ROW_HEIGHT;
            const int rowY=options[2].top+FILTER_ROW_HEIGHT;
            if (!Picture(this,MENU_FILTER_BOX,filterBox,"interface\\macro\\macro_box.ddj") ||
                !Picture(this,MENU_FILTER_BG,filterBg,"interface\\macro\\macro_iconbg.ddj") ||
                !CreateLabel(this,MENU_FILTER_LABEL,labels[2].left,labels[2].top+FILTER_ROW_HEIGHT,
                    labels[2].right,L"Pet Filter") ||
                !CreateButton(this,MENU_FILTER_OPTIONS,options[2].left,rowY,options[2].right,
                    MacroText(L"UIIT_OLDSRO_MACRO_OPTIONS",L"Ayarlar")))
                return 0;
            const int switches[] = { MENU_POTION_SWITCH, MENU_SKILL_SWITCH, MENU_HUNT_SWITCH, MENU_FILTER_SWITCH };
            for (int k=0; k<int(_countof(switches)); ++k)
            {
                RECT r=huntSwitch;
                if (switches[k]!=MENU_FILTER_SWITCH && !menu.Rect(21+k,10,r))
                    return 0;
                CNIFButton* toggle = CreateButton(this,switches[k],r.left,r.top,r.right,L"");
                if (!toggle)
                    return 0;
                PlaceControl(toggle,r,origin);
            }
            RECT panel;
            if (settings.Rect(240, 2, panel))
                PlaceControl(pPanel, panel, origin);
            RECT heading = {25,77,651,18}, status = {30,148,640,20};
            if (hasTime)
                timeLayout.Rect(240,12,status);
            PlaceControl(m_pDescription,heading,origin);
            PlaceControl(m_pStatus,status,origin);
            if (!CreateLabel(this,GUIDE_TEXT,30,106,640,L"") ||
                !CreateLabel(this,POTION_SLOT_HEADER,30,132,636,MacroText(L"UIIT_OLDSRO_MACRO_SILMEK_ICIN_ESYA_YUVASINA_SAG_TIKLAYIN", L"Silmek i\u00e7in e\u015fya yuvas\u0131na sa\u011f t\u0131klay\u0131n.")))
                return 0;
            static_cast<CNIFStatic*>(GetChildById(POTION_SLOT_HEADER))->SetLayoutValue1(0);
            RECT characterTab, petTab, characterPage, petPage;
            if (!settings.Rect(95,14,characterTab,240) || !settings.Rect(95,15,petTab,240) ||
                !settings.Rect(95,71,characterPage,240) || !settings.Rect(95,72,petPage,240))
                return 0;
            CNIFButton* pt = CreateButton(this,POTION_TAB,characterTab.left,characterTab.top,characterTab.right,MacroText(L"UIIT_OLDSRO_MACRO_CHARACTER", L"Karakter"));
            CNIFButton* pet = CreateButton(this,PET_TAB,petTab.left,petTab.top,petTab.right,MacroText(L"UIIT_OLDSRO_MACRO_PET", L"Pet"));
            if (!pt || !pet)
                return 0;
            const int tabs=petTab.left+petTab.right-characterTab.left;
            characterTab.right=petTab.right=tabs/3-3;
            petTab.left=characterTab.left+2*(tabs/3);
            RECT vt=characterTab;
            vt.left+=tabs/3;
            CNIFButton* vigor=CreateButton(this,VIGOR_TAB,vt.left,vt.top,vt.right,L"Vigor");
            RECT bg,cell;
            if (!vigor || !settings.Rect(103,16,bg) || !settings.Rect(103,17,cell) ||
                !Picture(this,POTION_BG+MACRO_VIGOR,bg,settings.Texture(103,16)) ||
                !CreatePotionCell(this,POTION_ICON+MACRO_VIGOR,cell) ||
                !CreateLabel(this,VIGOR_NAME,bg.left+bg.right+12,bg.top+6,300,L"Vigor  (HP + MP)")) return 0;
            PlaceControl(vigor,vt,origin);
            for (int v=0;v<2;++v)
            {
                RECT track,check,caption;
                if (!settings.Rect(103+v,23,track,71) || !settings.Rect(103+v,22,check,71) ||
                    !settings.Rect(103+v,46,caption,71)) return 0;
                const int delta=bg.top+bg.bottom+12-track.top+v*46;
                track.top+=delta;
                caption.top+=delta;
                check.top+=delta;
                if (!CGWnd::CreateWnd(this,&g_CNIFCheckBoxRuntimeClass,&check,VIGOR_CHECK+v,0) ||
                    !CreateLabel(this,VIGOR_LABEL+v,caption.left,caption.top,caption.right,v ? L"MP" : L"HP") ||
                    !CreatePotionSlider(this,VIGOR_BAR+v,track) ||
                    !CreateThresholdLabel(this,VIGOR_PERCENT+v,caption)) return 0;
            }
            PlaceControl(pt,characterTab,origin);
            PlaceControl(pet,petTab,origin);
            for (int k=0; k<AUTO_POTION_COUNT; ++k)
            {
                const int parent = k==AUTO_POTION_CURE ? 61 : 103+k;
                const int group = k==AUTO_POTION_CURE ? 105 : 71;
                RECT enabled, name;
                if (!settings.Rect(parent,22,enabled,group) || !settings.Rect(parent,46,name,group))
                    return 0;
                SPotionControls& row = m_aPotion[k];
                PlaceControl(row.pEnabled,enabled,origin);
                PlaceControl(row.pName,name,origin);
                if (k==AUTO_POTION_CURE)
                    continue;
                RECT track;
                if (!settings.Rect(parent,23,track,group))
                    return 0;
                m_thresholdSliders[k]=CreatePotionSlider(this,POTION_SLIDER+k,track);
                if (!m_thresholdSliders[k] || !CreateThresholdLabel(this,POTION_PERCENT+k,name))
                    return 0;
            }

            // Potion page 72 is stored outside the frame in the editor.
            const int petX=characterPage.left-petPage.left;
            const int petY=characterPage.top-petPage.top;
            if (!CreateLabel(this,PET_FIRST,characterPage.left,characterPage.top+220,610,
                MacroText(L"UIIT_OLDSRO_MACRO_CAGIRMA_VE_DIRILTME_ICIN_CANTADA_TEK_BIR_SAVAS_P", L"\u00c7a\u011f\u0131rma ve diriltme i\u00e7in \u00e7antada tek bir sava\u015f peti olmal\u0131.")))
                return 0;
            const int petRecords[] = {103,104,80,81,82};
            const wchar_t* petOptions[] = { MacroText(L"UIIT_OLDSRO_MACRO_HP", L"HP"), MacroText(L"UIIT_OLDSRO_MACRO_PET_HUNGER", L"A\u00e7l\u0131k"), MacroText(L"UIIT_OLDSRO_MACRO_PET_CURE", L"Anormal durum"), MacroText(L"UIIT_OLDSRO_MACRO_PET_REVIVE", L"Diriltme"), MacroText(L"UIIT_OLDSRO_MACRO_PET_SUMMON", L"\u00c7a\u011f\u0131rma") };
            for (int k=0;k<PET_OPTION_COUNT;++k)
            {
                const int parent=petRecords[k];
                const int group=k<2 ? 72 : 105;
                const int labelId=k==PET_FEED ? 47 : 46;
                RECT icon, item, label, check;
                if (!settings.Rect(parent,16,icon,group) || !settings.Rect(parent,17,item,group) ||
                    !settings.Rect(parent,labelId,label,group) || !settings.Rect(parent,22,check,group))
                    return 0;
                icon.left+=petX;
                icon.top+=petY;
                check.left+=petX;
                check.top+=petY;
                item.left+=petX;
                item.top+=petY;
                if (!Picture(this,PET_FIRST+1+k,icon,settings.Texture(parent,16,group)) ||
                    !CreatePotionCell(this,PET_ICON+k,item) ||
                    !CreateLabel(this,PET_FIRST+6+k,label.left+petX,label.top+petY,label.right,petOptions[k]) ||
                    !CGWnd::CreateWnd(this,&g_CNIFCheckBoxRuntimeClass,&check,PET_CHECK+k,0))
                    return 0;
                if (k>=2)
                    continue;
                RECT track;
                if (!settings.Rect(parent,23,track,group))
                    return 0;
                track.left+=petX;
                track.top+=petY;
                label.left+=petX;
                label.top+=petY;
                if (!CreatePotionSlider(this,PET_SLIDER+k,track) ||
                    !CreateThresholdLabel(this,PET_PERCENT+k,label))
                    return 0;
            }
            CNIFButton* save=CreateButton(this,SAVE_PAGE,0,0,112,MacroText(L"UIIT_OLDSRO_MACRO_SAVE", L"Kaydet"));
            CNIFButton* cancel=CreateButton(this,CANCEL_PAGE,0,0,112,MacroText(L"UIIT_OLDSRO_MACRO_CANCEL", L"\u0130ptal"));
            if (!save || !cancel)
                return 0;
            PlaceControl(save,actions[0],origin);
            PlaceControl(cancel,actions[1],origin);
            const char* saveSkin=settings.Texture(240,3);
            const char* cancelSkin=settings.Texture(240,4);
            if (saveSkin)
                save->SetPrimaryTextureName(LString(saveSkin),0,0);
            if (cancelSkin)
                cancel->SetPrimaryTextureName(LString(cancelSkin),0,0);
            RECT run={535,485,112,24};
            PlaceControl(m_pStart,run,origin);
            PlaceControl(m_pStop,run,origin);
            RECT label, slots, learned, attackTab, buffTab, leftLabel;
            if (hasSkills &&
                skills.Rect(215, 35, label) && skills.Rect(215, 49, slots) &&
                skills.Rect(215, 42, learned) && skills.Rect(215, 243, attackTab) &&
                skills.Rect(215, 244, buffTab) && skills.Rect(215, 34, leftLabel))
            {
                label.left += anchor.left;
                label.top += anchor.top;
                PlaceControl(m_pSkillTitle, label, origin);
                m_pSkillTitle->SetText(MacroText(L"UIIT_OLDSRO_MACRO_KULLANIM_SIRASI", L"Kullan\u0131m s\u0131ras\u0131"));
                if (!CreateButton(this, GRID_ATTACK, anchor.left+attackTab.left, anchor.top+attackTab.top, attackTab.right, MacroText(L"UIIT_OLDSRO_MACRO_SALDIRI", L"Sald\u0131r\u0131")) ||
                    !CreateButton(this, GRID_BUFF, anchor.left+buffTab.left, anchor.top+buffTab.top, buffTab.right, MacroText(L"UIIT_OLDSRO_MACRO_BUFF", L"Buff")) ||
                    !CreateLabel(this, GRID_LEARNED_LABEL, anchor.left+leftLabel.left, anchor.top+leftLabel.top, leftLabel.right, MacroText(L"UIIT_OLDSRO_MACRO_OGRENILMIS_BECERILER", L"\u00d6\u011frenilmi\u015f beceriler")) ||
                    !CreateButton(this, GRID_PREV, anchor.left+312, anchor.top+learned.top+3, 18, L"<") ||
                    !CreateButton(this, GRID_NEXT, anchor.left+312, anchor.top+learned.top+150, 18, L">"))
                    return 0;
                RECT eq;
                if (!skills.Rect(215,53,eq))
                    return 0;
                eq.left+=anchor.left;
                eq.top+=anchor.top;
                if (!Picture(this,EQUIP_PANEL,eq,"interface\\ifcommon\\bg_tile\\com_bg_tile_a.ddj"))
                    return 0;
                for (int k=0; k<2; ++k)
                {
                    RECT bg, icon, text;
                    if (!skills.Rect(215,k ? 54 : 51,bg) || !skills.Rect(215,17+k,icon) ||
                        !skills.Rect(215,k ? 56 : 50,text))
                        return 0;
                    bg.left+=anchor.left;
                    bg.top+=anchor.top;
                    icon.left+=anchor.left;
                    icon.top+=anchor.top;
                    if (!Picture(this,EQUIP_BG+k,bg,"interface\\messagebox\\msgbox_itemwindow.ddj") ||
                        !CGWnd::CreateWnd(this,&cellClass,&icon,EQUIP_ICON+k,0) ||
                        !CreateLabel(this,EQUIP_NAME+k,anchor.left+text.left,anchor.top+text.top,text.right,k ? MacroText(L"UIIT_OLDSRO_MACRO_KALKAN", L"Kalkan") : MacroText(L"UIIT_OLDSRO_MACRO_SILAH", L"Silah")))
                        return 0;
                }
                for (int i = 0; i < CATALOG_SIZE + ORDER_SIZE; ++i)
                {
                    const bool source = i < CATALOG_SIZE;
                    const int n = source ? i : i-CATALOG_SIZE;
                    RECT cell;
                    // The editor stores the two middle cells of row two in reverse ID order.
                    int record = (source ? 116 : 160)+n;
                    if (record == 171 || record == 172)
                        record = 343-record;
                    if (!skills.Rect(215,record,cell))
                        return 0;
                    cell.left+=anchor.left;
                    cell.top+=anchor.top;
                    RECT border = {cell.left-2,cell.top-2,36,36};
                    if (!Picture(this,GRID_BORDER+i,border,"interface\\messagebox\\msgbox_itemwindow.ddj"))
                        return 0;
                    CNIFWnd* wnd = static_cast<CNIFWnd*>(CGWnd::CreateWnd(this, &cellClass, &cell,
                        (source ? GRID_CATALOG : GRID_ORDER)+n, 0));
                    if (!wnd)
                        return 0;
                    SetDefaultFont(wnd);
                    wnd->m_dwPreOverlayColor = 0xF0070707;
                    wnd->AddStyle(CNIFWnd::STYLE_TOOLTIP);
                }
                m_gridReady = true;
            }
            RECT huntArea;
            if (hasHunt && hunt.Rect(98,99,huntArea))
            {
                const int x=anchor.left+huntArea.left+16;
                const int y=anchor.top+huntArea.top;
                const int cardWidth=(huntArea.right-48)/2;
                const int cardX[]={x,x+cardWidth+16};
                CNIFStatic* heading=CreateLabel(this,HUNT_HEADING,x,y-34,174,
                    MacroText(L"UIIT_OLDSRO_MACRO_OTOMATIK_AV_AYARLARI",L"Otomatik av ayarlar\u0131"));
                if (!heading)
                    return 0;
                heading->SetLayoutValue1(0);
                const int width=huntArea.right-32;
                RECT view={x,y+43,164,164};
                const RECT chaseBox={x+290,y+12,120,22};
                m_chase=CreateHuntCombo(this,MAP_CHASE,chaseBox);
                RECT pickupBox={x+495,y+178,110,22};
                CNIFComboBox* pickup=CreateHuntCombo(this,PICK_RADIUS,pickupBox);
                if (!pickup || !CreateLabel(this,PICK_LABEL,x+334,y+181,155,L"Toplama mesafesi")) return 0;
                for (unsigned distance=1;distance<=5;++distance)
                {
                    wchar_t text[16];
                    swprintf_s(text,16,L"%u m",distance);
                    pickup->AppendItem(text);
                }
                pickup->SetSelection(4);
                for (int row=0;row<7;++row)
                {
                    CNIFStatic* label=CreateLabel(this,STATS+row,x+8,y+6+row*29,width-16,L"");
                    if (!label) return 0;
                    label->SetLayoutValue1(0);
                }
                if (!CreateRules(x,y) ||
                    !CreateButton(this,HUNT_SESSION,x+width-430,y-38,96,L"Oturum") ||
                    !CreateButton(this,MAP_TRIP,x+409,y+181,105,L"Alana git") ||
                    !CreateButton(this,HUNT_TARGET,x+width-328,y-38,100,L"Hedefler") ||
                    !m_chase || !CGWnd::CreateWnd(this,&huntMapClass,&view,MAP_VIEW,0) ||
                    !CreateButton(this,HUNT_GENERAL,x+width-222,y-38,106,L"Ayarlar") ||
                    !CreateButton(this,HUNT_MAP,x+width-110,y-38,110,L"Harita") ||
                    !CreateLabel(this,MAP_CHASE_TITLE,x+150,y+14,135,L"Takip mesafesi") ||
                    !CreateButton(this,MAP_SHAPE,x+420,y+11,100,L"\u00c7okgen \u00e7iz") ||
                    !CreateButton(this,MAP_UNDO,x+526,y+11,82,L"Geri al") ||
                    !CreateButton(this,MAP_HERE,x+176,y+181,119,L"Konumumu se\u00e7") ||
                    !CreateButton(this,MAP_CLEAR,x+299,y+181,106,L"Merkezi sil") ||
                    !CreateButton(this,MAP_MINUS,x+width-88,y+181,40,L"-") ||
                    !CreateButton(this,MAP_PLUS,x+width-42,y+181,40,L"+"))
                    return 0;
                RECT editBox={x+254,y+119,211,22};
                RECT listBox={x+254,y+149,211,22};
                m_areaName=static_cast<CNIFEdit*>(CGWnd::CreateWnd(this,&g_CNIFEditRuntimeClass,&editBox,MAP_NAME,0));
                m_areaList=CreateHuntCombo(this,MAP_LIST,listBox);
                if (!m_areaName || !m_areaName->m_hEdit || !m_areaList ||
                    !CreateLabel(this,MAP_NAME_LABEL,x+177,y+121,75,L"Alan ad\u0131") ||
                    !CreateLabel(this,MAP_LIST_LABEL,x+177,y+151,75,L"Alanlar") ||
                    !CreateButton(this,MAP_STORE,x+470,y+118,138,L"Listeye kaydet") ||
                    !CreateButton(this,MAP_LOAD,x+470,y+148,77,L"Y\u00fckle") ||
                    !CreateButton(this,MAP_ERASE,x+552,y+148,56,L"Sil"))
                    return 0;
                SetDefaultFont(m_areaName);
                m_areaName->m_bConsumeMouse=TRUE;
                m_areaName->m_dwPreOverlayColor=0xEF10161E;
                m_areaName->m_nMaxLength=HUNT_AREA_NAME_LENGTH;
                m_areaName->AddEditStyle(CNIFEdit::EDIT_STYLE_PASTE);
                m_areaName->SetText(L"");
                m_areaList->SetMaxVisibleItems(5);
                for (int row=0;row<3;++row)
                {
                    CNIFStatic* note=CreateLabel(this,MAP_HISTORY+row,x+182,y+117+row*20,width-185,L"");
                    if (!note) return 0;
                    note->SetLayoutValue1(0);
                }
                for (int line=0;line<4;++line)
                {
                    CNIFStatic* info=CreateLabel(this,MAP_INFO+line,x+182,y+43+line*18,width-185,L"");
                    if (!info) return 0;
                    info->SetLayoutValue1(0);
                }
                m_chase->AppendItem(L"S\u0131n\u0131rs\u0131z");
                for (int step=1;step<=MAX_RANGE_TENS;++step)
                {
                    wchar_t text[16];
                    swprintf_s(text,_countof(text),L"%d m",step*10);
                    m_chase->AppendItem(text);
                }
                m_chase->SetSelection(0);
                const int split=140+(width-140)/2;
                const RECT rangeTitle={x,y+12,58,22};
                const RECT rangeBox={x+60,y+12,70,22};
                m_pRangeTitle->SetText(MacroText(L"UIIT_OLDSRO_MACRO_RADIUS",L"Yar\u0131\u00e7ap"));
                const RECT filterBox={x+186,y+12,split-196,22};
                const RECT searchBox={x+split+48,y+12,width-split-48,22};
                CNIFStatic* filterTitle=CreateLabel(this,FILTER_LABEL,x+140,y+14,46,
                    MacroText(L"UIIT_OLDSRO_MACRO_TARGET",L"Hedef"));
                CNIFStatic* searchTitle=CreateLabel(this,SEARCH_LABEL,x+split,y+14,48,
                    MacroText(L"UIIT_OLDSRO_MACRO_SEARCH",L"Arama"));
                m_filter=CreateHuntCombo(this,FILTER_LIST,filterBox);
                m_search=CreateHuntCombo(this,SEARCH_LIST,searchBox);
                if (!filterTitle || !searchTitle || !m_filter || !m_search)
                    return 0;
                filterTitle->SetLayoutValue1(0);
                searchTitle->SetLayoutValue1(0);
                m_filter->AppendItem(MacroText(L"UIIT_OLDSRO_MACRO_ALL",L"T\u00fcm\u00fc"));
                m_filter->AppendItem(MacroText(L"UIIT_OLDSRO_MACRO_NORMAL",L"Sadece normal"));
                m_filter->AppendItem(MacroText(L"UIIT_OLDSRO_MACRO_NO_GIANT",L"Dev hari\u00e7"));
                m_filter->AppendItem(MacroText(L"UIIT_OLDSRO_MACRO_CHAMP_FIRST",L"\u00d6nce \u015fampiyon"));
                m_filter->AppendItem(MacroText(L"UIIT_OLDSRO_MACRO_GIANT_FIRST",L"\u00d6nce dev"));
                m_search->AppendItem(MacroText(L"UIIT_OLDSRO_MACRO_SWEEP",L"Devriye"));
                m_search->AppendItem(MacroText(L"UIIT_OLDSRO_MACRO_COMPACT",L"Dar devriye"));
                m_search->AppendItem(MacroText(L"UIIT_OLDSRO_MACRO_WAIT",L"Yerinde bekle"));
                m_filter->SetSelection(CICMonster::ALL_MOBS);
                m_search->SetSelection(SWEEP);
                PlaceControl(m_pRangeTitle,rangeTitle,origin);
                PlaceControl(m_pRange,rangeBox,origin);
                // Resizing the combo reloads the default arrow textures.
                CNIFButton* rangeArrow=m_pRange->m_pArrowButton;
                rangeArrow->SetDisabledTexture(rangeArrow->m_primaryTextureName);
                m_pRangeTitle->SetLayoutValue1(0);
                const wchar_t* cardTitles[]={
                    MacroText(L"UIIT_OLDSRO_MACRO_HUNT_COMBAT",L"Av davran\u0131\u015f\u0131"),
                    MacroText(L"UIIT_OLDSRO_MACRO_HUNT_SUPPLIES",L"Malzeme ve d\u00f6n\u00fc\u015f")
                };
                for (int i=0;i<2;++i)
                {
                    CNIFStatic* card=CreateLabel(this,HUNT_CARD+i,cardX[i],y+53,cardWidth,L"");
                    CNIFStatic* title=CreateLabel(this,HUNT_CARD_TITLE+i,cardX[i]+14,y+65,cardWidth-28,cardTitles[i]);
                    if (!card || !title)
                        return 0;
                    card->SetExtent(cardWidth,152);
                    card->m_dwPreOverlayColor=0xD0222930;
                    card->m_bConsumeMouse=FALSE;
                    title->SetLayoutValue1(0);
                }
                const int columns[OPTION_COUNT]={0,0,1,1,1,1,0,0};
                const int rows[OPTION_COUNT]={0,1,0,1,3,2,3,2};
                const wchar_t* names[OPTION_COUNT] = {
                    MacroText(L"UIIT_OLDSRO_MACRO_HUNT_BERSERK",L"Berserk"),
                    MacroText(L"UIIT_OLDSRO_MACRO_HUNT_REVIVE",L"Dirilme"),
                    MacroText(L"UIIT_OLDSRO_MACRO_HUNT_TIMED_RETURN",L"S\u00fcreli d\u00f6n\u00fc\u015f"),
                    MacroText(L"UIIT_OLDSRO_MACRO_HUNT_REPAIR",L"Tamir (%10)"),
                    MacroText(L"UIIT_OLDSRO_MACRO_CANTA_DOLUNCA_SEHRE_DON",L"\u00c7anta dolunca \u015fehre d\u00f6n"),
                    MacroText(L"UIIT_OLDSRO_MACRO_HP_MP_IKSIRI_BITINCE_SEHRE_DON",L"HP/MP iksiri bitince \u015fehre d\u00f6n"),
                    MacroText(L"UIIT_OLDSRO_MACRO_OTOMATIK_TOPLAMA",L"Otomatik toplama"),
                    MacroText(L"UIIT_STT_SRO_MACRO_AUTO_HUNTING_WHAN_POTION",L"Energy of Life kullan")
                };
                for (int i = 0; i < OPTION_COUNT; ++i)
                {
                    const int rowX=cardX[columns[i]]+14;
                    const int rowY=y+87+rows[i]*27;
                    const bool list=i<MODE_COUNT;
                    const int labelX=list ? rowX : rowX+24;
                    const int labelWidth=list ? 104 : cardWidth-52;
                    CNIFStatic* title=CreateLabel(this,HUNT_LABEL+i,labelX,rowY,labelWidth,names[i]);
                    if (!title)
                        return 0;
                    title->SetLayoutValue1(0);
                    title->SetVisible(0);
                    if (list)
                    {
                        RECT select={rowX+106,rowY-2,cardWidth-134,22};
                        m_huntModes[i]=CreateHuntCombo(this,HUNT_MODE+i,select);
                        if (!m_huntModes[i])
                            return 0;
                        m_huntModes[i]->AppendItem(MacroText(L"UIIT_OLDSRO_MACRO_HUNT_OFF",L"Kapal\u0131"));
                        m_huntModes[i]->SetSelection(MODE_OFF);
                        m_huntModes[i]->SetVisible(0);
                        continue;
                    }
                    RECT box={rowX,rowY+1,16,16};
                    m_huntOptions[i] = static_cast<CNIFCheckBox*>(CGWnd::CreateWnd(this,
                        &g_CNIFCheckBoxRuntimeClass, &box, HUNT_OPTION+i, 0));
                    if (!m_huntOptions[i])
                        return 0;
                    m_huntOptions[i]->SetChecked(0);
                    m_huntOptions[i]->SetVisible(0);
                }
                m_huntModes[BERSERK]->AppendItem(MacroText(L"UIIT_OLDSRO_MACRO_BERSERK_5_KURE",L"5 k\u00fcrede kullan"));
                m_huntModes[REVIVE]->AppendItem(MacroText(L"UIIT_STT_SRO_MACRO_AUTO_HUNTING_AUTO_REVIVAL_USE_SCROLL",L"Dirilme par\u015f\u00f6meni"));
                m_huntModes[REVIVE]->AppendItem(MacroText(L"UIIT_STT_SRO_MACRO_AUTO_HUNTING_AUTO_REVIVAL_STANBY",L"Dirilmeyi bekle"));
                const wchar_t* returnKeys[]={L"UIIT_STT_SRO_MACRO_AUTO_HUNTING_AUTO_RETURN_1TIME",
                    L"UIIT_STT_SRO_MACRO_AUTO_HUNTING_AUTO_RETURN_3TIME",L"UIIT_STT_SRO_MACRO_AUTO_HUNTING_AUTO_RETURN_5TIME",
                    L"UIIT_STT_SRO_MACRO_AUTO_HUNTING_AUTO_RETURN_10TIME"};
                for (size_t i=1;i<_countof(kHuntReturnHours);++i)
                {
                    wchar_t hours[32];
                    swprintf_s(hours,_countof(hours),L"%lu saat sonra",kHuntReturnHours[i]);
                    m_huntModes[RETURN_TIME]->AppendItem(MacroText(returnKeys[i-1],hours));
                }
                m_huntModes[REPAIR]->AppendItem(MacroText(L"UIIT_STT_SRO_MACRO_AUTO_HUNTING_AUTO_REPAIR_USE_HAMMER",L"Tamir \u00e7ekici kullan"));
                m_huntModes[REPAIR]->AppendItem(MacroText(L"UIIT_STT_SRO_MACRO_AUTO_HUNTING_AUTO_REPAIR_TOWN",L"\u015eehre d\u00f6n"));
            }
        }
    }
    if (m_hasLayout)
    {
        if (m_gridReady)
        {
            for (int i = 0; i < CATALOG_SIZE + ORDER_SIZE; ++i)
            {
                const int id = i < CATALOG_SIZE ? GRID_CATALOG + i : GRID_ORDER + i - CATALOG_SIZE;
                CGWnd* cell = GetChildById(id);
                if (!cell || !cell->IsKindOf(&cellClass))
                    return 0;
            }
            OutputDebugStringA("Macro: learned and ordered skill grids created.\n");
        }
        if (GetCurrentDisplayConfig()->nScreenWidth >= m_menuRoot.right+m_settingsRoot.right)
        {
            // Keep both sets of controls in the same message map while docking their frames.
            for (int id=PAGE_POTION; id<=LAST_WIDGET; ++id)
            {
                if ((id>=MENU_POTION && id<=MENU_FILTER_OPTIONS) || id==MENU_TILE || id==MENU_FRAME)
                    continue;
                if (CGWnd* child = GetChildById(id))
                {
                    POINT pos;
                    child->GetPosition(&pos);
                    static_cast<CNIFWnd*>(child)->MoveTo(pos.x+m_menuRoot.right,pos.y);
                }
            }
            m_settingsRoot.right+=m_menuRoot.right;
        }
        OutputDebugStringA("Macro: menu and settings created from Media.pk2 layouts.\n");
    }
    m_bReady = true;
    return 1;
}

bool CNIFMacroWnd::OpenSettings(bool show)
{
    CAutoPotion* pAutoPotion = g_pCGInterface ? g_pCGInterface->GetAutoPotionManager() : NULL;
    if (!m_bReady || !pAutoPotion)
        return false;
    LoadPetFilter();

    if (!show)
        SetVisible(0);
    SyncProfile();
    if (!show)
        return true;
    LoadPotionRows();
    if (m_hasLayout)
    {
        if (m_gridReady)
            RefreshSkillGrid();
        ShowMenu();
    }
    else
        SelectPage(PAGE_POTION);
    SetVisible(1);
    return true;
}

bool CNIFMacroWnd::SendMacro(BYTE op,BYTE feature,const void* data,unsigned size)
{
    if (!g_pLocalPlayer || m_syncOwner!=g_pLocalPlayer->m_dwGID)
        return false;
    if (op!=SroMacro::Sync && (!m_synced || (m_pending>=0 && GetTickCount()-m_requestTime>=5000)))
    {
        m_synced=false;
        SyncProfile();
        SetMacroStatus(PAGE_POTION+feature,L"Macro profili sunucudan bekleniyor.");
        return false;
    }
    if (m_pending>=0 || !BeginNetRequest(SroMacro::Request,FALSE))
    {
        SetMacroStatus(PAGE_POTION+feature,L"Sunucu yan\u0131t\u0131 bekleniyor.");
        return false;
    }
    CMsgStreamBuffer msg(SroMacro::Request);
    msg << op << feature;
    if (op!=SroMacro::Toggle) msg << BYTE(SroMacro::Version);
    msg.WriteBytes(data,size);
    if(op==SroMacro::Save && feature==SroMacro::Hunt)
    {
        HuntProfileV5 map;
        EncodePreferences(m_pendingPreferences,&map);
        msg.WriteBytes(&map,sizeof(map));
    }
    if (op==SroMacro::Toggle)
        m_requestedState=*static_cast<const BYTE*>(data);
    if (op==SroMacro::Save)
        CopyMemory(SroMacro::Section(m_pendingProfile,feature),data,size);
    m_pending=op*3+feature;
    m_requestTime=GetTickCount();
    SendNetMessage(&msg);
    return true;
}

void CNIFMacroWnd::SyncProfile()
{
    if (!g_pLocalPlayer || !g_pCGInterface || !g_pCGInterface->GetAutoPotionManager()) return;
    const DWORD owner=g_pLocalPlayer->m_dwGID;
    if (m_syncOwner==owner)
    {
        if (m_pending>=0 && GetTickCount()-m_requestTime<5000) return;
        if (m_synced && m_pending<0) return;
    }
    ZeroMemory(&dbSettings,sizeof(dbSettings));
    dbSettings.gid=owner;
    m_syncOwner=owner;
    m_pending=-1;
    m_synced=false;
    LoadSkillOrders();
    LoadHuntSettings();
    SroMacro::Profile seed;
    ZeroMemory(&seed,sizeof(seed));
    CopyMemory(seed.skill.order,m_savedOrder,sizeof(m_savedOrder));
    CopyMemory(&seed.hunt,&m_savedHunt,sizeof(seed.hunt));
    CAutoPotion* pot=g_pCGInterface->GetAutoPotionManager();
    for (int i=0;i<AUTO_POTION_COUNT;++i)
    {
        seed.potion.item[i]=GetMacroPotionItem(i);
        seed.potion.enabled[i]=seed.potion.item[i] && pot->GetPotionConfig(i)->bEnabled;
        seed.potion.percent[i]=pot->GetPotionConfig(i)->byPercent;
    }
    SPetPotionSettings pet=GetPetPotionSettings();
    CopyMemory(seed.potion.petItem,pet.item,sizeof(pet.item));
    seed.potion.vigor=GetMacroVigor();
    seed.potion.petMask=pet.enabled;
    // Older pet records can contain an enabled slot without an item reference.
    for (int i=0;i<PET_OPTION_COUNT;++i)
        if (!pet.item[i]) seed.potion.petMask&=~(1U<<i);
    seed.potion.petHp=pet.hpPercent;
    seed.potion.petHunger=pet.hungerPercent;
    SendMacro(SroMacro::Sync,SroMacro::Potion,&seed,sizeof(seed));
}

void CNIFMacroWnd::ApplySection(BYTE feature,SroMacro::Profile& profile)
{
    if (feature==SroMacro::Potion)
    {
        SroMacro::PotionSettings& p=profile.potion;
        SPetPotionSettings pet={0};
        CopyMemory(pet.item,p.petItem,sizeof(pet.item));
        pet.enabled=p.petMask;
        pet.hpPercent=p.petHp;
        pet.hungerPercent=p.petHunger;
        BYTE flags[3],pct[3];
        for (int i=0;i<3;++i) { flags[i]=(BYTE)p.enabled[i]; pct[i]=(BYTE)p.percent[i]; }
        SetMacroVigor(p.vigor);
        ApplyMacroPotionProfile(*g_pCGInterface->GetAutoPotionManager(),p.item,flags,pct,pet);
        LoadPotionRows();
    }
    else if (feature==SroMacro::Skill)
    {
        CopyMemory(m_savedOrder,profile.skill.order,sizeof(m_savedOrder));
        CopyMemory(m_order,m_savedOrder,sizeof(m_order));
        RefreshSkillGrid();
    }
    else
    {
        CopyMemory(&m_savedHunt,&profile.hunt,sizeof(m_savedHunt));
        ApplyHuntSettings();
    }
}

void CNIFMacroWnd::SetServerState(int page,bool active)
{
    if (page==PAGE_POTION)
    {
        const bool changed=IsMacroPotionPaused()==active;
        SetMacroPotionPaused(!active);
        if (changed)
            SetMacroStatus(page,active ?
                MacroText(L"UIIT_OLDSRO_MACRO_OTOMATIK_IKSIR_ETKIN", L"Otomatik iksir etkin.") :
                MacroText(L"UIIT_OLDSRO_MACRO_OTOMATIK_IKSIR_DURDU", L"Otomatik iksir durdu."),true);
    }
    else if (active!=IsModeRunning(page))
    {
        m_applyingReply=true;
        if (active) StartMacro(page);
        else
        {
            if (page==PAGE_HUNTING) m_huntSwitchTime=GetTickCount();
            StopMode(page,L"Macro durduruldu.");
        }
        m_applyingReply=false;
        if (active && !IsModeRunning(page))
        {
            // Local resource/timer failure after server acceptance.
            CMsgStreamBuffer stop(SroMacro::Request);
            stop << BYTE(SroMacro::Toggle) << BYTE(page-PAGE_POTION) << BYTE(0);
            SendNetMessage(&stop);
        }
    }
    RefreshMenuIcons();
}

void CNIFMacroWnd::ReceiveMacro(CMsgStreamBuffer* msg)
{
    CGWnd* wnd=g_pCGInterface ? g_pCGInterface->GetChildById(CNIFMacroWnd::WINDOW_ID) : NULL;
    CNIFMacroWnd* macro=wnd && wnd->IsKindOf(&g_CNIFMacroWndRuntimeClass)?static_cast<CNIFMacroWnd*>(wnd):NULL;
    if(msg->m_nWritten-msg->m_nRead>=8)
    {
        BYTE op,key; WORD status; DWORD gid;
        *msg >> op >> key;
        if(op==SroMacro::SeedSetting || op==SroMacro::StoreSetting)
        {
            *msg >> status >> gid;
            if(g_pLocalPlayer && gid==g_pLocalPlayer->m_dwGID)
            {
                if(key==SroMacro::Visibility)
                {
                    BYTE flags=255;
                    if(msg->m_nWritten-msg->m_nRead==1) *msg >> flags;
                    CIFTitleWnd::ReceiveVisibility(gid,status==1,flags);
                }
                else if(macro && gid==dbSettings.gid && key>=2 && key<SroMacro::EndArea)
                    macro->ReceiveSetting(op,key,status==1,*msg);
            }
            msg->m_nRead=msg->m_nWritten;
            return;
        }
        msg->m_nRead-=2;
    }
    if(macro) macro->ApplyReply(*msg);
    msg->m_nRead=msg->m_nWritten;
}

void CNIFMacroWnd::ApplyReply(CMsgStreamBuffer& msg)
{
    using namespace SroMacro;
    if (!g_pLocalPlayer || !m_syncOwner || m_syncOwner!=g_pLocalPlayer->m_dwGID ||
        !g_pCGInterface->GetAutoPotionManager() || msg.m_nWritten-msg.m_nRead<4)
        return;
    BYTE op,feature;
    WORD result;
    msg >> op >> feature >> result;
    if (feature>Hunt || op>Sync || m_pending!=op*3+feature) return;
    if (result!=1)
    {
        m_pending=-1;
        SetMacroStatus(PAGE_POTION+feature,L"GameServer Macro iste\u011fini reddetti.",true);
        return;
    }
    int left=msg.m_nWritten-msg.m_nRead;
    Profile profile;
    ZeroMemory(&profile,sizeof(profile));
    if (op==Toggle && left==1)
    {
        BYTE state;
        msg >> state;
        if (state!=m_requestedState) return;
        m_pending=-1;
        SetServerState(PAGE_POTION+feature,state!=0);
    }
    else if (op==Save && left==0)
    {
        m_pending=-1;
        if (feature==Hunt)
            m_preferences=m_pendingPreferences;
        ApplySection(feature,m_pendingProfile);
        if (feature==Hunt)
        {
            SetMacroStatus(PAGE_HUNTING,L"Av ayarlari sunucuya kaydedildi.");
        }
    }
    else if (op==Sync && left==1+sizeof(Profile))
    {
        BYTE active;
        msg >> active;
        msg.ReadBytes(&profile,sizeof(profile));
        if (active>7 || !Valid(profile)) return;
        m_pending=-1;
        for (int i=Potion;i<=Hunt;++i) ApplySection((BYTE)i,profile);
        m_synced=true;
        ImportSettings();
        for (int i=Hunt;i>=Potion;--i)
            if (!(active&(1U<<i))) SetServerState(PAGE_POTION+i,false);
        for (int i=Potion;i<=Hunt;++i)
            if (active&(1U<<i)) SetServerState(PAGE_POTION+i,true);
    }
}

void CNIFMacroWnd::LoadPotionRows()
{
    CAutoPotion* pAutoPotion = g_pCGInterface ? g_pCGInterface->GetAutoPotionManager() : NULL;
    if (!pAutoPotion)
        return;
    for (BYTE i = 0; i < AUTO_POTION_COUNT; ++i)
    {
        const SAutoPotionConfig* pConfig = pAutoPotion->GetPotionConfig(i);
        SPotionControls& row = m_aPotion[i];
        row.pEnabled->SetChecked(pConfig->bEnabled);
        if (row.pThreshold)
            SetSpinner(row.pThreshold, pConfig->byPercent);
        if (i<AUTO_POTION_CURE && m_thresholdSliders[i])
            m_thresholdSliders[i]->SetPos(pConfig->byPercent,FALSE);
        m_characterItems[i]=GetMacroPotionItem(i);
    }
    if (GetChildById(PET_SLIDER))
    {
        const SroMacro::Vigor vigor=GetMacroVigor();
        m_characterItems[MACRO_VIGOR]=vigor.item;
        for (int v=0;v<2;++v)
        {
            static_cast<CNIFCheckBox*>(GetChildById(VIGOR_CHECK+v))->SetChecked((vigor.mask&(1U<<v))!=0);
            static_cast<CNIFSliderCtrl*>(GetChildById(VIGOR_BAR+v))->SetPos(v ? vigor.mp : vigor.hp,FALSE);
        }
        const SPetPotionSettings saved=GetPetPotionSettings();
        CopyMemory(m_petItems,saved.item,sizeof(m_petItems));
        for (int k=0;k<PET_OPTION_COUNT;++k)
            static_cast<CNIFCheckBox*>(GetChildById(PET_CHECK+k))->SetChecked((saved.enabled & (1U<<k)) != 0);
        static_cast<CNIFSliderCtrl*>(GetChildById(PET_SLIDER))->SetPos(saved.hpPercent,FALSE);
        static_cast<CNIFSliderCtrl*>(GetChildById(PET_SLIDER+1))->SetPos(saved.hungerPercent,FALSE);
    }
    RefreshPotionIcons();
}

void CNIFMacroWnd::ShowAutoHunt()
{
    if (m_showMenu || m_nPage != PAGE_HUNTING)
        SelectPage(PAGE_HUNTING);
}

void CNIFMacroWnd::ShowAutoPotion()
{
    m_vigorPage=m_petPotionPage = false;
    SelectPage(PAGE_POTION);
}

bool CNIFMacroWnd::IsAutoPotionShown() const
{
    return IsVisible() && !m_showMenu && m_nPage == PAGE_POTION;
}

void CNIFMacroWnd::OnSelectPage()
{
    SelectPage(GetMessageSenderControlId());
}

void CNIFMacroWnd::SetLayoutSize(const RECT& root)
{
    SetExtent(root.right, root.bottom);
    const SDisplayConfig* display = GetCurrentDisplayConfig();
    int x = (display->nScreenWidth - root.right) / 2;
    int y = (display->nScreenHeight - root.bottom) / 2;
    MoveTo(x > 0 ? x : 0, y > 0 ? y : 0);
    RebuildGeometry();
}

void CNIFMacroWnd::ShowMenu()
{
    EndTrip(L"");
    m_editClass=-1;
    if (!m_bReady || !m_hasLayout)
        return;
    CloseHuntLists();
    m_showMenu = true;
    for (int id=PAGE_POTION; id<=LAST_WIDGET; ++id)
        if (CGWnd* child=GetChildById(id))
            child->SetVisible((id>=MENU_POTION && id<=MENU_FILTER_OPTIONS) || id==MENU_TILE || id==MENU_FRAME);
    RefreshMenuIcons();
    SetLayoutSize(m_menuRoot);
}

void CNIFMacroWnd::RefreshMenuIcons()
{
    if (!m_hasLayout || !g_pCGInterface || !g_pCGInterface->GetAutoPotionManager())
        return;
    RefreshFilterSwitch();
    const bool enabled=!IsMacroPotionPaused();
    const int ids[]={MENU_POTION_SWITCH,MENU_SKILL_SWITCH,MENU_HUNT_SWITCH};
    const char* names[]={"potion","skill","hunting"};
    const bool active[]={enabled,m_buffEnabled,m_huntEnabled};
    for (int i=0; i<3; ++i)
    {
        char path[100];
        sprintf_s(path,sizeof(path),"interface\\macro\\macro_icon_%s_%s.ddj",names[i],active[i] ? "on" : "off");
        Skin(static_cast<CNIFButton*>(GetChildById(ids[i])),LString(path));
    }
}

void CNIFMacroWnd::RefreshPotionIcons()
{
    for (int i=0;i<=AUTO_POTION_COUNT+PET_OPTION_COUNT;++i)
    {
        const bool pet=i>AUTO_POTION_COUNT;
        const int index=pet ? i-AUTO_POTION_COUNT-1 : i;
        CNIFStatic* icon=static_cast<CNIFStatic*>(GetChildById((pet ? PET_ICON : POTION_ICON)+index));
        if (!icon)
            continue;
        const DWORD refId=pet ? m_petItems[index] : m_characterItems[index];
        CItemData* item=refId ? g_GlobalDataManager.FindItemDataOnDemand(refId) : NULL;
        icon->SetPrimaryTextureName(item ? item->GetRecord()->strAssocFileIcon : LString(),0,0);
        LWString tip = MacroText(L"UIIT_OLDSRO_MACRO_UYGUN_ESYAYI_CANTADAN_BIRAKIN", L"Uygun e\u015fyay\u0131 \u00e7antadan b\u0131rak\u0131n.");
        if (item)
            tip=*g_TextStringManager.GetText(item->GetRecord()->strNameStrID);
        icon->SetTooltipText(&tip);
    }
}

void CNIFMacroWnd::DropPotionItem(CGWnd* source, int x, int y)
{
    if (!IsVisible() || m_showMenu || m_nPage!=PAGE_POTION)
        return;
    const int first=m_petPotionPage ? PET_ICON : POTION_ICON+(m_vigorPage ? MACRO_VIGOR : 0);
    const int count=m_petPotionPage ? int(PET_OPTION_COUNT) : (m_vigorPage ? 1 : int(AUTO_POTION_COUNT));
    for (int i=0;i<count;++i)
    {
        CNIFWnd* target=static_cast<CNIFWnd*>(GetChildById(first+i));
        if (target && target->IsVisible() && target->ContainsPoint(x,y))
        {
            if (target!=source)
                AssignPotionItem(first+i,source);
            return;
        }
    }
}

void CNIFMacroWnd::AssignPotionItem(int control, CGWnd* source)
{
    if (m_showMenu || m_nPage!=PAGE_POTION)
        return;
    const bool pet=control>=PET_ICON && control<PET_ICON+PET_OPTION_COUNT;
    const int index=control-(pet ? PET_ICON : POTION_ICON);
    if (pet!=m_petPotionPage || index<0 || (!pet && (index==MACRO_VIGOR)!=m_vigorPage) ||
        index>=(pet ? int(PET_OPTION_COUNT) : int(AUTO_POTION_COUNT)+1))
        return;
    DWORD& refId=pet ? m_petItems[index] : m_characterItems[index];
    if (!source)
        refId=0;
    else
    {
        CIFMainPopup* popup=g_pCGInterface ? g_pCGInterface->GetMainPopup() : NULL;
        CIFInventory* bag=popup ? popup->GetInventory() : NULL;
        CSOItem* item=NULL;
        if (source->IsKindOf(&potionCellClass) && source->GetParent()==this)
        {
            const int from=source->GetControlId()-(pet ? PET_ICON : POTION_ICON);
            if (!bag || from<0 || from>=(pet ? int(PET_OPTION_COUNT) : int(AUTO_POTION_COUNT)+1))
                return;
            const DWORD carried=pet ? m_petItems[from] : m_characterItems[from];
            for (int i=0;carried && i<bag->GetItemListSize();++i)
            {
                CSOItem* candidate=bag->GetItemAt(i);
                if (candidate && candidate->IsValid() && candidate->GetRefItemId()==carried)
                {
                    item=candidate;
                    break;
                }
            }
        }
        else if (source->IsKindOf(&g_CIFSlotWithHelpRuntimeClass))
        {
            const int slot=static_cast<CIFSlotWithHelp*>(source)->GetSourceIndex();
            if (!bag || slot<0 || slot>=bag->GetItemListSize() || bag->GetSlotWnd(slot)!=source)
            {
                m_pStatus->SetText(MacroText(L"UIIT_OLDSRO_MACRO_ESYAYI_DOGRUDAN_CANTADAN_SURUKLEYIN", L"E\u015fyay\u0131 do\u011frudan \u00e7antadan s\u00fcr\u00fckleyin."));
                return;
            }
            item=bag->GetItemAt(slot);
        }
        else
            return;
        if (!item || !IsMacroPotionItem(*item,pet,index))
        {
            m_pStatus->SetText(MacroText(L"UIIT_OLDSRO_MACRO_BU_ESYA_SECILEN_YUVAYA_UYGUN_DEGIL", L"Bu e\u015fya se\u00e7ilen yuvaya uygun de\u011fil."));
            return;
        }
        refId=item->GetRefItemId();
    }
    RefreshPotionIcons();
    m_pStatus->SetText(MacroText(L"UIIT_OLDSRO_MACRO_DEGISIKLIGI_UYGULAMAK_ICIN_KAYDET_E_BASIN", L"De\u011fi\u015fikli\u011fi uygulamak i\u00e7in Kaydet'e bas\u0131n."));
}

void CNIFMacroWnd::OnMenuAction()
{
    const int id=GetMessageSenderControlId();
    if (id==MENU_POTION_SWITCH)
    {
        CAutoPotion* potion=g_pCGInterface ? g_pCGInterface->GetAutoPotionManager() : NULL;
        if (!potion || (IsMacroPotionPaused() && !HasMacroPotionSetup(*potion)))
        {
            SetMacroStatus(PAGE_POTION,MacroText(L"UIIT_OLDSRO_MACRO_AYARLARDAN_EN_AZ_BIR_IKSIR_ATAYIP_ETKINLESTIRIN", L"Ayarlardan en az bir iksir atay\u0131p etkinle\u015ftirin."),true);
            return;
        }
        BYTE desired=IsMacroPotionPaused() ? 1 : 0;
        SendMacro(SroMacro::Toggle,SroMacro::Potion,&desired,1);
        return;
    }
    if (id<=MENU_HUNT)
    {
        SelectPage(PAGE_POTION+id-MENU_POTION);
        return;
    }
    const int page=id==MENU_HUNT_SWITCH ? PAGE_HUNTING : PAGE_SKILL;
    if (IsModeRunning(page))
        RequestStop(page);
    else
        StartMacro(page);
}

namespace
{
    const wchar_t* const huntClassNames[]={L"Normal",L"\u015eampiyon",L"Dev",L"Elit",L"Unique",L"Di\u011fer"};
    C_ASSERT(_countof(huntClassNames)==HuntRules::CLASSES);
    C_ASSERT(CNIFMacroWnd::ORDER_SIZE==HuntRules::SLOTS);

    void AppendMonster(CNIFComboBox* list,DWORD ref,const wchar_t* prefix)
    {
        CCharacterData* data=g_GlobalDataManager.FindCharacterDataOnDemand(ref);
        const SCharacterRecord* r=data ? data->GetRecord() : NULL;
        const LWString* text=r ? g_TextStringManager.GetText(r->strNameStrID) : NULL;
        wchar_t label[128];
        swprintf_s(label,_countof(label),L"%s%.64s [%lu]",prefix,text ? text->c_str() : L"Mob",ref);
        list->AppendItem(label);
    }
}

bool CNIFMacroWnd::CreateRules(int x,int y)
{
    if (!CreateLabel(this,RULE_TITLE,x,y,78,L"S\u0131n\u0131f") ||
        !CreateLabel(this,RULE_TITLE+1,x+79,y,103,L"Hedef") ||
        !CreateLabel(this,RULE_TITLE+2,x+184,y,57,L"Berserk") ||
        !CreateLabel(this,RULE_TITLE+3,x+243,y,78,L"Beceri")) return false;
    for (int i=0;i<HuntRules::CLASSES;++i)
    {
        const int top=y+25+30*i;
        RECT rect={x+79,top,103,22},check={x+204,top+3,16,16};
        CNIFComboBox* combo=CreateHuntCombo(this,RULE_MODE+i,rect);
        if (!combo || !CreateLabel(this,RULE_CLASS+i,x,top+2,78,huntClassNames[i]) ||
            !CGWnd::CreateWnd(this,&g_CNIFCheckBoxRuntimeClass,&check,RULE_BERSERK+i,0) ||
            !CreateButton(this,RULE_SKILL+i,x+243,top,78,L"Genel")) return false;
        combo->AppendItem(L"Normal");
        combo->AppendItem(L"\u00d6ncelikli");
        combo->AppendItem(L"Hari\u00e7");
        combo->SetSelection(0);
    }
    const int right=x+334;
    RECT nearBox={right,y,201,22},listBox={right,y+60,201,22};
    CNIFComboBox* nearby=CreateHuntCombo(this,RULE_NEAR,nearBox);
    CNIFComboBox* list=CreateHuntCombo(this,RULE_LIST,listBox);
    if (!nearby || !list ||
        !CreateButton(this,RULE_REFRESH,right+205,y,69,L"Tara") ||
        !CreateButton(this,RULE_ALLOW,right,y+29,135,L"\u00d6ncelikli ekle") ||
        !CreateButton(this,RULE_DENY,right+139,y+29,135,L"Hari\u00e7 tut") ||
        !CreateButton(this,RULE_REMOVE,right+205,y+60,69,L"Kald\u0131r")) return false;
    nearby->SetMaxVisibleItems(5);
    list->SetMaxVisibleItems(5);
    const wchar_t* labels[]={L"Bana sald\u0131ran\u0131 \u00f6ncele",L"Sald\u0131r\u0131 alt\u0131nda toplamay\u0131 ertele",
                              L"Yaln\u0131z listedeki \u00f6ncelikli t\u00fcrler"};
    for (int k=0;k<3;++k)
    {
        RECT check={right,y+96+29*k,16,16};
        if (!CGWnd::CreateWnd(this,&g_CNIFCheckBoxRuntimeClass,&check,RULE_FLAG+k,0) ||
            !CreateLabel(this,RULE_HINT+k,right+20,check.top-1,254,labels[k])) return false;
    }
    return true;
}

void CNIFMacroWnd::UpdateRules(bool nearby)
{
    if (!GetChildById(RULE_LIST)) return;
    for (int i=0;i<HuntRules::CLASSES;++i)
    {
        static_cast<CNIFComboBox*>(GetChildById(RULE_MODE+i))->SetSelection(m_ruleDraft.mode[i]);
        CNIFCheckBox* box=static_cast<CNIFCheckBox*>(GetChildById(RULE_BERSERK+i));
        box->SetEnabled(true);
        box->SetChecked((m_ruleDraft.berserkMask&(1U<<i))!=0);
        box->SetEnabled(!m_huntEnabled);
        static_cast<CNIFButton*>(GetChildById(RULE_SKILL+i))->SetText(m_ruleDraft.skills[i][0] ? L"\u00d6zel" : L"Genel");
    }
    for (int k=0;k<3;++k)
    {
        CNIFCheckBox* box=static_cast<CNIFCheckBox*>(GetChildById(RULE_FLAG+k));
        box->SetEnabled(true);
        box->SetChecked((m_ruleDraft.flags&(1U<<k))!=0);
        box->SetEnabled(!m_huntEnabled);
    }
    CNIFComboBox* list=static_cast<CNIFComboBox*>(GetChildById(RULE_LIST));
    CloseComboList(list);
    list->ClearItems();
    list->SetSelection(-1);
    m_ruleCount=0;
    for (int slot=0;slot<HuntRules::LIMIT;++slot)
        if (m_ruleDraft.species[slot])
        {
            m_ruleSlots[m_ruleCount++]=slot;
            AppendMonster(list,m_ruleDraft.species[slot],m_ruleDraft.excludedMask&(1U<<slot) ? L"[-] " : L"[+] ");
        }
    if (m_ruleCount) list->SetSelection(0);
    else list->m_pLabel->SetText(L"Liste bo\u015f");
    if (!nearby) return;
    list=static_cast<CNIFComboBox*>(GetChildById(RULE_NEAR));
    CloseComboList(list);
    list->ClearItems();
    list->SetSelection(-1);
    m_nearCount=0;
    typedef CClassLink<CICharactor> Link;
    for (Link* p=Link::IterFirst();g_pLocalPlayer && p && m_nearCount<NEAR_LIMIT;p=Link::IterNext())
    {
        CICharactor* mob=CONTAINING_RECORD(p,CICharactor,m_charLink);
        if (mob->m_wRegionId!=g_pLocalPlayer->m_wRegionId || !(mob->m_wActiveStates&STATE_ALIVE) ||
            !mob->IsKindOf(&g_CICMonsterRuntimeClass) || !static_cast<CICMonster*>(mob)->IsHuntMonster() ||
            !mob->CanDisplay() || !mob->m_dwRefObjId || mob->m_dwRefObjId==DWORD(-1)) continue;
        unsigned j=0;
        while (j<m_nearCount && m_nearIds[j]!=mob->m_dwRefObjId) ++j;
        if (j==m_nearCount) m_nearIds[m_nearCount++]=mob->m_dwRefObjId;
    }
    for (unsigned n=0;n<m_nearCount;++n) AppendMonster(list,m_nearIds[n],L"");
    if (m_nearCount) list->SetSelection(0);
    else list->m_pLabel->SetText(L"Yak\u0131nda mob yok");
}

void CNIFMacroWnd::ReadRules(HuntRules& rules)
{
    rules=m_ruleDraft;
    if (!GetChildById(RULE_LIST)) return;
    rules.flags=rules.berserkMask=0;
    for (int i=0;i<HuntRules::CLASSES;++i)
    {
        const int choice=static_cast<CNIFComboBox*>(GetChildById(RULE_MODE+i))->GetSelection();
        if (choice>=0 && choice<=HuntRules::EXCLUDE) rules.mode[i]=choice;
        if (static_cast<CNIFCheckBox*>(GetChildById(RULE_BERSERK+i))->IsChecked()) rules.berserkMask|=1U<<i;
    }
    for (int k=0;k<3;++k)
        if (static_cast<CNIFCheckBox*>(GetChildById(RULE_FLAG+k))->IsChecked()) rules.flags|=1U<<k;
}

void CNIFMacroWnd::OnRuleAction()
{
    if (m_nPage!=PAGE_HUNTING || m_showMenu || !m_targetPage || m_huntEnabled ||
        !g_pLocalPlayer || m_huntOwner!=g_pLocalPlayer->m_dwGID || m_pending>=0) return;
    const int id=GetMessageSenderControlId();
    const int index=static_cast<CNIFComboBox*>(GetChildById(id==RULE_REMOVE ? RULE_LIST : RULE_NEAR))->GetSelection();
    ReadRules(m_ruleDraft);
    CloseHuntLists();
    if (id>=RULE_SKILL && id<RULE_SKILL+HuntRules::CLASSES)
    {
        if (IsRunning() || !m_gridReady)
        {
            SetMacroStatus(PAGE_HUNTING,L"S\u0131ray\u0131 d\u00fczenlemek i\u00e7in Beceri modunu durdurun.");
            return;
        }
        m_editClass=id-RULE_SKILL;
        CopyMemory(m_editOrder,m_ruleDraft.skills[m_editClass],sizeof(m_editOrder));
        m_buffCatalog=false;
        m_catalogPage=0;
        SelectPage(PAGE_SKILL);
        return;
    }
    if (id==RULE_REMOVE)
    {
        if (index<0 || unsigned(index)>=m_ruleCount) return;
        const int slot=m_ruleSlots[index];
        m_ruleDraft.species[slot]=0;
        m_ruleDraft.excludedMask&=~(1U<<slot);
    }
    else if (id==RULE_ALLOW || id==RULE_DENY)
    {
        if (index<0 || unsigned(index)>=m_nearCount) return;
        if (!m_ruleDraft.Set(m_nearIds[index],id==RULE_DENY))
        {
            SetMacroStatus(PAGE_HUNTING,L"Liste dolu. En fazla 24 t\u00fcr ekleyebilirsiniz.");
            return;
        }
    }
    UpdateRules(id==RULE_REFRESH);
    if (id!=RULE_REFRESH) SetMacroStatus(PAGE_HUNTING,L"De\u011fi\u015fikli\u011fi uygulamak i\u00e7in Kaydet'e bas\u0131n.");
}

DWORD* CNIFMacroWnd::EditOrder()
{
    return m_editClass>=0 ? m_editOrder : m_order[m_buffCatalog ? BUFF_ORDER : ATTACK_ORDER];
}

void CNIFMacroWnd::NoteHuntHit(CICharactor* caster,DWORD victim)
{
    if (!caster || !g_pLocalPlayer || victim!=g_pLocalPlayer->m_dwGID ||
        !caster->IsKindOf(&g_CICMonsterRuntimeClass) || !static_cast<CICMonster*>(caster)->IsHuntMonster()) return;
    CGWnd* wnd=g_pCGInterface ? g_pCGInterface->GetChildById(WINDOW_ID) : NULL;
    if (!wnd || !wnd->IsKindOf(&g_CNIFMacroWndRuntimeClass)) return;
    CNIFMacroWnd* bot=static_cast<CNIFMacroWnd*>(wnd);
    if (bot->m_huntEnabled && bot->m_dwOwner==victim && caster->m_wRegionId==bot->m_wHuntingRegion)
        bot->m_hits.Record(caster->m_dwGID,caster->m_dwRefObjId,GetTickCount());
}

bool CNIFMacroWnd::UnderAttack() const
{
    const DWORD now=GetTickCount();
    for (unsigned i=0;i<_countof(m_hits.hits);++i)
    {
        const HuntHits::Hit& hit=m_hits.hits[i];
        if (!hit.gid || now-hit.at>=5000) continue;
        CIGIDObject* obj=CIGIDObject::GetGidObject(hit.gid);
        if (!obj || !obj->IsKindOf(&g_CICMonsterRuntimeClass) || obj->m_dwRefObjId!=hit.ref) continue;
        CICMonster* mob=static_cast<CICMonster*>(obj);
        if (mob->m_wRegionId==m_wHuntingRegion && (mob->m_wActiveStates&STATE_ALIVE) &&
            mob->IsHuntMonster() && !mob->IsInactive()) return true;
    }
    return false;
}

void CNIFMacroWnd::CloseHuntLists()
{
    CloseComboList(m_pRange);
    CloseComboList(m_filter);
    CloseComboList(m_search);
    CloseComboList(m_chase);
    CloseComboList(static_cast<CNIFComboBox*>(GetChildById(PICK_RADIUS)));
    CloseComboList(m_areaList);
    for (int row=0;row<HuntRules::CLASSES;++row)
        CloseComboList(static_cast<CNIFComboBox*>(GetChildById(RULE_MODE+row)));
    CloseComboList(static_cast<CNIFComboBox*>(GetChildById(RULE_NEAR)));
    CloseComboList(static_cast<CNIFComboBox*>(GetChildById(RULE_LIST)));
    ReleaseAreaFocus();
    m_areaConfirm=0;
    for (int i=0;i<MODE_COUNT;++i)
        CloseComboList(m_huntModes[i]);
}

CNIFMacroWnd::SHuntSettings CNIFMacroWnd::ReadHuntControls() const
{
    SHuntSettings settings=m_savedHunt;
    const int selection=m_pRange->GetSelection();
    if (selection>=0 && selection<MAX_RANGE_TENS)
        settings.range=selection+1;
    for (int i=0;i<MODE_COUNT;++i)
        if (m_huntModes[i] && m_huntModes[i]->GetSelection()>=0)
            settings.option[i]=m_huntModes[i]->GetSelection();
    for (int i=MODE_COUNT;i<OPTION_COUNT;++i)
        if (m_huntOptions[i])
            settings.option[i]=m_huntOptions[i]->IsChecked() ? 1 : 0;
    return settings;
}

void CNIFMacroWnd::ApplyHuntSettings()
{
    m_pRange->SetSelection(m_savedHunt.range-1);
    if (m_filter) m_filter->SetSelection(m_preferences.filter);
    if (m_search) m_search->SetSelection(m_preferences.search);
    if (m_chase)
    {
        m_chase->SetSelection(m_preferences.chase);
        static_cast<CNIFComboBox*>(GetChildById(PICK_RADIUS))->SetSelection(m_preferences.pickup-1);
    }
    m_ruleDraft=m_preferences.rules;
    UpdateRules(false);
    m_draftPoint=m_preferences.point;
    m_draftPolygon=m_preferences.polygon;
    m_usePolygon=m_preferences.usePolygon;
    RefreshMapMode();
    for (int i=0;i<MODE_COUNT;++i)
        if (m_huntModes[i])
            m_huntModes[i]->SetSelection(m_savedHunt.option[i]);
    for (int i=MODE_COUNT;i<OPTION_COUNT;++i)
        if (m_huntOptions[i])
            m_huntOptions[i]->SetChecked(m_savedHunt.option[i]!=0);
}

void CNIFMacroWnd::LoadHuntSettings()
{
    const DWORD owner=g_pLocalPlayer ? g_pLocalPlayer->m_dwGID : 0;
    const LWString name=g_pLocalPlayer ? g_pLocalPlayer->GetCharName() : LWString();
    if (owner==m_huntOwner && name==m_huntOwnerName)
        return;
    m_editClass=-1;
    EndTrip(L"");
    m_targetPage=m_sessionPage=false;
    ZeroMemory(m_huntHistory,sizeof(m_huntHistory));
    ZeroMemory(&m_session,sizeof(m_session));
    m_hits.Reset();
    m_nearCount=0;
    m_huntOwner=owner;
    m_huntOwnerName=name;
    if (m_areaName) m_areaName->SetText(L"");
    RefreshAreaList(-1);
    m_energyAttempted=false;
    ZeroMemory(&m_savedHunt,sizeof(m_savedHunt));
    m_savedHunt.range=DEFAULT_RANGE_TENS;
    wchar_t path[MAX_PATH], value[(OPTION_COUNT+1)*9+1];
    ZeroMemory(&m_preferences,sizeof(m_preferences));
    m_preferences.pickup=5;
    m_preferences.rules.Clear();
    // Local movement preferences are separate from the fixed v1 server profile.
    m_preferences.filter=CICMonster::ALL_MOBS;
    m_preferences.search=SWEEP;
    if (!name.empty() && MacroProfilePath(path,_countof(path),false,L"MacroHunt.ini"))
    {
        const UINT filter=GetPrivateProfileIntW(L"Target v1",name.c_str(),0,path);
        const UINT search=GetPrivateProfileIntW(L"Search v1",name.c_str(),0,path);
        if (filter<CICMonster::FILTER_COUNT) m_preferences.filter=filter;
        if (search<SEARCH_COUNT) m_preferences.search=search;
        HuntProfileV5 profile={0};
        HuntMapRecord& saved=profile.map;
        DWORD* data=saved.options;
        HuntPolygon shape={0};
        const bool latest=GetPrivateProfileStructW(L"Hunt map v5",name.c_str(),&profile,sizeof(profile),path)
                          && profile.pickup>=1 && profile.pickup<=5 && profile.rules.Valid() && saved.ReadArea(shape);
        const bool current=latest || (GetPrivateProfileStructW(L"Hunt map v4",name.c_str(),&profile,sizeof(HuntProfileV4),path)
                          && profile.rules.Valid() && saved.ReadArea(shape));
        const bool modern=current || (GetPrivateProfileStructW(L"Hunt map v3",name.c_str(),&saved,sizeof(saved),path)
                          && saved.ReadArea(shape));
        const bool legacy=!modern && GetPrivateProfileStringW(L"Hunt map v2",name.c_str(),L"",value,_countof(value),path)
                          && DecodeSkillProfile(value,data,_countof(saved.options));
        if ((modern || legacy) && data[0]<CICMonster::FILTER_COUNT &&
            data[1]<SEARCH_COUNT && data[2]<=MAX_RANGE_TENS && data[3]<0x8000 &&
            data[4]<192000 && data[5]<192000 && (data[3] || (!data[4] && !data[5])))
        {
            if (latest) m_preferences.pickup=profile.pickup;
            if (current) m_preferences.rules=profile.rules;
            m_preferences.polygon=shape;
            m_preferences.usePolygon=modern && saved.enabled!=0;
            m_preferences.filter=data[0];
            m_preferences.search=data[1];
            m_preferences.chase=data[2];
            m_preferences.point.region=(WORD)data[3];
            m_preferences.point.x=data[4]/100.0f;
            m_preferences.point.z=data[5]/100.0f;
        }
    }
    DWORD fields[OPTION_COUNT+1];
    if (!name.empty() && MacroProfilePath(path,_countof(path),false,L"MacroHunt.ini") &&
        GetPrivateProfileStringW(L"Auto Hunt v1",name.c_str(),L"",value,_countof(value),path) &&
        DecodeSkillProfile(value,fields,_countof(fields)))
    {
        if (fields[0]>=1 && fields[0]<=MAX_RANGE_TENS)
            m_savedHunt.range=fields[0];
        for (int i=0;i<MODE_COUNT;++i)
            if (m_huntModes[i] && fields[i+1]<static_cast<DWORD>(m_huntModes[i]->GetItemCount()))
                m_savedHunt.option[i]=fields[i+1];
        for (int i=MODE_COUNT;i<OPTION_COUNT;++i)
            m_savedHunt.option[i]=m_huntOptions[i] && fields[i+1]==1;
    }
    ApplyHuntSettings();
}

void CNIFMacroWnd::EncodePreferences(const HuntPreferences& m_preferences,void* buffer) const
{
    const HuntPoint& point=m_preferences.point;
    HuntProfileV5 profile={0};
    profile.pickup=m_preferences.pickup;
    profile.rules=m_preferences.rules;
    HuntMapRecord& saved=profile.map;
    saved.options[0]=m_preferences.filter;
    saved.options[1]=m_preferences.search;
    saved.options[2]=m_preferences.chase;
    saved.options[3]=point.region;
    saved.options[4]=DWORD(point.x*100);
    saved.options[5]=DWORD(point.z*100);
    const HuntPolygon& shape=m_preferences.polygon;
    saved.enabled=m_preferences.usePolygon;
    saved.region=shape.region;
    saved.count=shape.count;
    for (unsigned i=0;i<shape.count;++i)
        saved.corners[i]=MAKELONG(shape.points[i].x,shape.points[i].z);
    memcpy(buffer,&profile,sizeof(profile));
}

#include "MacroPreferences.inl"

void CNIFMacroWnd::RefreshAreaList(int selected)
{
    if (!m_areaList) return;
    CloseComboList(m_areaList);
    m_areaList->ClearItems();
    m_areaList->SetSelection(-1);
    m_areaConfirm=0;
    m_areaCount=0;
    int index=-1;
    if (!m_huntOwnerName.empty())
    {
        for (int i=0;i<HUNT_AREA_LIMIT;++i)
        {
            NamedHuntArea area;
            if (ReadDbArea(i,area)!=HuntAreaLibrary::VALID) continue;
            if (i==selected) index=m_areaCount;
            m_areaSlots[m_areaCount++]=i;
            wchar_t label[64];
            swprintf_s(label,_countof(label),L"%s  [%u]",area.name,unsigned(area.region));
            m_areaList->AppendItem(label);
        }
    }
    if (m_areaCount)
        m_areaList->SetSelection(index>=0 ? index : 0);
    else
        m_areaList->m_pLabel->SetText(L"Kay\u0131tl\u0131 alan yok");
}

void CNIFMacroWnd::ReleaseAreaFocus()
{
    if (!m_areaName) return;
    if (m_areaName->m_hEdit && ::GetFocus()==m_areaName->m_hEdit)
        ::SetFocus(::GetParent(m_areaName->m_hEdit));
    if (CGWnd::GetFocusWindow()==m_areaName) SetFocusWindow();
}

bool CNIFMacroWnd::ReadAreaDraft(NamedHuntArea& area)
{
    area.hasProfile=1;
    area.filter=m_filter->GetSelection();
    area.search=m_search->GetSelection();
    area.chase=m_chase->GetSelection();
    area.pickup=static_cast<CNIFComboBox*>(GetChildById(PICK_RADIUS))->GetSelection()+1;
    area.berserk=m_huntModes[BERSERK]->GetSelection();
    ReadRules(area.rules);
    return area.ValidProfile();
}

void CNIFMacroWnd::PreviewArea(const NamedHuntArea& area,const HuntPolygon& shape)
{
    m_usePolygon=true;
    m_draftPolygon=shape;
    m_areaName->SetText(area.name);
    if (area.hasProfile)
    {
        m_filter->SetSelection(area.filter);
        m_search->SetSelection(area.search);
        m_chase->SetSelection(area.chase);
        static_cast<CNIFComboBox*>(GetChildById(PICK_RADIUS))->SetSelection(area.pickup-1);
        m_huntModes[BERSERK]->SetSelection(area.berserk);
        m_ruleDraft=area.rules;
        UpdateRules(false);
    }
    RefreshMapMode();
}

void CNIFMacroWnd::OnTrip()
{
    if (m_travel)
    {
        EndTrip(L"Y\u00fcr\u00fcy\u00fc\u015f iptal edildi.");
        return;
    }
    if (!m_mapPage || m_nPage!=PAGE_HUNTING || m_showMenu || m_huntEnabled || !m_areaList ||
        !g_pLocalPlayer || m_huntOwner!=g_pLocalPlayer->m_dwGID || m_huntOwnerName!=g_pLocalPlayer->GetCharName() ||
        m_pending>=0 || !m_synced) return;
    const int index=m_areaList->GetSelection();
    CloseHuntLists();
    NamedHuntArea entry;
    if (index<0 || index>=m_areaCount ||
        ReadDbArea(m_areaSlots[index],entry)!=HuntAreaLibrary::VALID ||
        !entry.Decode(m_tripArea) || m_tripArea.region!=g_pLocalPlayer->m_wRegionId)
    {
        SetMacroStatus(PAGE_HUNTING,L"Listeden bu b\u00f6lgede kay\u0131tl\u0131 bir alan se\u00e7in.");
        return;
    }
    const NavPlace player=g_pLocalPlayer->GetCurrentPlace();
    if (m_tripArea.Contains(player.x,player.z))
    {
        SetMacroStatus(PAGE_HUNTING,L"Se\u00e7ilen alan\u0131n i\u00e7indesiniz.");
        return;
    }
    // Sample horizontal chords. Midpoints stay inside concave polygons too.
    float best=-1;
    for (unsigned i=0;i<m_tripArea.count;++i)
    {
        const HuntPolygon::Point& a=m_tripArea.points[i];
        const HuntPolygon::Point& b=m_tripArea.points[(i+1)%m_tripArea.count];
        if (a.z==b.z) continue;
        const int z=(a.z+b.z)/2;
        float cross[HuntPolygon::MAX_CORNERS];
        unsigned count=0;
        for (unsigned j=0;j<m_tripArea.count;++j)
        {
            const HuntPolygon::Point& p=m_tripArea.points[j];
            const HuntPolygon::Point& q=m_tripArea.points[(j+1)%m_tripArea.count];
            if ((p.z>z)==(q.z>z)) continue;
            const float x=p.x+float(z-p.z)*(q.x-p.x)/(q.z-p.z);
            unsigned k=count++;
            while (k && cross[k-1]>x) { cross[k]=cross[k-1]; --k; }
            cross[k]=x;
        }
        for (unsigned j=1;j<count;j+=2)
        {
            const float width=cross[j]-cross[j-1];
            if (width<=best) continue;
            for (int n=0;n<3;++n)
            {
                const int x=int(cross[j-1]+width*(n==0 ? 0.5f : n==1 ? 0.25f : 0.75f));
                NavPlace point;
                if (m_tripArea.Contains(x,z) && ResolvePoint((WORD)m_tripArea.region,float(x),float(z),point))
                {
                    m_tripGoal=point;
                    best=width;
                    break;
                }
            }
        }
    }
    if (best<0 || !AddTimer(TIMER_TRIP,500))
    {
        SetMacroStatus(PAGE_HUNTING,L"Y\u00fcr\u00fcnebilir alan noktas\u0131 bulunamad\u0131 veya zamanlay\u0131c\u0131 ba\u015flat\u0131lamad\u0131.");
        return;
    }
    m_tripNavigation.Reset();
    m_tripOwner=m_huntOwner;
    m_tripAt=GetTickCount();
    m_travel=true;
    RefreshActionControls();
    TickTrip();
}

void CNIFMacroWnd::EndTrip(const wchar_t* reason)
{
    if (!m_travel) return;
    m_travel=false;
    KillTimer(TIMER_TRIP);
    m_tripNavigation.Reset();
    if (m_bReady && *reason)
    {
        RefreshActionControls();
        SetMacroStatus(PAGE_HUNTING,reason);
    }
}

void CNIFMacroWnd::TickTrip()
{
    if (!m_travel) return;
    if (!g_pCGInterface || !g_pLocalPlayer || m_tripOwner!=g_pLocalPlayer->m_dwGID ||
        m_tripArea.region!=g_pLocalPlayer->m_wRegionId || m_huntEnabled ||
        !(g_pLocalPlayer->m_wActiveStates&STATE_ALIVE) || g_pLocalPlayer->m_bMovementFrozen ||
        g_pCGInterface->m_bInputLock || g_pCGInterface->IsTargetingModeActive() ||
        GetTickCount()-m_tripAt>=120000)
    {
        EndTrip(L"Konum, karakter durumu veya s\u00fcre nedeniyle y\u00fcr\u00fcy\u00fc\u015f durdu.");
        return;
    }
    const D3DXVECTOR3 p=g_pLocalPlayer->m_vLocalPos;
    if (m_tripArea.Contains(p.x,p.z))
    {
        EndTrip(L"Alana var\u0131ld\u0131. Av i\u00e7in profili y\u00fckleyip kaydedin.");
        return;
    }
    if (g_pCGInterface->IsActionLocked() || CGWnd::s_pDragWindow)
    {
        m_tripNavigation.Pause();
        return;
    }
    const CHuntNavigation::Result result=m_tripNavigation.WalkTo(m_tripGoal);
    if (result==CHuntNavigation::WALKING)
        SetMacroStatus(PAGE_HUNTING,L"Se\u00e7ilen alana gidiliyor. Durdur ile iptal edebilirsiniz.");
    else
        EndTrip(result==CHuntNavigation::INTERRUPTED ? L"Hareket de\u011fi\u015fti. Y\u00fcr\u00fcy\u00fc\u015f iptal edildi." :
                result==CHuntNavigation::NO_MESH ? L"Yol verisi eksik." : L"Alana g\u00fcvenli rota bulunamad\u0131.");
}

void CNIFMacroWnd::OnSession()
{
    if (m_showMenu || m_nPage!=PAGE_HUNTING) return;
    CloseHuntLists();
    EndTrip(L"");
    m_sessionPage=true;
    m_targetPage=m_mapPage=false;
    RefreshActionControls();
}

void CNIFMacroWnd::AccountTime(int state)
{
    if (!m_huntEnabled) return;
    const DWORD now=GetTickCount();
    const DWORD elapsed=now-m_session.stamp;
    if (m_session.state==1) m_session.searchMs+=elapsed;
    if (m_session.state==2) m_session.walkMs+=elapsed;
    m_session.duration=now-m_huntStartTime;
    m_session.stamp=now;
    m_session.state=state;
}

void CNIFMacroWnd::RefreshSession()
{
    if (!m_sessionPage || m_nPage!=PAGE_HUNTING || m_showMenu || !GetChildById(STATS)) return;
    wchar_t lines[7][160]={0};
    const DWORD seconds=m_session.duration/1000;
    swprintf_s(lines[0],160,L"%s     |     %02lu:%02lu:%02lu",m_huntEnabled ? L"Av etkin" : L"Av kapal\u0131",
               seconds/3600,(seconds/60)%60,seconds%60);
    swprintf_s(lines[1],160,L"Hedef se\u00e7imi: %lu     |     Sald\u0131r\u0131 iste\u011fi: %lu     |     Toplama iste\u011fi: %lu",
               m_session.selections,m_session.attacks,m_session.pickups);
    swprintf_s(lines[2],160,L"Yan\u0131ts\u0131z se\u00e7im: %lu     |     Ba\u015far\u0131s\u0131z yakla\u015f\u0131m: %lu",m_session.misses,m_session.routes);
    swprintf_s(lines[3],160,L"Arama ve devriye: %lu sn     |     Hedefe y\u00fcr\u00fcy\u00fc\u015f: %lu sn",
               m_session.searchMs/1000,m_session.walkMs/1000);
    for (int j=0;j<3;++j)
        if (m_huntHistory[j][0])
            swprintf_s(lines[j+4],160,L"%lu sn   %s",
                ((j ? m_historyAt[j-1] : m_huntStartTime+m_session.duration)-m_historyAt[j])/1000,m_huntHistory[j]);
    for (int i=0;i<7;++i)
        static_cast<CNIFStatic*>(GetChildById(STATS+i))->SetText(lines[i]);
}

void CNIFMacroWnd::OnAreaAction()
{
    const int id=GetMessageSenderControlId();
    if (m_travel || !m_areaList || !m_areaName || !m_mapPage || m_showMenu || m_nPage!=PAGE_HUNTING ||
        m_huntEnabled || !g_pLocalPlayer || !m_huntOwner || m_huntOwner!=g_pLocalPlayer->m_dwGID ||
        m_huntOwnerName.empty() || m_huntOwnerName!=g_pLocalPlayer->GetCharName()) return;
    ReleaseAreaFocus();
    CloseComboList(m_areaList);
    if (m_pending>=0 || !m_synced)
    {
        SetMacroStatus(PAGE_HUNTING,L"Sunucu yan\u0131t\u0131n\u0131 bekleyin.");
        return;
    }
    if(!m_synced) return;
    const int previous=m_areaConfirm;
    m_areaConfirm=0;
    const int index=m_areaList->GetSelection();
    int slot=index>=0 && index<m_areaCount ? m_areaSlots[index] : -1;
    NamedHuntArea entry;
    ZeroMemory(&entry,sizeof(entry));
    int confirm=0;
    if (id==MAP_STORE)
    {
        if (!m_usePolygon || !m_draftPolygon.Valid())
        {
            SetMacroStatus(PAGE_HUNTING,L"\u00d6nce 3-32 k\u00f6\u015feli ge\u00e7erli bir \u00e7okgen \u00e7izin.");
            return;
        }
        if (!entry.Encode(m_areaName->GetText(),m_draftPolygon))
        {
            SetMacroStatus(PAGE_HUNTING,L"1-24 karakterlik bir alan ad\u0131 girin.");
            return;
        }
        if (!ReadAreaDraft(entry))
        {
            SetMacroStatus(PAGE_HUNTING,L"Alan profili ge\u00e7ersiz. Hedef listesini kontrol edin.");
            return;
        }
        slot=-1;
        for (int i=0;i<HUNT_AREA_LIMIT;++i)
        {
            NamedHuntArea other;
            const int state=ReadDbArea(i,other);
            if (state==HuntAreaLibrary::EMPTY && slot<0) slot=i;
            if (state==HuntAreaLibrary::VALID && CompareStringW(LOCALE_USER_DEFAULT,NORM_IGNORECASE,
                entry.name,-1,other.name,-1)==CSTR_EQUAL)
            {
                slot=i;
                if (memcmp(&entry,&other,sizeof(entry))) confirm=i+1;
                break;
            }
        }
        if (slot<0)
        {
            SetMacroStatus(PAGE_HUNTING,L"32 alan dolu. Yeni kay\u0131t i\u00e7in bir alan silin.");
            return;
        }
    }
    else
    {
        HuntPolygon shape;
        if (slot<0 || ReadDbArea(slot,entry)!=HuntAreaLibrary::VALID || !entry.Decode(shape))
        {
            RefreshAreaList(-1);
            SetMacroStatus(PAGE_HUNTING,L"Listeden ge\u00e7erli bir alan se\u00e7in.");
            return;
        }
        if (id==MAP_LOAD)
        {
            if (shape.region!=g_pLocalPlayer->m_wRegionId)
            {
                SetMacroStatus(PAGE_HUNTING,L"Alan ba\u015fka b\u00f6lgede. Listede g\u00f6sterilen b\u00f6lgeye gidin.");
                return;
            }
            PreviewArea(entry,shape);
            if (entry.hasProfile)
            {
                wchar_t status[128];
                swprintf_s(status,128,L"Profil: %s | Takip: %s | Toplama: %lu m | Uygulamak i\u00e7in Kaydet",
                    entry.search==WAIT_HERE ? L"Bekle" : entry.search==COMPACT ? L"Dar devriye" : L"Devriye",
                    entry.chase ? L"S\u0131n\u0131rl\u0131" : L"S\u0131n\u0131rs\u0131z",entry.pickup);
                SetMacroStatus(PAGE_HUNTING,status);
                return;
            }
            SetMacroStatus(PAGE_HUNTING,L"Alan y\u00fcklendi. Ava uygulamak i\u00e7in alttaki Kaydet'e bas\u0131n.");
            return;
        }
        confirm=-(slot+1);
    }
    const DWORD now=GetTickCount();
    if (confirm && (previous!=confirm || now-m_areaConfirmAt>5000 ||
        memcmp(&m_areaConfirmData,&entry,sizeof(entry))))
    {
        m_areaConfirm=confirm;
        m_areaConfirmAt=now;
        m_areaConfirmData=entry;
        wchar_t prompt[128];
        swprintf_s(prompt,_countof(prompt),confirm>0 ?
            L"[%s] \u00fczerine yazmak i\u00e7in 5 saniye i\u00e7inde tekrar Listeye kaydet'e bas\u0131n." :
            L"[%s] kayd\u0131n\u0131 silmek i\u00e7in 5 saniye i\u00e7inde tekrar Sil'e bas\u0131n.",entry.name);
        SetMacroStatus(PAGE_HUNTING,prompt);
        return;
    }
    if(slot<0 || slot>=HUNT_AREA_LIMIT ||
       !SubmitSetting(BYTE(SroMacro::FirstArea+slot),&entry,id==MAP_STORE?sizeof(entry):0,false))
        SetMacroStatus(PAGE_HUNTING,L"Alan kaydi bekliyor.");
    else SetMacroStatus(PAGE_HUNTING,L"Sunucu onayi bekleniyor.");
}

void CNIFMacroWnd::RefreshMapMode()
{
    if (!m_chase) return;
    const bool polygon=m_huntEnabled ? m_activePreferences.usePolygon : m_usePolygon;
    if (m_mapPage && !m_showMenu && m_nPage==PAGE_HUNTING)
        static_cast<CNIFStatic*>(GetChildById(GUIDE_TEXT))->SetText(m_huntEnabled ?
            L"Alan listesini kullanmak veya haritay\u0131 d\u00fczenlemek i\u00e7in av\u0131 durdurun." :
            polygon ? L"K\u00f6\u015felere s\u0131rayla t\u0131klay\u0131n. Sar\u0131 alan ge\u00e7erli, k\u0131rm\u0131z\u0131 alan ge\u00e7ersizdir." :
            L"Merkez se\u00e7in veya listeden bir \u00e7okgen y\u00fckleyin. Kaydet ile ava uygulay\u0131n.");
    static_cast<CNIFButton*>(GetChildById(MAP_SHAPE))->SetText(polygon ? L"Daireye d\u00f6n" : L"\u00c7okgen \u00e7iz");
    static_cast<CNIFButton*>(GetChildById(MAP_HERE))->SetText(polygon ? L"Buraya k\u00f6\u015fe ekle" : L"Konumumu se\u00e7");
    static_cast<CNIFButton*>(GetChildById(MAP_CLEAR))->SetText(polygon ? L"K\u00f6\u015feleri sil" : L"Merkezi sil");
    GetChildById(MAP_SHAPE)->SetEnabled(!m_huntEnabled);
    GetChildById(MAP_UNDO)->SetEnabled(!m_huntEnabled && polygon && m_draftPolygon.count);
    m_pRange->m_pArrowButton->SetEnabled(!m_huntEnabled && !polygon);
    static_cast<CNIFHuntMap*>(GetChildById(MAP_VIEW))->updated=0;
}

void CNIFMacroWnd::OnHuntMapAction()
{
    const int id=GetMessageSenderControlId();
    if (m_travel && id>=MAP_HERE && id!=MAP_PLUS && id!=MAP_MINUS && id!=HUNT_TARGET) return;
    m_areaConfirm=0;
    ReleaseAreaFocus();
    CNIFHuntMap* map=static_cast<CNIFHuntMap*>(GetChildById(MAP_VIEW));
    if (!map || m_showMenu || m_nPage!=PAGE_HUNTING)
        return;
    map->updated=0;
    if (id==HUNT_GENERAL || id==HUNT_MAP || id==HUNT_TARGET)
    {
        CloseHuntLists();
        if (id!=HUNT_MAP) EndTrip(L"");
        m_sessionPage=false;
        m_mapPage=id==HUNT_MAP;
        m_targetPage=id==HUNT_TARGET;
        if (m_targetPage)
        {
            ReadRules(m_ruleDraft);
            UpdateRules(true);
        }
        RefreshActionControls();
    }
    else if (id==MAP_PLUS && map->zoom<4) map->zoom*=2;
    else if (id==MAP_MINUS && map->zoom>1) map->zoom/=2;
    else if (id==MAP_SHAPE && !m_huntEnabled)
    {
        CloseHuntLists();
        m_usePolygon=!m_usePolygon;
        RefreshMapMode();
        SetMacroStatus(PAGE_HUNTING,m_usePolygon ? L"Haritaya t\u0131klayarak 3-32 k\u00f6\u015fe ekleyin." :
            L"Dairesel alan se\u00e7ildi. Uygulamak i\u00e7in kaydedin.");
    }
    else if ((id==MAP_UNDO || id==MAP_CLEAR) && !m_huntEnabled && m_usePolygon)
    {
        if (id==MAP_CLEAR || m_draftPolygon.count<=1) m_draftPolygon.Clear();
        else --m_draftPolygon.count;
        RefreshMapMode();
        SetMacroStatus(PAGE_HUNTING,L"Alan g\u00fcncellendi. Kaydet ile uygulay\u0131n.");
    }
    else if (id==MAP_HERE && g_pLocalPlayer)
        MarkHuntPoint(g_pLocalPlayer->m_wRegionId,g_pLocalPlayer->m_vLocalPos.x,g_pLocalPlayer->m_vLocalPos.z);
    else if (id==MAP_CLEAR && !m_huntEnabled)
    {
        m_draftPoint.region=0;
        m_draftPoint.x=m_draftPoint.z=0;
        SetMacroStatus(PAGE_HUNTING,L"Kaydet ile sabit merkezi kald\u0131r. Av ba\u015flad\u0131\u011f\u0131 konumu kullan\u0131r.");
    }
}

void CNIFMacroWnd::MarkHuntPoint(WORD region,float x,float z)
{
    if (!m_mapPage || m_travel || m_huntEnabled || !g_pLocalPlayer || m_huntOwner!=g_pLocalPlayer->m_dwGID)
        return;
    m_areaConfirm=0;
    ReleaseAreaFocus();
    if (region!=g_pLocalPlayer->m_wRegionId || (!m_usePolygon && !(region&0x8000) && !FieldPoint(region,x,z)) ||
        (m_usePolygon && !FieldPoint(region,x,z)))
    {
        SetMacroStatus(PAGE_HUNTING,m_usePolygon && (region&0x8000) ?
            L"\u00c7okgen \u00e7izimi yaln\u0131zca a\u00e7\u0131k alanda kullan\u0131labilir." :
            L"Kom\u015fu b\u00f6lgeye nokta eklenemez. Bulundu\u011funuz b\u00f6lgeyi se\u00e7in.");
        return;
    }
    if (m_usePolygon)
    {
        // Corners describe a boundary and need not be walkable. Movement still checks NavMesh.
        if (!m_draftPolygon.Add(region,x,z))
        {
            SetMacroStatus(PAGE_HUNTING,L"Ayn\u0131 b\u00f6lgede en fazla 32 farkl\u0131 k\u00f6\u015fe se\u00e7in.");
            return;
        }
        RefreshMapMode();
        SetMacroStatus(PAGE_HUNTING,m_draftPolygon.Valid() ? L"Alan ge\u00e7erli. Kaydet ile uygulay\u0131n." :
            L"En az 3 k\u00f6\u015fe gerekli. Kenarlar kesi\u015fmemeli.");
        return;
    }
    NavPlace point;
    if (!ResolvePoint(region,x,z,point))
    {
        SetMacroStatus(PAGE_HUNTING,L"Bu konumda y\u00fcr\u00fcnebilir bir a\u00e7\u0131k alan se\u00e7in.");
        return;
    }
    m_draftPoint.region=region;
    m_draftPoint.x=point.x;
    m_draftPoint.z=point.z;
    SetMacroStatus(PAGE_HUNTING,L"Merkez se\u00e7ildi. Uygulamak i\u00e7in Kaydet'e bas\u0131n.");
}

void CNIFMacroWnd::UpdateHuntMap()
{
    CNIFHuntMap* map=static_cast<CNIFHuntMap*>(GetChildById(MAP_VIEW));
    if (!map || !g_pLocalPlayer || !m_chase)
        return;
    const WORD region=g_pLocalPlayer->m_wRegionId;
    const D3DXVECTOR3 p=g_pLocalPlayer->m_vLocalPos;
    const bool field=FieldPoint(region,p.x,p.z);
    const bool inDungeon=(region&0x8000)!=0;
    const bool mapAvailable=field || inDungeon;
    const HuntPoint& spot=m_draftPoint;
    const WORD target=m_huntEnabled ? m_wHuntingRegion : spot.region;
    const bool polygon=m_huntEnabled ? m_activePreferences.usePolygon : m_usePolygon;
    const HuntPolygon& shape=m_huntEnabled ? m_activePreferences.polygon : m_draftPolygon;
    map->polygon.Clear();
    if (polygon && shape.region==region) map->polygon=shape;
    map->validArea=map->polygon.Valid();
    map->hasCenter=!polygon && mapAvailable && (!target || target==region);
    map->centerX=m_huntEnabled ? m_huntCenterPlace.x : (target ? spot.x : p.x);
    map->centerZ=m_huntEnabled ? m_huntCenterPlace.z : (target ? spot.z : p.z);
    map->radius=m_huntEnabled ? m_fHuntingRange : (m_pRange->GetSelection()+1)*kHuntRangeUnitsPerStep;
    map->chase=(m_huntEnabled ? m_activePreferences.chase : m_chase->GetSelection())*kHuntRangeUnitsPerStep;
    map->count=0;
    typedef CClassLink<CICharactor> Link;
    for (Link* link=Link::IterFirst(); mapAvailable && link && map->count<_countof(map->mobs); link=Link::IterNext())
    {
        CICharactor* mob=CONTAINING_RECORD(link,CICharactor,m_charLink);
        if (mob->m_wRegionId!=region || !(mob->m_wActiveStates&STATE_ALIVE) ||
            !mob->IsKindOf(&g_CICMonsterRuntimeClass) || !static_cast<CICMonster*>(mob)->IsHuntMonster() ||
            !mob->CanDisplay())
            continue;
        map->mobs[map->count].x=mob->m_vLocalPos.x;
        map->mobs[map->count++].z=mob->m_vLocalPos.z;
    }
    wchar_t lines[4][128]={0};
    if (field)
        swprintf_s(lines[0],128,L"Konum     X %d    Y %d     |     B\u00f6lge %u",MapX(region,p.x),MapY(region,p.z),unsigned(region));
    else if (inDungeon)
        swprintf_s(lines[0],128,L"Zindan    X %d    Z %d     |     B\u00f6lge %u",int(p.x/10),int(p.z/10),unsigned(region));
    else
        wcscpy_s(lines[0],128,L"Harita ve merkez se\u00e7imi a\u00e7\u0131k alanda kullan\u0131labilir.");
    if (field && target)
        swprintf_s(lines[1],128,L"Merkez    X %d    Y %d     |     B\u00f6lge %u",MapX(target,map->centerX),MapY(target,map->centerZ),unsigned(target));
    else if (inDungeon && target)
        swprintf_s(lines[1],128,L"Merkez    X %d    Z %d     |     B\u00f6lge %u",int(map->centerX/10),int(map->centerZ/10),unsigned(target));
    else
        wcscpy_s(lines[1],128,L"Merkez    Av\u0131n ba\u015flad\u0131\u011f\u0131 konum");
    const float dx=p.x-map->centerX,dz=p.z-map->centerZ;
    const float distance=(float)sqrt(dx*dx+dz*dz);
    if (map->hasCenter)
        swprintf_s(lines[2],128,L"Mesafe    %.1f m     |     %s",distance/10,
            distance<=map->radius ? L"Av alan\u0131 i\u00e7inde" : L"Av alan\u0131 d\u0131\u015f\u0131nda");
    else if (mapAvailable)
        wcscpy_s(lines[2],128,L"Merkez ba\u015fka b\u00f6lgede. Yeni bir nokta se\u00e7in.");
    swprintf_s(lines[3],128,L"%dx    |    %u canavar    |    %s",map->zoom,map->count,
        map->tiles[4] ? L"K\u0131rm\u0131z\u0131: canavar" : L"Harita dokusu yok");
    if (polygon)
    {
        swprintf_s(lines[1],128,L"\u00c7okgen    %u / 32 k\u00f6\u015fe     |     %s",shape.count,
            map->validArea ? L"Ge\u00e7erli" : L"Ge\u00e7ersiz");
        wcscpy_s(lines[2],128,shape.count && shape.region!=region ? L"\u00c7okgen ba\u015fka b\u00f6lgede." :
            !map->validArea ? L"En az 3 k\u00f6\u015fe ekleyin. Kenarlar kesi\u015fmemeli." :
            shape.Contains(p.x,p.z) ? L"Av alan\u0131 i\u00e7indesiniz." : L"Av alan\u0131 d\u0131\u015f\u0131ndas\u0131n\u0131z.");
    }
    if (m_huntEnabled)
    {
        const DWORD now=GetTickCount();
        for (unsigned row=0;row<3;++row)
        {
            wchar_t line[152]={0};
            if (m_huntHistory[row][0])
            {
                const DWORD seconds=(row ? m_historyAt[row-1]-m_historyAt[row] : now-m_historyAt[0])/1000;
                swprintf_s(line,_countof(line),L"%lu sn  |  %s",seconds,m_huntHistory[row]);
            }
            static_cast<CNIFStatic*>(GetChildById(MAP_HISTORY+row))->SetText(line);
        }
    }
    for (int i=0;i<4;++i)
        static_cast<CNIFStatic*>(GetChildById(MAP_INFO+i))->SetText(lines[i]);
}

void CNIFMacroWnd::OnSavePage()
{
    if (m_editClass>=0 && m_nPage==PAGE_SKILL)
    {
        if (!g_pLocalPlayer || g_pLocalPlayer->m_dwGID!=m_huntOwner ||
            g_pLocalPlayer->GetCharName()!=m_huntOwnerName || IsRunning()) return;
        CopyMemory(m_ruleDraft.skills[m_editClass],m_editOrder,sizeof(m_editOrder));
        m_editClass=-1;
        UpdateRules(false);
        SelectPage(PAGE_HUNTING);
        SetMacroStatus(PAGE_HUNTING,L"S\u0131ra tasla\u011fa eklendi. Hedefleri kaydetmek i\u00e7in Kaydet'e bas\u0131n.");
        return;
    }
    if (m_nPage==PAGE_POTION)
    {
        OnApply();
        RefreshMenuIcons();
        RefreshPotionIcons();
        return;
    }
    if (m_nPage==PAGE_SKILL && m_gridReady)
        SendMacro(SroMacro::Save,SroMacro::Skill,m_order,sizeof(m_order));
    if (m_nPage==PAGE_HUNTING)
    {
        if (!g_pLocalPlayer || g_pLocalPlayer->m_dwGID!=m_huntOwner || m_huntOwnerName!=g_pLocalPlayer->GetCharName())
            return;
        SHuntSettings draft=ReadHuntControls();
        HuntPreferences pending=m_preferences;
        ReadRules(pending.rules);
        if ((pending.rules.flags&HuntRules::ONLY_LIST) && !pending.rules.HasAllowed())
        {
            SetMacroStatus(PAGE_HUNTING,L"Yaln\u0131z liste i\u00e7in en az bir \u00f6ncelikli t\u00fcr ekleyin.");
            return;
        }
        if (m_chase) pending.pickup=static_cast<CNIFComboBox*>(GetChildById(PICK_RADIUS))->GetSelection()+1;
        pending.point=m_draftPoint;
        pending.usePolygon=m_usePolygon;
        pending.polygon=m_draftPolygon;
        if (!pending.polygon.Valid())
        {
            if (pending.usePolygon)
            {
                SetMacroStatus(PAGE_HUNTING,L"Kaydedilmedi. 3-32 k\u00f6\u015feli bir alan \u00e7izin veya daireye d\u00f6n\u00fcn.",true);
                return;
            }
            pending.polygon.Clear();
        }
        if (m_chase && m_chase->GetSelection()>=0) pending.chase=m_chase->GetSelection();
        if (m_filter && m_filter->GetSelection()>=0) pending.filter=m_filter->GetSelection();
        if (m_search && m_search->GetSelection()>=0) pending.search=m_search->GetSelection();
        if(m_pending<0) m_pendingPreferences=pending;
        SendMacro(SroMacro::Save,SroMacro::Hunt,&draft,sizeof(draft));
    }
}

void CNIFMacroWnd::OnCancelPage()
{
    if (m_editClass>=0 && GetMessageSenderControlId()==CANCEL_PAGE)
    {
        m_editClass=-1;
        SelectPage(PAGE_HUNTING);
        return;
    }
    m_editClass=-1;
    CopyMemory(m_order,m_savedOrder,sizeof(m_order));
    ApplyHuntSettings();
    LoadPotionRows();
    m_vigorPage=m_petPotionPage=false;
    ShowMenu();
}

void CNIFMacroWnd::OnCloseMenu()
{
    HidePanel();
}

void CNIFMacroWnd::SelectPage(int nPage)
{
    if (nPage!=PAGE_HUNTING) EndTrip(L"");
    if (nPage!=PAGE_SKILL || m_nPage==PAGE_SKILL) m_editClass=-1;
    if (nPage==PAGE_HUNTING)
        LoadHuntSettings();
    if (m_hasLayout)
    {
        if (m_showMenu)
        {
            SetLayoutSize(m_settingsRoot);
        }
        m_showMenu=false;
        const bool docked=m_settingsRoot.right>700;
        GetChildById(SETTINGS_DRAG)->SetVisible(1);
        for (int id=MENU_POTION;id<=MENU_FILTER_OPTIONS;++id)
            if (CGWnd* child=GetChildById(id))
                child->SetVisible(docked);
        for (int id=PAGE_POTION;id<=PAGE_HUNTING;++id)
        {
            CNIFButton* tab=static_cast<CNIFButton*>(GetChildById(id));
            tab->SetVisible(1);
            Skin(tab,LString(id==nPage ? "interface\\option\\opt_long_tab_on.ddj" : "interface\\option\\opt_long_tab_off.ddj"));
        }
        for (int id=MENU_TILE;id<=HUNT_FRAME;++id)
        {
            CGWnd* surface=GetChildById(id);
            if (!surface)
                continue;
            const bool shared=id>=SETTINGS_TILE && id<=DESCRIPTION_FRAME;
            const bool potion=id==POTION_FRAME && nPage==PAGE_POTION;
            const bool skill=id>=SKILL_FRAME && id<=ORDER_FRAME && nPage==PAGE_SKILL;
            const bool hunt=id>=HUNT_TILE && nPage==PAGE_HUNTING;
            surface->SetVisible(shared || potion || skill || hunt || (id<=MENU_FRAME && docked));
        }
        for (int id=SETTINGS_OUTER;id<=GUIDE_TEXT;++id)
            GetChildById(id)->SetVisible(1);
        for (int id=POTION_TAB;id<=HUNT_CARD_TITLE+1;++id)
            if (CGWnd* item=GetChildById(id))
                item->SetVisible(nPage==(id<HUNT_HEADING ? PAGE_POTION : PAGE_HUNTING));
        m_pDescription->SetVisible(1);
        m_pStatus->SetVisible(1);
        if (nPage==PAGE_POTION)
            RefreshPotionIcons();
    }
    m_nPage=nPage;
    const BYTE bPotion = nPage == PAGE_POTION;
    if (!m_hasLayout)
        for (int i=0;i<AUTO_POTION_COUNT;++i)
            GetChildById(POTION_ICON+i)->SetVisible(bPotion);
    m_pThresholdTitle->SetVisible(bPotion && !m_hasLayout);
    m_pApply->SetVisible(bPotion && !m_hasLayout);
    for (int i = 0; i < AUTO_POTION_COUNT; ++i)
    {
        SPotionControls& row = m_aPotion[i];
        row.pName->SetVisible(bPotion);
        row.pEnabled->SetVisible(bPotion);
        if (row.pThreshold)
            row.pThreshold->SetVisible(bPotion && !m_thresholdSliders[i]);
    }
    m_pStatus->SetText(L"");
    if (bPotion)
        m_pDescription->SetText(MacroText(L"UIIT_OLDSRO_MACRO_CANTADAN_UYGUN_IKSIRI_YUVAYA_BIRAKIN", L"\u00c7antadan uygun iksiri yuvaya b\u0131rak\u0131n."));
    else if (nPage == PAGE_SKILL)
        m_pDescription->SetText(MacroText(L"UIIT_OLDSRO_MACRO_YALNIZCA_SECILI_CANAVARA_SIRADAKI_BECERIYI_KULLA", L"Yaln\u0131zca se\u00e7ili canavara s\u0131radaki beceriyi kullan."));
    else
        m_pDescription->SetText(MacroText(L"UIIT_OLDSRO_MACRO_BASLANGIC_KONUMU_CEVRESINDE_CANAVAR_SEC_VE_SALDI", L"Ba\u015flang\u0131\u00e7 konumu \u00e7evresinde canavar se\u00e7 ve sald\u0131r."));
    if (m_hasLayout)
    {
        CNIFStatic* guide=static_cast<CNIFStatic*>(GetChildById(GUIDE_TEXT));
        guide->SetLayoutValue1(nPage==PAGE_SKILL ? 1 : 0);
        guide->SetText(bPotion ? MacroText(L"UIIT_OLDSRO_MACRO_HP_VE_MP_ESIGINI_AYARLAYIN_TEDAVI_ICIN_DURUM_IKS", L"HP ve MP e\u015fi\u011fini ayarlay\u0131n. Tedavi i\u00e7in durum iksiri se\u00e7in.") :
            nPage==PAGE_SKILL ? MacroText(L"UIIT_OLDSRO_MACRO_SALDIRI_VE_BUFF_BECERILERINI_KULLANIM_SIRASINA_S", L"Sald\u0131r\u0131 ve buff becerilerini kullan\u0131m s\u0131ras\u0131na s\u00fcr\u00fckleyin. Sa\u011f t\u0131kla kald\u0131r\u0131n.") :
            MacroText(L"UIIT_OLDSRO_MACRO_AV_MERKEZINDE_BASLATIN_DONUS_VE_DIRILME_ICIN_ILG", L"Av merkezinde ba\u015flat\u0131n. D\u00f6n\u00fc\u015f ve dirilme i\u00e7in ilgili par\u015f\u00f6men gerekir."));
    }
    if (bPotion && m_hasLayout)
        RefreshPotionPage();
    else if (m_hasLayout)
    {
        for (int id=VIGOR_TAB;id<=VIGOR_LAST;++id) GetChildById(id)->SetVisible(0);
        for (int id=POTION_SLIDER; id<=PET_LAST; ++id)
            if (CGWnd* child=GetChildById(id))
                child->SetVisible(0);
    }
    RefreshActionControls();
}

void CNIFMacroWnd::OnPotionTab()
{
    m_vigorPage=GetMessageSenderControlId()==VIGOR_TAB;
    m_petPotionPage=GetMessageSenderControlId()==PET_TAB;
    m_pStatus->SetText(L"");
    RefreshPotionPage();
}

void CNIFMacroWnd::OnPotionThreshold(const MSG*, HWND)
{
    for (int i=0;i<AUTO_POTION_CURE;++i)
    {
        if (GetChildById(VIGOR_BAR+i))
            UpdateThresholdLabel(*static_cast<CNIFSliderCtrl*>(GetChildById(VIGOR_BAR+i)),
                                 *static_cast<CNIFStatic*>(GetChildById(VIGOR_PERCENT+i)));
        CNIFStatic* label=static_cast<CNIFStatic*>(GetChildById(POTION_PERCENT+i));
        if (label && m_thresholdSliders[i])
            UpdateThresholdLabel(*m_thresholdSliders[i],*label);
        CNIFSliderCtrl* pet=static_cast<CNIFSliderCtrl*>(GetChildById(PET_SLIDER+i));
        CNIFStatic* petLabel=static_cast<CNIFStatic*>(GetChildById(PET_PERCENT+i));
        if (pet && petLabel)
            UpdateThresholdLabel(*pet,*petLabel);
    }
}

void CNIFMacroWnd::RefreshPotionPage()
{
    const bool character=!m_petPotionPage && !m_vigorPage;
    Skin(static_cast<CNIFButton*>(GetChildById(VIGOR_TAB)),LString(m_vigorPage ?
        "interface\\option\\opt_video_tab_long01_on.ddj" : "interface\\option\\opt_video_tab_long01_off.ddj"));
    GetChildById(VIGOR_TAB)->SetVisible(1);
    for (int id=VIGOR_NAME;id<=VIGOR_LAST;++id) GetChildById(id)->SetVisible(m_vigorPage);
    GetChildById(POTION_ICON+MACRO_VIGOR)->SetVisible(m_vigorPage);
    GetChildById(POTION_BG+MACRO_VIGOR)->SetVisible(m_vigorPage);
    Skin(static_cast<CNIFButton*>(GetChildById(POTION_TAB)),LString(character ?
        "interface\\option\\opt_video_tab_long01_on.ddj" : "interface\\option\\opt_video_tab_long01_off.ddj"));
    Skin(static_cast<CNIFButton*>(GetChildById(PET_TAB)),LString(!m_petPotionPage ?
        "interface\\option\\opt_video_tab_long01_off.ddj" : "interface\\option\\opt_video_tab_long01_on.ddj"));
    m_pDescription->SetText(MacroText(L"UIIT_OLDSRO_MACRO_POTION_TITLE", L"Otomatik iksir ayarlar\u0131"));
    static_cast<CNIFStatic*>(GetChildById(GUIDE_TEXT))->SetText(character ?
        MacroText(L"UIIT_OLDSRO_MACRO_POTION_HELP", L"\u00c7antadan iksiri yuvas\u0131na s\u00fcr\u00fckleyip HP ve MP e\u015fi\u011fini belirleyin.") :
        MacroText(L"UIIT_OLDSRO_MACRO_PET_HELP", L"Pet i\u00e7in iyile\u015ftirme, besleme ve di\u011fer otomatik i\u015flemler."));
    if (m_vigorPage)
        static_cast<CNIFStatic*>(GetChildById(GUIDE_TEXT))->SetText(
            L"Vigor iksirini s\u00fcr\u00fckleyin. A\u00e7\u0131k HP veya MP e\u015fi\u011fine ula\u015f\u0131ld\u0131\u011f\u0131nda kullan\u0131l\u0131r.");
    GetChildById(POTION_SLOT_HEADER)->SetVisible(character || m_vigorPage);
    GetChildById(SAVE_PAGE)->SetVisible(1);
    for (int i=0;i<AUTO_POTION_COUNT;++i)
    {
        SPotionControls& row=m_aPotion[i];
        row.pName->SetVisible(character);
        row.pEnabled->SetVisible(character);
        GetChildById(POTION_ICON+i)->SetVisible(character);
        GetChildById(POTION_BG+i)->SetVisible(character);
        if (i<AUTO_POTION_CURE)
        {
            m_thresholdSliders[i]->SetVisible(character);
            GetChildById(POTION_PERCENT+i)->SetVisible(character);
        }
    }
    for (int id=PET_FIRST; id<=PET_LAST; ++id)
        GetChildById(id)->SetVisible(m_petPotionPage);
    OnPotionThreshold(NULL,NULL);
}

void CNIFMacroWnd::OnApply()
{
    CAutoPotion* pAutoPotion = g_pCGInterface ? g_pCGInterface->GetAutoPotionManager() : NULL;
    if (!pAutoPotion || m_showMenu || m_nPage!=PAGE_POTION)
        return;

    BYTE enabled[AUTO_POTION_COUNT], thresholds[AUTO_POTION_COUNT];
    for (BYTE i=0;i<AUTO_POTION_COUNT;++i)
    {
        const SPotionControls& row=m_aPotion[i];
        enabled[i]=row.pEnabled->IsChecked();
        if (enabled[i] && !m_characterItems[i])
        {
            m_pStatus->SetText(MacroText(L"UIIT_OLDSRO_MACRO_ETKIN_YUVALARA_CANTADAN_UYGUN_IKSIR_BIRAKIN", L"Etkin yuvalara \u00e7antadan uygun iksir b\u0131rak\u0131n."));
            return;
        }
        thresholds[i]=pAutoPotion->GetPotionConfig(i)->byPercent;
        if (row.pThreshold)
            thresholds[i]=static_cast<BYTE>(m_thresholdSliders[i] ? m_thresholdSliders[i]->GetPos()
                                                               : row.pThreshold->m_nValue+1);
    }
    SPetPotionSettings pet=GetPetPotionSettings();
    if (GetChildById(PET_SLIDER))
    {
        CopyMemory(pet.item,m_petItems,sizeof(m_petItems));
        pet.enabled=0;
        for (int k=0;k<PET_OPTION_COUNT;++k)
        {
            if (!static_cast<CNIFCheckBox*>(GetChildById(PET_CHECK+k))->IsChecked())
                continue;
            if (!pet.item[k])
            {
                m_pStatus->SetText(MacroText(L"UIIT_OLDSRO_MACRO_ETKIN_PET_YUVALARINA_UYGUN_ESYA_BIRAKIN", L"Etkin pet yuvalar\u0131na uygun e\u015fya b\u0131rak\u0131n."));
                return;
            }
            pet.enabled |= 1U<<k;
        }
        pet.hpPercent=static_cast<CNIFSliderCtrl*>(GetChildById(PET_SLIDER))->GetPos();
        pet.hungerPercent=static_cast<CNIFSliderCtrl*>(GetChildById(PET_SLIDER+1))->GetPos();
    }
    SroMacro::PotionSettings draft;
    draft.vigor=GetMacroVigor();
    if (GetChildById(VIGOR_BAR))
    {
        draft.vigor.item=m_characterItems[MACRO_VIGOR];
        draft.vigor.mask=0;
        for (int v=0;v<2;++v)
            if (static_cast<CNIFCheckBox*>(GetChildById(VIGOR_CHECK+v))->IsChecked())
                draft.vigor.mask|=1U<<v;
        draft.vigor.hp=static_cast<CNIFSliderCtrl*>(GetChildById(VIGOR_BAR))->GetPos();
        draft.vigor.mp=static_cast<CNIFSliderCtrl*>(GetChildById(VIGOR_BAR+1))->GetPos();
        if (!draft.vigor.Valid())
        {
            m_pStatus->SetText(L"Vigor yuvas\u0131na uygun iksir b\u0131rak\u0131n.");
            return;
        }
    }
    CopyMemory(draft.item,m_characterItems,sizeof(draft.item));
    CopyMemory(draft.petItem,pet.item,sizeof(draft.petItem));
    for (int i=0;i<AUTO_POTION_COUNT;++i)
    {
        draft.enabled[i]=enabled[i];
        draft.percent[i]=thresholds[i];
    }
    draft.petMask=pet.enabled;
    draft.petHp=pet.hpPercent;
    draft.petHunger=pet.hungerPercent;
    SendMacro(SroMacro::Save,SroMacro::Potion,&draft,sizeof(draft));
}

void CNIFMacroWnd::RefreshActionControls()
{
    RefreshMenuIcons();
    RefreshSkillGrid();
    const bool huntPage=!m_showMenu && m_nPage==PAGE_HUNTING;
    const bool editHunt=huntPage && !m_mapPage && !m_targetPage && !m_sessionPage;
    if (m_chase)
    {
        const bool showMap=huntPage && m_mapPage;
        GetChildById(HUNT_SESSION)->SetVisible(huntPage);
        Skin(static_cast<CNIFButton*>(GetChildById(HUNT_SESSION)),LString(m_sessionPage ?
            "interface\\option\\opt_long_tab_on.ddj" : "interface\\option\\opt_long_tab_off.ddj"));
        for (int k=0;k<7;++k) GetChildById(STATS+k)->SetVisible(huntPage && m_sessionPage);
        RefreshSession();
        GetChildById(PICK_RADIUS)->SetVisible(huntPage && m_targetPage);
        GetChildById(PICK_LABEL)->SetVisible(huntPage && m_targetPage);
        static_cast<CNIFComboBox*>(GetChildById(PICK_RADIUS))->m_pArrowButton->SetEnabled(!m_huntEnabled);
        CNIFButton* trip=static_cast<CNIFButton*>(GetChildById(MAP_TRIP));
        trip->SetVisible(showMap && !m_huntEnabled);
        trip->SetText(m_travel ? L"Durdur" : L"Alana git");
        GetChildById(HUNT_TARGET)->SetVisible(huntPage);
        Skin(static_cast<CNIFButton*>(GetChildById(HUNT_TARGET)),LString(m_targetPage ?
            "interface\\option\\opt_long_tab_on.ddj" : "interface\\option\\opt_long_tab_off.ddj"));
        for (int id=RULE_TITLE;id<=RULE_LAST;++id)
        {
            CGWnd* item=GetChildById(id);
            item->SetVisible(huntPage && m_targetPage);
            if ((id>=RULE_MODE && id<RULE_BERSERK) || id==RULE_NEAR || id==RULE_LIST)
                static_cast<CNIFComboBox*>(item)->m_pArrowButton->SetEnabled(!m_huntEnabled);
            else if ((id>=RULE_BERSERK && id<RULE_SKILL) || (id>=RULE_FLAG && id<RULE_HINT))
                static_cast<CNIFCheckBox*>(item)->SetEnabled(!m_huntEnabled);
            else if (id>=RULE_SKILL && id<=RULE_REMOVE)
                static_cast<CNIFButton*>(item)->SetEnabled(!m_huntEnabled);
        }
        for (int id=HUNT_GENERAL;id<=MAP_LAST;++id)
            GetChildById(id)->SetVisible(id<=HUNT_MAP ? huntPage :
                showMap && (id<MAP_NAME_LABEL || (id>=MAP_HISTORY ? m_huntEnabled : !m_huntEnabled)));
        for (int id=HUNT_CARD;id<=HUNT_CARD_TITLE+1;++id)
            GetChildById(id)->SetVisible(editHunt);
        m_chase->m_pArrowButton->SetEnabled(!m_huntEnabled);
        if (!showMap || m_huntEnabled)
        {
            ReleaseAreaFocus();
            CloseComboList(m_areaList);
            m_areaConfirm=0;
        }
        m_areaList->m_pArrowButton->SetEnabled(!m_huntEnabled && !m_travel);
        for (int cmd=MAP_STORE;cmd<=MAP_ERASE;++cmd)
            if (cmd==MAP_STORE || cmd==MAP_LOAD || cmd==MAP_ERASE)
                GetChildById(cmd)->SetEnabled(!m_travel);
        if (m_travel) m_areaName->SetVisible(0);
        GetChildById(MAP_HERE)->SetEnabled(!m_huntEnabled);
        GetChildById(MAP_CLEAR)->SetEnabled(!m_huntEnabled);
        Skin(static_cast<CNIFButton*>(GetChildById(HUNT_GENERAL)),LString((m_mapPage || m_targetPage || m_sessionPage) ?
            "interface\\option\\opt_long_tab_off.ddj" : "interface\\option\\opt_long_tab_on.ddj"));
        Skin(static_cast<CNIFButton*>(GetChildById(HUNT_MAP)),LString(m_mapPage ?
            "interface\\option\\opt_long_tab_on.ddj" : "interface\\option\\opt_long_tab_off.ddj"));
        if (showMap)
            static_cast<CNIFHuntMap*>(GetChildById(MAP_VIEW))->updated=0;
        if (huntPage)
        {
            m_pDescription->SetText(m_mapPage ? L"Av merkezi ve takip mesafesi" : L"Otomatik av ayarlar\u0131");
            if (m_sessionPage)
            {
                m_pDescription->SetText(L"Av oturumu");
                static_cast<CNIFStatic*>(GetChildById(GUIDE_TEXT))->SetText(
                    L"Yeni avda saya\u00e7lar s\u0131f\u0131rlan\u0131r. Sald\u0131r\u0131 ve toplama say\u0131lar\u0131 g\u00f6nderilen isteklerdir.");
            }
            else if (m_targetPage)
            {
                m_pDescription->SetText(L"Hedefler ve sald\u0131r\u0131 s\u0131ralar\u0131");
                static_cast<CNIFStatic*>(GetChildById(GUIDE_TEXT))->SetText(m_huntEnabled ?
                    L"De\u011fi\u015ftirmek i\u00e7in av\u0131 durdurun." :
                    L"Genel filtre ve hari\u00e7 tutmalar \u00f6nceliklidir. Beceri s\u0131ras\u0131 i\u00e7in Genel veya \u00d6zel'e bas\u0131n.");
            }
            else if (!m_mapPage)
                static_cast<CNIFStatic*>(GetChildById(GUIDE_TEXT))->SetText(
                    L"Harita sayfas\u0131ndan bir merkez se\u00e7in veya av\u0131 bulundu\u011funuz yerde ba\u015flat\u0131n.");
        }
    }
    if (m_filter && m_search)
    {
        GetChildById(FILTER_LABEL)->SetVisible(editHunt);
        GetChildById(SEARCH_LABEL)->SetVisible(editHunt);
        m_filter->SetVisible(editHunt);
        m_search->SetVisible(editHunt);
        m_filter->m_pArrowButton->SetEnabled(!m_huntEnabled);
        m_search->m_pArrowButton->SetEnabled(!m_huntEnabled);
    }
    for (int i=0;i<MODE_COUNT;++i)
    {
        if (!m_huntModes[i])
            continue;
        m_huntModes[i]->SetVisible(editHunt);
        m_huntModes[i]->m_pArrowButton->SetEnabled(!m_huntEnabled);
        GetChildById(HUNT_LABEL+i)->SetVisible(editHunt);
    }
    for (int i=MODE_COUNT;i<OPTION_COUNT;++i)
    {
        if (!m_huntOptions[i])
            continue;
        m_huntOptions[i]->SetVisible(editHunt);
        m_huntOptions[i]->SetEnabled(!m_huntEnabled);
        GetChildById(HUNT_LABEL+i)->SetVisible(editHunt);
    }
    if (m_showMenu)
        return;
    const BYTE bCombat = m_nPage != PAGE_POTION;
    const BYTE bEditing = bCombat;
    m_pSkillTitle->SetVisible(bEditing && (!m_gridReady || m_nPage == PAGE_SKILL));
    for (int i = 0; i < ATTACK_SLOT_COUNT; ++i)
        m_apAttackSlot[i]->SetVisible(bEditing && !m_gridReady);
    m_pRangeTitle->SetVisible(huntPage && !m_targetPage && !m_sessionPage);
    m_pRange->SetVisible(huntPage && !m_targetPage && !m_sessionPage);
    if (!huntPage || m_huntEnabled)
        CloseHuntLists();
    if (m_chase) RefreshMapMode();
    else m_pRange->m_pArrowButton->SetEnabled(!m_huntEnabled);
    m_pStart->SetVisible(bEditing && !m_travel && m_editClass<0 && !IsModeRunning(m_nPage));
    m_pStop->SetVisible(bCombat && IsModeRunning(m_nPage));
}

void CNIFMacroWnd::LoadSkillOrders()
{
    const DWORD owner=g_pLocalPlayer ? g_pLocalPlayer->m_dwGID : 0;
    const LWString name=g_pLocalPlayer ? g_pLocalPlayer->GetCharName() : LWString();
    if (m_gridOwner==owner && m_gridOwnerName==name)
        return;
    m_gridOwner=owner;
    m_gridOwnerName=name;
    m_catalogPage=0;
    ZeroMemory(m_order,sizeof(m_order));
    ZeroMemory(m_savedOrder,sizeof(m_savedOrder));
    if (name.empty())
        return;

    wchar_t path[MAX_PATH], value[ORDER_COUNT*ORDER_SIZE*9+1];
    DWORD ids[ORDER_COUNT*ORDER_SIZE];
    if (!MacroProfilePath(path,_countof(path),false,L"MacroSkills.ini") ||
        !GetPrivateProfileStringW(L"SkillOrder v1",name.c_str(),L"",value,_countof(value),path) ||
        !DecodeSkillProfile(value,ids,_countof(ids)))
        return;
    CopyMemory(m_savedOrder,ids,sizeof(m_savedOrder));
    CopyMemory(m_order,m_savedOrder,sizeof(m_order));
}

void CNIFMacroWnd::OnLearnedSkillsChanged()
{
    CGWnd* wnd=g_pCGInterface ? g_pCGInterface->GetChildById(WINDOW_ID) : NULL;
    if (!wnd || !wnd->IsKindOf(&g_CNIFMacroWndRuntimeClass)) return;
    CNIFMacroWnd* macro=static_cast<CNIFMacroWnd*>(wnd);
    if (!g_pLocalPlayer || macro->m_gridOwner!=g_pLocalPlayer->m_dwGID) return;
    macro->RefreshSkillGrid();
    ResolveClassOrders(macro->m_activePreferences.rules);
}

void CNIFMacroWnd::RefreshSkillGrid()
{
    if (!m_gridReady)
        return;
    const bool visible = !m_showMenu && m_nPage == PAGE_SKILL;
    LoadSkillOrders();
    ResolveSkillOrder(m_savedOrder[ATTACK_ORDER],GRID_ATTACK);
    ResolveSkillOrder(m_savedOrder[BUFF_ORDER],GRID_BUFF);
    ResolveSkillOrder(m_order[ATTACK_ORDER],GRID_ATTACK);
    ResolveSkillOrder(m_order[BUFF_ORDER],GRID_BUFF);
    if (m_editClass>=0) ResolveSkillOrder(m_editOrder,GRID_ATTACK);
    const DWORD* order=EditOrder();
    const int expectedKind=m_buffCatalog ? GRID_BUFF : GRID_ATTACK;
    std::vector<DWORD> ids;
    SPlayerSkillLists* list = visible ? LearnedSkills() : NULL;
    if (list)
        for (SPlayerSkillLists::EntryMap::iterator it=list->skills.begin(); it!=list->skills.end(); ++it)
            if (SkillKind(it->first) == (m_buffCatalog ? GRID_BUFF : GRID_ATTACK))
                ids.push_back(it->first);
    if (visible)
    {
        const int last = ids.empty() ? 0 : (static_cast<int>(ids.size())-1)/CATALOG_SIZE;
        if (m_catalogPage > last)
            m_catalogPage = last;
        m_pDescription->SetText(MacroText(L"UIIT_OLDSRO_MACRO_SKILL_TITLE", L"Otomatik beceri ayarlar\u0131"));
        if (ids.empty() && !IsRunning())
            m_pStatus->SetText(m_buffCatalog ? MacroText(L"UIIT_OLDSRO_MACRO_KULLANILABILIR_BUFF_BECERISI_YOK", L"Kullan\u0131labilir buff becerisi yok.") : MacroText(L"UIIT_OLDSRO_MACRO_OGRENILMIS_SALDIRI_BECERISI_YOK", L"\u00d6\u011frenilmi\u015f sald\u0131r\u0131 becerisi yok."));
        else if (!IsRunning())
            m_pStatus->SetText(L"");
        for (int k=0;k<2;++k)
        {
            CNIFButton* tab=static_cast<CNIFButton*>(GetChildById(GRID_ATTACK+k));
            tab->SetExtent(232,28);
            Skin(tab,LString(k==int(m_buffCatalog) ? "interface\\option\\opt_video_tab_long01_on.ddj" :
                "interface\\option\\opt_video_tab_long01_off.ddj"));
        }
    }
    for (int id=EQUIP_BG;id<=EQUIP_PANEL;++id)
        GetChildById(id)->SetVisible(visible);
    for (int id=GRID_ATTACK; id<=GRID_LEARNED_LABEL; ++id)
        GetChildById(id)->SetVisible(visible);
    if (visible && m_editClass>=0)
    {
        wchar_t title[96];
        swprintf_s(title,_countof(title),L"%s - \u00d6zel sald\u0131r\u0131 s\u0131ras\u0131",huntClassNames[m_editClass]);
        m_pDescription->SetText(title);
        static_cast<CNIFStatic*>(GetChildById(GUIDE_TEXT))->SetText(
            L"Bo\u015f s\u0131ra genel becerileri kullan\u0131r. Kaydet ile hedef tasla\u011f\u0131na d\u00f6n\u00fcn.");
        GetChildById(GRID_BUFF)->SetVisible(0);
    }
    GetChildById(GRID_PREV)->SetVisible(visible && m_catalogPage>0);
    GetChildById(GRID_NEXT)->SetVisible(visible && (m_catalogPage+1)*CATALOG_SIZE<static_cast<int>(ids.size()));
    for (int i=0; i<CATALOG_SIZE+ORDER_SIZE; ++i)
    {
        const bool source = i<CATALOG_SIZE;
        const int n = source ? i : i-CATALOG_SIZE;
        CNIFMacroSkillCell* cell = static_cast<CNIFMacroSkillCell*>(GetChildById((source ? GRID_CATALOG : GRID_ORDER)+n));
        GetChildById(GRID_BORDER+i)->SetVisible(visible);
        cell->SetVisible(visible);
        if (!visible)
            continue;
        if (source)
        {
            const size_t offset = m_catalogPage*CATALOG_SIZE+n;
            m_catalog[n] = offset<ids.size() ? ids[offset] : 0;
        }
        const DWORD skill = source ? m_catalog[n] : order[n];
        CSkillData* data = SkillKind(skill)==expectedKind ? g_GlobalDataManager.FindSkillDataOnDemand(skill) : NULL;
        cell->SetPrimaryTextureName(data ? data->GetRecord()->strUIIconFile : LString(""), 0, 0);
        cell->SetText(L"");
        cell->SetSkill(data ? skill : 0);
    }
}

void CNIFMacroWnd::OnGridAction()
{
    const int id = GetMessageSenderControlId();
    if (id == GRID_NEXT)
        ++m_catalogPage;
    else if (id == GRID_PREV)
    {
        if (m_catalogPage > 0)
            --m_catalogPage;
    }
    else
    {
        m_buffCatalog = m_editClass<0 && id == GRID_BUFF;
        m_catalogPage = 0;
    }
    RefreshSkillGrid();
}

void CNIFMacroWnd::RemoveSlot(int id)
{
    if (IsRunning() || id<GRID_ORDER || id>=GRID_ORDER+ORDER_SIZE)
        return;
    DWORD* order=EditOrder();
    for (int i=id-GRID_ORDER; i+1<ORDER_SIZE; ++i)
        order[i] = order[i+1];
    order[ORDER_SIZE-1] = 0;
    RefreshSkillGrid();
}

void CNIFMacroWnd::DropSkill(CGWnd* source, int x, int y)
{
    for (int i=0;i<ORDER_SIZE;++i)
    {
        CNIFWnd* target=static_cast<CNIFWnd*>(GetChildById(GRID_ORDER+i));
        if (target && target->IsVisible() && target->ContainsPoint(x,y))
        {
            DropSkillOnCell(source,GRID_ORDER+i);
            return;
        }
    }
}

void CNIFMacroWnd::DropSkillOnCell(CGWnd* source, int control)
{
    if (!source || control<GRID_ORDER || control>=GRID_ORDER+ORDER_SIZE ||
        !IsVisible() || IsRunning() || m_showMenu || m_nPage!=PAGE_SKILL ||
        !g_pLocalPlayer || m_gridOwner!=g_pLocalPlayer->m_dwGID)
        return;
    DWORD* selectedOrder=EditOrder();
    const int expectedKind=m_buffCatalog ? GRID_BUFF : GRID_ATTACK;
    DWORD skill=0;
    if (source->IsKindOf(&cellClass) && source->GetParent()==this)
    {
        const int id=source->GetControlId();
        if (id>=GRID_CATALOG && id<GRID_CATALOG+CATALOG_SIZE)
            skill=m_catalog[id-GRID_CATALOG];
        else if (id>=GRID_ORDER && id<GRID_ORDER+ORDER_SIZE)
            skill=selectedOrder[id-GRID_ORDER];
    }
    else if (source->IsKindOf(&g_CIFSlotWithHelpRuntimeClass))
    {
        CIFSlotWithHelp* slot=static_cast<CIFSlotWithHelp*>(source);
        const DWORD kind=slot->GetSlotKind()==CIFSlotWithHelp::SLOT_KIND_QUICKBAR ?
            slot->GetSubKind() : slot->GetSlotKind();
        if (kind==CIFSlotWithHelp::SLOT_KIND_SKILL || kind==CIFSlotWithHelp::SLOT_KIND_SKILL_2)
            skill=slot->GetHelpTargetId();
    }
    if (SkillKind(skill)!=expectedKind)
        return;
    int target=control-GRID_ORDER;
    std::vector<DWORD> order;
    for (int i=0; i<ORDER_SIZE; ++i)
        if (selectedOrder[i] && selectedOrder[i]!=skill)
            order.push_back(selectedOrder[i]);
    if (order.size()==ORDER_SIZE)
    {
        m_pStatus->SetText(MacroText(L"UIIT_OLDSRO_MACRO_BECERI_SIRASI_DOLU", L"Beceri s\u0131ras\u0131 dolu."));
        return;
    }
    if (target>static_cast<int>(order.size()))
        target = static_cast<int>(order.size());
    order.insert(order.begin()+target, skill);
    ZeroMemory(selectedOrder, ORDER_SIZE*sizeof(DWORD));
    for (size_t i=0; i<order.size(); ++i)
        selectedOrder[i] = order[i];
    RefreshSkillGrid();
}

DWORD CNIFMacroWnd::GetAttackSkill(int nShortcut) const
{
    if (nShortcut <= 0 || nShortcut >= CNIFUnderMenuBar::QUICKSLOT_COUNT)
        return 0;

    CIFSlotWithHelp* pSlot = NULL;
    if (CUIWindowSwitch::Instance().bOldUnderBar)
    {
        CGWnd* pOldBar = g_pCGInterface->GetChildById(12);
        if (pOldBar && pOldBar->IsKindOf(&g_CIFUnderBarRuntimeClass) &&
            nShortcut < CIFUnderBar::QUICKSLOT_COUNT)
            pSlot = static_cast<CIFUnderBar*>(pOldBar)->m_apSlots[nShortcut];
    }
    else if (CNIFUnderMenuBar* pBar = g_pCGInterface->GetUnderMenuBar())
    {
        if (pBar->m_apSlotHost[nShortcut])
            pSlot = pBar->GetSlot(nShortcut);
    }

    if (!pSlot || pSlot->GetSubKind() != CIFSlotWithHelp::SLOT_KIND_SKILL_2 ||
        pSlot->m_primaryTextureName.empty())
        return 0;

    const DWORD dwSkill = pSlot->GetHelpTargetId();
    CSkillData* pSkill = g_GlobalDataManager.FindSkillDataOnDemand(dwSkill);
    CIFMainPopup* pPopup = g_pCGInterface->GetMainPopup();
    CIFSkill* pSkillWnd = pPopup ? pPopup->GetSkillWnd() : NULL;
    if (!pSkill || !pSkillWnd || !pSkillWnd->m_skillLists.IsSkillOrHigherKnown(dwSkill) ||
        pSkill->m_params.pTele || pSkill->m_params.pTel2)
        return 0;

    const SSkillRecord* pRecord = pSkill->GetRecord();
    return pRecord->byBasicActivity && pRecord->byTargetRequired &&
        pRecord->byTargetGroupEnemyM && !pRecord->byTargetTypeLand ? dwSkill : 0;
}

void CNIFMacroWnd::OnStart()
{
    if (!IsModeRunning(m_nPage))
        StartMacro(m_nPage);
}

bool CNIFMacroWnd::IsModeRunning(int page) const
{
    return page==PAGE_SKILL ? m_buffEnabled : page==PAGE_HUNTING && m_huntEnabled;
}

void CNIFMacroWnd::SetMacroStatus(int page, const wchar_t* text, bool notify)
{
    if (page==PAGE_HUNTING && m_huntEnabled && *text && wcscmp(text,m_huntHistory[0]))
    {
        for (int i=2;i>0;--i)
        {
            wcscpy_s(m_huntHistory[i],128,m_huntHistory[i-1]);
            m_historyAt[i]=m_historyAt[i-1];
        }
        wcsncpy_s(m_huntHistory[0],128,text,_TRUNCATE);
        m_historyAt[0]=GetTickCount();
    }
    if (notify && *text && g_pCGInterface)
    {
        const wchar_t* feature=page==PAGE_POTION ?
            MacroText(L"UIIT_OLDSRO_MACRO_POTION_TITLE",L"Otomatik iksir") :
            (page==PAGE_SKILL ? MacroText(L"UIIT_OLDSRO_MACRO_SKILL_TITLE",L"Otomatik beceri") : L"Auto Hunt");
        g_pCGInterface->ShowSystemMessageColorFormat(255,0xFFDBC99B,1,L"[%s] %s",feature,text);
    }
    if (!m_showMenu && m_nPage==page)
        m_pStatus->SetText(text);
    const int id=page==PAGE_POTION ? MENU_POTION_SWITCH :
        (page==PAGE_SKILL ? MENU_SKILL_SWITCH : MENU_HUNT_SWITCH);
    CNIFWnd* button=static_cast<CNIFWnd*>(GetChildById(id));
    if (button)
    {
        LWString tooltip(text);
        button->SetTooltipText(&tooltip);
        button->AddStyle(CNIFWnd::STYLE_TOOLTIP);
    }
}

BYTE ClientVipTier(CIGIDObject* obj);
void CNIFMacroWnd::StartMacro(int page)
{
    EndTrip(L"");
    if ((page!=PAGE_SKILL && page!=PAGE_HUNTING) || !m_bReady || !g_pCGInterface ||
        !g_pLocalPlayer || !(g_pLocalPlayer->m_wActiveStates & STATE_ALIVE))
    {
        SetMacroStatus(page,MacroText(L"UIIT_OLDSRO_MACRO_MAKRO_BASLATILAMADI", L"Makro ba\u015flat\u0131lamad\u0131."));
        return;
    }

    if(VipBuff::RequireVipMacro && !VipBuff::AllowsMacro(ClientVipTier(g_pLocalPlayer),page==PAGE_HUNTING))
    {
        SetMacroStatus(page,page==PAGE_HUNTING?L"Platinum VIP required.":L"Gold VIP required.",true);
        return;
    }
    const int order=page==PAGE_SKILL ? BUFF_ORDER : ATTACK_ORDER;
    if (m_gridReady)
    {
        LoadSkillOrders();
        ResolveSkillOrder(m_savedOrder[ATTACK_ORDER],GRID_ATTACK);
        ResolveSkillOrder(m_savedOrder[BUFF_ORDER],GRID_BUFF);
    }
    if (page==PAGE_HUNTING && !m_buffEnabled)
    {
        SetMacroStatus(page,MacroText(L"UIIT_OLDSRO_MACRO_ENABLE_SKILLS_FIRST",L"Avdan \u00f6nce Beceri modunu a\u00e7\u0131n."),true);
        return;
    }
    if (!HasSkillsForMode(order) && !(page==PAGE_SKILL && HasSkillsForMode(ATTACK_ORDER)))
    {
        SetMacroStatus(page,order==BUFF_ORDER ?
            MacroText(L"UIIT_OLDSRO_MACRO_SAVE_SKILL_FIRST",L"Buff veya sald\u0131r\u0131 s\u0131ras\u0131na beceri ekleyip kaydedin.") :
            MacroText(L"UIIT_OLDSRO_MACRO_EN_AZ_BIR_SALDIRI_BECERISI_SECIN",L"En az bir sald\u0131r\u0131 becerisi se\u00e7in."));
        return;
    }
    NavPlace center=g_pLocalPlayer->GetCurrentPlace();
    if (page==PAGE_HUNTING)
    {
        LoadHuntSettings();
        HuntRules draft;
        ReadRules(draft);
        if (!m_applyingReply && (m_editClass>=0 || memcmp(&draft,&m_preferences.rules,sizeof(draft)) ||
            (m_chase && (m_preferences.filter!=m_filter->GetSelection() ||
            m_preferences.search!=m_search->GetSelection() || m_preferences.chase!=m_chase->GetSelection() ||
            m_preferences.pickup!=static_cast<CNIFComboBox*>(GetChildById(PICK_RADIUS))->GetSelection()+1 ||
            m_savedHunt.option[BERSERK]!=DWORD(m_huntModes[BERSERK]->GetSelection())))))
        {
            SetMacroStatus(page,L"Hedef ayarlar\u0131 de\u011fi\u015fti. Kaydedin veya iptal edin.",true);
            return;
        }
        const HuntPoint& point=m_preferences.point;
        const HuntPolygon& saved=m_preferences.polygon;
        if (!m_applyingReply && (m_usePolygon!=m_preferences.usePolygon ||
            (m_usePolygon && (m_draftPolygon.region!=saved.region || m_draftPolygon.count!=saved.count ||
             memcmp(m_draftPolygon.points,saved.points,saved.count*sizeof(saved.points[0]))!=0))))
        {
            SetMacroStatus(page,L"Av alan\u0131 de\u011fi\u015fti. \u00d6nce kaydedin veya iptal edin.",true);
            return;
        }
        if (m_preferences.usePolygon)
        {
            const HuntPolygon& shape=m_preferences.polygon;
            if (!shape.Valid() || shape.region!=center.wRegionID || !shape.Contains(center.x,center.z))
            {
                SetMacroStatus(page,L"Av\u0131 ba\u015flatmak i\u00e7in kay\u0131tl\u0131 \u00e7okgenin i\u00e7ine girin.",true);
                return;
            }
        }
        else if (point.region)
        {
            if (!ResolvePoint(point.region,point.x,point.z,center))
            {
                SetMacroStatus(page,L"Kay\u0131tl\u0131 merkez bu b\u00f6lgede kullan\u0131lam\u0131yor. Haritadan de\u011fi\u015ftirin.",true);
                return;
            }
            const float dx=center.x-g_pLocalPlayer->m_vLocalPos.x,dz=center.z-g_pLocalPlayer->m_vLocalPos.z;
            const float range=m_savedHunt.range*kHuntRangeUnitsPerStep;
            if (dx*dx+dz*dz>range*range)
            {
                SetMacroStatus(page,L"Kay\u0131tl\u0131 av alan\u0131na girin veya merkezi de\u011fi\u015ftirin.",true);
                return;
            }
        }
    }
    if (!m_applyingReply && page==PAGE_HUNTING && !CanSwitchHunt())
        return;
    if (!m_applyingReply)
    {
        BYTE desired=1;
        SendMacro(SroMacro::Toggle,(BYTE)(page-PAGE_POTION),&desired,1);
        return;
    }
    if (!IsRunning() && !AddTimer(TIMER_MACRO, MACRO_TICK_MS))
    {
        SetMacroStatus(page,MacroText(L"UIIT_OLDSRO_MACRO_MAKRO_ZAMANLAYICISI_BASLATILAMADI", L"Makro zamanlay\u0131c\u0131s\u0131 ba\u015flat\u0131lamad\u0131."));
        return;
    }

    if (page==PAGE_HUNTING)
    {
        m_activeHunt=m_savedHunt;
        m_hits.Reset();
        ZeroMemory(m_classCursor,sizeof(m_classCursor));
        m_activePreferences=m_preferences;
        ResolveClassOrders(m_activePreferences.rules);
        if (!m_activePreferences.usePolygon) m_activePreferences.polygon.Clear();
        ZeroMemory(m_huntHistory,sizeof(m_huntHistory));
        ZeroMemory(&m_session,sizeof(m_session));
        m_session.stamp=m_huntStartTime=GetTickCount();
        m_huntSwitchTime=m_huntStartTime;
        m_lastPickup = m_pickupTime = m_deathTime = m_repairTime = 0;
        m_reviveSent = m_berserkSent = m_repairSent = false;
        m_hadHP = m_hadMP = false;
        m_wHuntingRegion=g_pLocalPlayer->m_wRegionId;
        m_vHuntingCenter=g_pLocalPlayer->m_vWorldPos;
        m_huntCenterPlace=center;
        m_vHuntingCenter.x+=center.x-g_pLocalPlayer->m_vLocalPos.x;
        m_vHuntingCenter.y+=center.y-g_pLocalPlayer->m_vLocalPos.y;
        m_vHuntingCenter.z+=center.z-g_pLocalPlayer->m_vLocalPos.z;
        m_huntNavigation.Reset();
        m_huntNavigation.SetPolygon(m_activePreferences.polygon);
        m_huntSelection=0;
        m_fHuntingRange=static_cast<float>(m_activeHunt.range)*kHuntRangeUnitsPerStep;
        m_huntEnabled=true;
    }
    else
        m_buffEnabled=true;
    m_nNextSkill[order]=0;
    m_dwOwner = g_pLocalPlayer->m_dwGID;
    RefreshActionControls();
    SetMacroStatus(page,MacroText(L"UIIT_OLDSRO_MACRO_STATUS_RUNNING", L"Macro etkin."),true);
}

bool CNIFMacroWnd::HasSkillsForMode(int order) const
{
    if (m_gridReady)
    {
        const int expected=order==BUFF_ORDER ? GRID_BUFF : GRID_ATTACK;
        for (int i=0;i<ORDER_SIZE;++i)
            if (SkillKind(m_savedOrder[order][i])==expected)
                return true;
        return false;
    }
    if (order==BUFF_ORDER)
        return false;
    bool found=false;
    for (int i=0;i<ATTACK_SLOT_COUNT;++i)
    {
        const int shortcut=m_apAttackSlot[i]->m_nValue+1;
        if (!shortcut)
            continue;
        if (!GetAttackSkill(shortcut))
            return false;
        found=true;
    }
    return found;
}

bool CNIFMacroWnd::TryNextSkill(int order,int group)
{
    if (!g_pCGInterface->m_pSkillCoolTime || (!m_gridReady && order==BUFF_ORDER))
    {
        if (order==ATTACK_ORDER)
            SetMacroStatus(PAGE_HUNTING,L"Beceri s\u00fcreleri bekleniyor.");
        return false;
    }
    bool cooldown=false,lowMana=false,rejected=false;
    const int expectedKind=order==BUFF_ORDER ? GRID_BUFF : GRID_ATTACK;
    const int count = m_gridReady ? ORDER_SIZE : ATTACK_SLOT_COUNT;
    const DWORD* sequence=m_savedOrder[order];
    int* cursor=&m_nNextSkill[order];
    if (m_gridReady && order==ATTACK_ORDER && group>=0 && group<HuntRules::CLASSES)
    {
        const DWORD* custom=m_activePreferences.rules.skills[group];
        for (int j=0;j<ORDER_SIZE && custom[j];++j)
            if (SkillKind(custom[j])==GRID_ATTACK)
            {
                sequence=custom;
                cursor=&m_classCursor[group];
                break;
            }
    }
    for (int i = 0; i < count; ++i)
    {
        const int nSlot = (*cursor + i) % count;
        const DWORD dwSkill = m_gridReady ? sequence[nSlot] : GetAttackSkill(m_apAttackSlot[nSlot]->m_nValue + 1);
        if (!dwSkill || (m_gridReady && SkillKind(dwSkill)!=expectedKind))
            continue;
        if (order==BUFF_ORDER)
        {
            CGWnd* wnd = g_pCGInterface->GetChildById(22);
            if (!wnd || !wnd->IsKindOf(&g_CIFMagicStateBoardRuntimeClass) ||
                static_cast<CIFMagicStateBoard*>(wnd)->HasState(SMagicState::KIND_SKILL, dwSkill))
                continue;
        }
        if (g_pCGInterface->m_pSkillCoolTime->GetSkillRemainingTime(dwSkill))
        {
            cooldown=true;
            continue;
        }
        CSkillData* data=g_GlobalDataManager.FindSkillDataOnDemand(dwSkill);
        if (!data)
            continue;
        const SSkillRecord* pRecord=data->GetRecord();
        if (!pRecord) continue;
        if (pRecord->nConsumeMP > 0 && g_pLocalPlayer->m_dwMana < static_cast<DWORD>(pRecord->nConsumeMP))
        {
            lowMana=true;
            continue;
        }

        if (!g_InterfaceNetSender.RequestActionOnTarget(dwSkill, 1, order==BUFF_ORDER))
        {
            rejected=true;
            continue;
        }
        *cursor = (nSlot + 1) % count;
        return true;
    }
    if (order==ATTACK_ORDER)
        SetMacroStatus(PAGE_HUNTING,rejected ? L"Sald\u0131r\u0131 iste\u011fi g\u00f6nderilemedi." :
            lowMana && cooldown ? L"Beceriler beklemede veya MP yetersiz." :
            lowMana ? L"Sald\u0131r\u0131 i\u00e7in MP yetersiz." :
            cooldown ? L"Sald\u0131r\u0131 becerilerinin dolmas\u0131 bekleniyor." :
            L"Kullan\u0131labilir sald\u0131r\u0131 becerisi yok.");
    return false;
}

namespace
{
    struct HuntSupplies
    {
        int returnSlot, reviveSlot, repairSlot, energySlot;
        bool hp, mp;

        explicit HuntSupplies(CIFInventory* bag)
            : returnSlot(-1), reviveSlot(-1), repairSlot(-1), energySlot(-1), hp(false), mp(false)
        {
            for (int i = 0; i < bag->GetItemListSize(); ++i)
            {
                CSOItem* item = bag->GetItemAt(i);
                if (!item || !item->IsValid())
                    continue;
                SItemRecord* record = item->GetRefObjData();
                if (!record)
                    continue;
                const STypeID type(record->wTypeBits);
                const BYTE sub = type.GetTID4();
                if (type.IsTypeId_3_3_1())
                {
                    hp = hp || sub == 1 || sub == 3;
                    mp = mp || sub == 2 || sub == 3;
                }
                else if (type.IsTypeId_3_3_3() && sub == 1 && returnSlot < 0)
                    returnSlot = i;
                else if (type.IsTypeId_3_3_13() && sub == 6 && reviveSlot < 0)
                    reviveSlot = i;
                else if (type.IsTypeId_3_3_13() && sub == 7 && repairSlot < 0)
                    repairSlot = i;
                else if (type.IsTypeId_3_3_13() && sub == 14 && energySlot < 0 &&
                    (record->strCodeName==L"ITEM_ETC_SECOND_HWAN_SCROLL_01" ||
                     record->strCodeName==L"ITEM_ETC_SECOND_HWAN_SCROLL_02" ||
                     record->strCodeName==L"ITEM_ETC_SECOND_HWAN_SCROLL_03" ||
                     record->strCodeName==L"ITEM_ETC_SECOND_HWAN_SCROLL_04") &&
                    item->CheckRequirements(CSOItem::REQ_LEVEL))
                    energySlot = i;
            }
        }
    };

    bool NeedsRepair(CIFEquipment* equipment)
    {
        for (int i = 0; i < CIFEquipment::EQUIP_SLOT_COUNT; ++i)
        {
            CSOItem* item = equipment->GetEquipSlotObject(i);
            if (!item || !item->IsValid() || !item->IsRepairable())
                continue;
            const int maximum = item->GetStats()->nDurability;
            if (maximum > 0 && item->GetDurability() <= static_cast<DWORD>(maximum / 10))
                return true;
        }
        return false;
    }
}

bool CNIFMacroWnd::HuntEnabled(HuntOption option) const
{
    return m_huntEnabled && m_activeHunt.option[option]!=MODE_OFF;
}

bool CNIFMacroWnd::TryEnergyOfLife(int slot)
{
    if (!HuntEnabled(ENERGY) || slot<0 || !g_pLocalPlayer->m_bHwanMode ||
        g_pLocalPlayer->m_byHwanCount>=CICPlayer::HWAN_COUNT_MAX ||
        g_pLocalPlayer->m_byHwanCountTarget>=CICPlayer::HWAN_COUNT_MAX)
        return false;

    const DWORD now=GetTickCount();
    if (m_energyAttempted && now-m_energyAttemptTime<15000)
        return false;
    CSOItem* item=g_pCGInterface->GetMainPopup()->GetInventory()->GetItemAt(slot);
    CItemReuseDelayManager* delays=g_pCGInterface->m_pItemReuseDelay;
    const SItemRecord* record=item && item->IsValid() ? item->GetRefObjData() : NULL;
    if (!record || !delays)
        return false;
    if (record->byCoolTime ? delays->GetGroupRemainTime(record->byCoolTime) :
        delays->GetItemRemainTime(record->dwID))
        return false;

    m_energyAttempted=true;
    m_energyAttemptTime=now;
    if (!g_pCGInterface->SendUseItemPacket(slot,-1,-1))
        return false;
    SetMacroStatus(PAGE_HUNTING,MacroText(L"UIIT_STT_SRO_MACRO_SYSTEM_WHAN_POTION",L"Energy of Life kullan\u0131m\u0131 istendi."));
    return true;
}

void CNIFMacroWnd::ProcessDeath()
{
    if (!HuntEnabled(REVIVE) || !(g_pLocalPlayer->m_wActiveStates & STATE_DEAD))
    {
        StopMode(PAGE_HUNTING,MacroText(L"UIIT_OLDSRO_MACRO_KARAKTER_HAYATTA_DEGIL", L"Karakter hayatta de\u011fil."));
        return;
    }
    if (m_activeHunt.option[REVIVE]==MODE_ALTERNATIVE)
    {
        SetMacroStatus(PAGE_HUNTING,MacroText(L"UIIT_STT_SRO_MACRO_AUTO_HUNTING_AUTO_REVIVAL_STANBY",L"Dirilme bekleniyor."));
        return;
    }
    const DWORD now = GetTickCount();
    if (!m_deathTime)
        m_deathTime = now;
    if (now - m_deathTime >= 15000)
    {
        StopMode(PAGE_HUNTING,MacroText(L"UIIT_OLDSRO_MACRO_DIRILME_DOGRULANAMADI", L"Dirilme do\u011frulanamad\u0131."));
        return;
    }
    if (m_reviveSent || !g_pCGInterface->GetMainPopup())
        return;
    CIFMessageBox* box = g_pCGInterface->GetMessageBoxManager()->FindMessageBox(CIFMessageBox::MSGBOX_REBIRTH);
    if (!box || !box->IsVisible() || box->m_dwTargetId != m_dwOwner)
        return;
    CIFInventory* bag = g_pCGInterface->GetMainPopup()->GetInventory();
    if (!bag)
        return;
    const HuntSupplies supplies(bag);
    if (supplies.reviveSlot < 0)
    {
        StopMode(PAGE_HUNTING,MacroText(L"UIIT_OLDSRO_MACRO_DIRILME_PARSOMENI_YOK", L"Dirilme par\u015f\u00f6meni yok."));
        return;
    }
    m_reviveSent = true;
    m_deathTime = now;
    SetMacroStatus(PAGE_HUNTING,MacroText(L"UIIT_OLDSRO_MACRO_DIRILME_BEKLENIYOR", L"Dirilme bekleniyor."));
    if (!g_pCGInterface->SendUseItemPacket(supplies.reviveSlot, -1, -1))
        StopMode(PAGE_HUNTING,MacroText(L"UIIT_OLDSRO_MACRO_DIRILME_PARSOMENI_KULLANILAMADI", L"Dirilme par\u015f\u00f6meni kullan\u0131lamad\u0131."));
}

bool CNIFMacroWnd::ReturnToTown(int slot)
{
    const wchar_t* status=slot<0 ?
        MacroText(L"UIIT_OLDSRO_MACRO_AV_DURDU_DONUS_PARSOMENI_YOK",L"Av durdu. D\u00f6n\u00fc\u015f par\u015f\u00f6meni yok.") :
        MacroText(L"UIIT_OLDSRO_MACRO_AV_DURDU_DONUS_ISTENDI",L"Av durdu. D\u00f6n\u00fc\u015f istendi.");
    if (slot>=0 && !g_pCGInterface->SendUseItemPacket(slot,-1,-1))
        status=MacroText(L"UIIT_OLDSRO_MACRO_DONUS_PARSOMENI_KULLANILAMADI",L"D\u00f6n\u00fc\u015f par\u015f\u00f6meni kullan\u0131lamad\u0131.");
    StopMode(PAGE_HUNTING,status);
    return true;
}

bool CNIFMacroWnd::ProcessSupplies()
{
    if (!HuntEnabled(RETURN_FULL) && !HuntEnabled(RETURN_POTION) && !HuntEnabled(REPAIR) &&
        !HuntEnabled(RETURN_TIME) && !HuntEnabled(ENERGY))
        return false;
    CIFMainPopup* popup = g_pCGInterface->GetMainPopup();
    CIFInventory* bag = popup ? popup->GetInventory() : NULL;
    if (!bag || !bag->GetItemListSize())
        return false;
    const HuntSupplies supplies(bag);
    const bool depleted = (m_hadHP && !supplies.hp) || (m_hadMP && !supplies.mp);
    m_hadHP = supplies.hp;
    m_hadMP = supplies.mp;
    const DWORD timeMode=m_activeHunt.option[RETURN_TIME];
    const bool timedReturn=timeMode && GetTickCount()-m_huntStartTime>=kHuntReturnHours[timeMode]*3600000UL;
    if (timedReturn || (HuntEnabled(RETURN_FULL) && !bag->CountEmptySlots()) ||
        (HuntEnabled(RETURN_POTION) && depleted))
        return ReturnToTown(supplies.returnSlot);
    if (!HuntEnabled(REPAIR) || !popup->GetEquipment() || !NeedsRepair(popup->GetEquipment()))
    {
        m_repairSent = false;
        return TryEnergyOfLife(supplies.energySlot);
    }
    if (m_activeHunt.option[REPAIR]==MODE_ALTERNATIVE)
        return ReturnToTown(supplies.returnSlot);
    if (m_repairSent)
    {
        if (GetTickCount() - m_repairTime >= 8000)
            StopMode(PAGE_HUNTING,MacroText(L"UIIT_OLDSRO_MACRO_TAMIR_DOGRULANAMADI", L"Tamir do\u011frulanamad\u0131."));
        return true;
    }
    if (supplies.repairSlot < 0)
    {
        StopMode(PAGE_HUNTING,MacroText(L"UIIT_OLDSRO_MACRO_DAYANIKLILIK_DUSUK_TAMIR_CEKICI_YOK", L"Dayan\u0131kl\u0131l\u0131k d\u00fc\u015f\u00fck. Tamir \u00e7ekici yok."));
        return true;
    }
    m_repairTime = GetTickCount();
    m_repairSent = true;
    SetMacroStatus(PAGE_HUNTING,MacroText(L"UIIT_OLDSRO_MACRO_TAMIR_BEKLENIYOR", L"Tamir bekleniyor."));
    if (!g_pCGInterface->SendUseItemPacket(supplies.repairSlot, -1, -1))
        StopMode(PAGE_HUNTING,MacroText(L"UIIT_OLDSRO_MACRO_TAMIR_CEKICI_KULLANILAMADI", L"Tamir \u00e7ekici kullan\u0131lamad\u0131."));
    return true;
}

bool CNIFMacroWnd::ProcessPickup()
{
    if (!HuntEnabled(PICKUP) || !g_pCGInterface->GetMainPopup())
        return false;
    CIFInventory* bag = g_pCGInterface->GetMainPopup()->GetInventory();
    const PetFilter::Settings* filter=PetFilter::Active();
    if (!bag || bag->CountEmptySlots()<=int(filter ? filter->rule[PetFilter::RESERVE] : 0))
        return false;
    const DWORD now = GetTickCount();
    const DWORD skip = now - m_pickupTime < 10000 ? m_lastPickup : 0;
    const DWORD id = FindHuntItem(m_wHuntingRegion, m_vHuntingCenter, m_fHuntingRange, skip, &m_activePreferences.polygon,m_activePreferences.pickup*10.0f);
    if (!id || !RequestGroundPickup(id))
        return false;
    if (filter) PetFilter::NoteCharacterRequest(id);
    ++m_session.pickups;
    m_lastPickup = id;
    m_pickupTime = now;
    SetMacroStatus(PAGE_HUNTING,MacroText(L"UIIT_OLDSRO_MACRO_ESYA_TOPLANIYOR", L"E\u015fya toplan\u0131yor."));
    return true;
}

bool CNIFMacroWnd::SelectHuntTarget(const DWORD* skipped, unsigned skippedCount)
{
    CICMonster::HuntScan scan;
    CICMonster* candidates[CICMonster::HUNT_CANDIDATE_COUNT];
    const unsigned count = CICMonster::FindHuntingTargets(m_wHuntingRegion, m_vHuntingCenter,
                                                         m_fHuntingRange, skipped, skippedCount, candidates, m_activePreferences.filter,
                                                         m_activePreferences.chase*kHuntRangeUnitsPerStep,m_activePreferences.polygon,scan,
                                                         m_activePreferences.rules,m_hits,GetTickCount());
    m_outside=scan.outside;
    m_filtered=scan.filtered;
    m_skippedCount=scan.skipped;
    if (!count)
        return false;

    // Prefer a clear leg within each configured tier. Never plan full routes for the shortlist.
    const NavPlace player=g_pLocalPlayer->GetCurrentPlace();
    const DWORD now=GetTickCount();
    unsigned chosen=0, best=4;
    for (unsigned i=0;i<count;++i)
    {
        if (scan.priority[i]!=scan.priority[0])
            break;
        const bool discouraged=m_huntNavigation.IsDiscouraged(player,candidates[i]->GetCurrentPlace(),now);
        const unsigned score=(discouraged ? 2 : 0) + (m_huntNavigation.HasDirectApproach(*candidates[i]) ? 0 : 1);
        if (score<best)
        {
            chosen=i;
            best=score;
            if (!best) break;
        }
    }
    const DWORD next=candidates[chosen]->m_dwGID;
    m_huntNavigation.CancelPatrol();
    g_pCGInterface->SendSelectTargetPacket(next);
    if (g_pCGInterface->m_bSelectRequested)
    {
        ++m_session.selections;
        m_huntSelection = next;
        SetMacroStatus(PAGE_HUNTING,best>=2 ? L"Alternatif yok. Ge\u00e7i\u015f yeniden deneniyor." :
            best ? L"Do\u011frudan yol yok. Rota aranacak." :
            chosen ? L"Yolu a\u00e7\u0131k alternatif hedef se\u00e7iliyor." : L"Hedef se\u00e7iliyor.");
    }
    else
        SetMacroStatus(PAGE_HUNTING,L"Hedef se\u00e7im iste\u011fi g\u00f6nderilemedi.");
    return true;
}

void CNIFMacroWnd::ShowSearchStatus()
{
    const wchar_t* reason=L"Uygun hedef yok";
    if (m_activePreferences.search==WAIT_HERE)
        reason=L"Yerinde bekleme";
    else switch (m_huntNavigation.PatrolStatus())
    {
    case CHuntNavigation::OTHER_MOVE: reason=L"Mevcut hareket bekleniyor"; break;
    case CHuntNavigation::MISSING_CELL: reason=L"NavMesh h\u00fccresi bulunamad\u0131"; break;
    case CHuntNavigation::NO_STEP: reason=L"G\u00fcvenli devriye ad\u0131m\u0131 yok"; break;
    case CHuntNavigation::STALLED: reason=L"Ad\u0131m tak\u0131ld\u0131, y\u00f6n de\u011fi\u015fiyor"; break;
    case CHuntNavigation::PATROL_MOVING: reason=L"Devriyede hedef aran\u0131yor"; break;
    default: reason=L"Devriye s\u0131ras\u0131 bekleniyor"; break;
    }
    wchar_t status[128];
    if (m_outside || m_filtered || m_skippedCount)
        swprintf_s(status,_countof(status),L"%s | S\u0131n\u0131r %u, filtre %u, atlanan %u",
                   reason,m_outside,m_filtered,m_skippedCount);
    else
        swprintf_s(status,_countof(status),L"%s | Uygun mob yok",reason);
    SetMacroStatus(PAGE_HUNTING,status);
}

void CNIFMacroWnd::OnTimer(DWORD dwTimerId)
{
    if (dwTimerId==TIMER_TRIP) { TickTrip(); return; }
    if (dwTimerId != TIMER_MACRO || !IsRunning())
        return;
    if (!g_pCGInterface || !g_pLocalPlayer || g_pLocalPlayer->m_dwGID != m_dwOwner)
    {
        StopMacro(MacroText(L"UIIT_OLDSRO_MACRO_KARAKTER_DURUMU_DEGISTI_MACRO_DURDURULDU", L"Karakter durumu de\u011fi\u015fti. Macro durduruldu."));
        return;
    }
    if(VipBuff::RequireVipMacro)
    {
        BYTE tier=ClientVipTier(g_pLocalPlayer);
        if(m_huntEnabled && !VipBuff::AllowsMacro(tier,true))StopMode(PAGE_HUNTING,L"Platinum VIP required.");
        if(m_buffEnabled && !VipBuff::AllowsMacro(tier,false))StopMode(PAGE_SKILL,L"Gold VIP required.");
        if(!IsRunning())return;
    }
    AccountTime(0);
    RefreshSession();
    if (m_huntEnabled && g_pLocalPlayer->m_wRegionId!=m_wHuntingRegion)
        StopMode(PAGE_HUNTING,MacroText(L"UIIT_OLDSRO_MACRO_KARAKTER_DURUMU_DEGISTI_MACRO_DURDURULDU",L"Karakter durumu de\u011fi\u015fti. Av durduruldu."));
    if (!(g_pLocalPlayer->m_wActiveStates & STATE_ALIVE))
    {
        m_huntNavigation.Reset();
        m_hits.Reset();
        m_huntSelection=0;
        if (m_huntEnabled)
            ProcessDeath();
        return;
    }
    m_deathTime = 0;
    m_reviveSent = false;
    if (g_pLocalPlayer->m_bMovementFrozen)
    {
        StopMacro(MacroText(L"UIIT_OLDSRO_MACRO_HAREKET_ENGELLENDI", L"Hareket engellendi."));
        return;
    }
    if (g_pCGInterface->m_bInputLock || g_pCGInterface->IsTargetingModeActive() ||
        CGWnd::s_pDragWindow || g_pCGInterface->IsActionLocked())
    {
        if (m_huntEnabled)
        {
            m_huntNavigation.Pause();
            SetMacroStatus(PAGE_HUNTING,MacroText(L"UIIT_OLDSRO_MACRO_HUNT_INPUT_BUSY",L"Av bekliyor: karakter veya aray\u00fcz me\u015fgul."));
        }
        return;
    }

    if (m_huntEnabled)
    {
        const D3DXVECTOR3 offset=g_pLocalPlayer->m_vWorldPos-m_vHuntingCenter;
        if (m_activePreferences.usePolygon ?
            !m_activePreferences.polygon.Contains(g_pLocalPlayer->m_vLocalPos.x,g_pLocalPlayer->m_vLocalPos.z) :
            offset.x*offset.x+offset.z*offset.z>m_fHuntingRange*m_fHuntingRange)
            StopMode(PAGE_HUNTING,MacroText(L"UIIT_OLDSRO_MACRO_AV_ALANININ_DISINA_CIKILDI",L"Av alan\u0131n\u0131n d\u0131\u015f\u0131na \u00e7\u0131k\u0131ld\u0131."));
        else if (ProcessSupplies())
            return;
    }
    if (m_buffEnabled && TryNextSkill(BUFF_ORDER))
    {
        m_huntNavigation.Pause();
        if (m_huntEnabled) SetMacroStatus(PAGE_HUNTING,L"Destek becerisi kullan\u0131l\u0131yor.");
        return;
    }
    if (!m_huntEnabled)
        return;

    if (g_pCGInterface->m_bSelectRequested)
    {
        m_huntNavigation.CancelPatrol();
        m_huntNavigation.Pause();
        SetMacroStatus(PAGE_HUNTING,MacroText(L"UIIT_OLDSRO_MACRO_HUNT_TARGET_PENDING",L"Hedef se\u00e7imi i\u00e7in sunucu yan\u0131t\u0131 bekleniyor."));
        return;
    }

    const DWORD dwSelected = g_pCGInterface->GetSelectedObjectId();
    if (m_huntSelection && m_huntSelection != dwSelected)
    {
        ++m_session.misses;
        m_huntNavigation.Skip(m_huntSelection, CHuntNavigation::TARGET_NOT_SELECTED);
    }
    m_huntSelection=0;
    CIGIDObject* pObject = dwSelected ? CIGIDObject::GetGidObject(dwSelected) : NULL;
    CICMonster* pMonster = pObject && pObject->IsKindOf(&g_CICMonsterRuntimeClass)
        ? static_cast<CICMonster*>(pObject) : NULL;
    DWORD skipped[CHuntNavigation::SKIP_COUNT];
    unsigned skippedCount = m_huntNavigation.GetSkippedTargets(skipped);
    for (unsigned i=0; i<skippedCount; ++i)
        if (skipped[i] == dwSelected)
            pMonster = NULL;
    if (g_pLocalPlayer->m_byHwanCount < 5)
        m_berserkSent = false;
    const HuntRules& rules=m_activePreferences.rules;
    if (!pMonster || rules.Priority(pMonster->HuntPriority(m_activePreferences.filter),
        pMonster->HuntClass(),pMonster->m_dwRefObjId,false)<0 ||
        !pMonster->IsHuntingTarget(m_wHuntingRegion, m_vHuntingCenter, m_fHuntingRange,
                                   m_activePreferences.chase*kHuntRangeUnitsPerStep,m_activePreferences.polygon))
    {
        m_huntNavigation.CancelPursuit();
        if (!m_huntNavigation.IsPatrolling() && (!(rules.flags&HuntRules::HOLD_LOOT) || !UnderAttack()) && ProcessPickup())
        {
            m_huntNavigation.Cancel();
            return;
        }
        if (SelectHuntTarget(skipped, skippedCount))
            return;
        if (m_activePreferences.search!=WAIT_HERE)
            m_huntNavigation.Patrol(m_huntCenterPlace, m_fHuntingRange, m_activePreferences.search==COMPACT);
        AccountTime(1);
        ShowSearchStatus();
        return;
    }
    const CHuntNavigation::Result approach = m_huntNavigation.Approach(*pMonster, m_huntCenterPlace, m_fHuntingRange);
    if (approach == CHuntNavigation::WALKING)
    {
        AccountTime(2);
        SetMacroStatus(PAGE_HUNTING, MacroText(L"UIIT_OLDSRO_MACRO_HUNT_DETOUR", L"Hedefe giden rota izleniyor."));
        return;
    }
    if (approach != CHuntNavigation::ATTACK)
    {
        ++m_session.routes;
        m_huntNavigation.Skip(dwSelected, approach);
        const wchar_t* reason = approach == CHuntNavigation::NO_MESH ?
            MacroText(L"UIIT_OLDSRO_MACRO_HUNT_MESH_MISSING", L"Hedef i\u00e7in NavMesh verisi eksik.") :
            (approach == CHuntNavigation::SEARCH_LIMIT ?
             MacroText(L"UIIT_OLDSRO_MACRO_HUNT_ROUTE_LIMIT", L"Rota arama s\u0131n\u0131r\u0131na ula\u015f\u0131ld\u0131.") :
             MacroText(L"UIIT_OLDSRO_MACRO_HUNT_NO_ROUTE", L"Hedefe y\u00fcr\u00fcnebilir rota bulunamad\u0131."));
        SetMacroStatus(PAGE_HUNTING, reason);
        skippedCount = m_huntNavigation.GetSkippedTargets(skipped);
        SelectHuntTarget(skipped, skippedCount);
        return;
    }
    const int group=pMonster->HuntClass();
    if (HuntEnabled(BERSERK) && (rules.berserkMask&(1U<<group)) &&
        !m_berserkSent && g_pLocalPlayer->m_byHwanCount >= 5)
    {
        m_berserkSent = true;
        CGInterface::ReleaseHwanIfFull();
        return;
    }
    if (TryNextSkill(ATTACK_ORDER,group))
    {
        ++m_session.attacks;
        m_huntNavigation.NoteAttack(*pMonster);
        SetMacroStatus(PAGE_HUNTING,L"Sald\u0131r\u0131 iste\u011fi g\u00f6nderildi.");
    }
}

bool CNIFMacroWnd::CanSwitchHunt()
{
    if (GetTickCount()-m_huntSwitchTime>=3000U)
        return true;
    SetMacroStatus(PAGE_HUNTING,MacroText(L"UIIT_OLDSRO_MACRO_HUNT_SWITCH_WAIT",L"Av durumunu tekrar de\u011fi\u015ftirmek i\u00e7in 3 saniye bekleyin."));
    return false;
}

void CNIFMacroWnd::RequestStop(int page)
{
    if (page==PAGE_HUNTING)
    {
        if (!CanSwitchHunt())
            return;
    }
    BYTE desired=0;
    SendMacro(SroMacro::Toggle,(BYTE)(page-PAGE_POTION),&desired,1);
}

void CNIFMacroWnd::StopMode(int page, const wchar_t* status)
{
    if (!IsModeRunning(page))
        return;
    if (page==PAGE_SKILL && m_huntEnabled)
    {
        SetMacroStatus(page,MacroText(L"UIIT_OLDSRO_MACRO_STOP_HUNT_FIRST",L"\u00d6nce otomatik av\u0131 durdurun."),true);
        return;
    }
    if (!m_applyingReply && g_pLocalPlayer && m_syncOwner==g_pLocalPlayer->m_dwGID)
    {
        CMsgStreamBuffer stop(SroMacro::Request);
        stop << BYTE(SroMacro::Toggle) << BYTE(page-PAGE_POTION) << BYTE(0);
        SendNetMessage(&stop);
    }
    if (page==PAGE_SKILL)
        m_buffEnabled=false;
    else
    {
        m_huntNavigation.Reset();
        m_hits.Reset();
        m_huntSelection=0;
        AccountTime(0);
        m_huntEnabled=false;
    }
    if (!IsRunning())
        KillTimer(TIMER_MACRO);
    RefreshActionControls();
    SetMacroStatus(page,status,true);
}

void CNIFMacroWnd::StopMacro(const wchar_t* status)
{
    StopMode(PAGE_HUNTING,status);
    StopMode(PAGE_SKILL,status);
}

void CNIFMacroWnd::OnStop()
{
    RequestStop(m_nPage);
}

bool CNIFMacroWnd::ContainsWindow(const CGWnd* window) const
{
    for (const CGWnd* parent=window; parent; parent=parent->GetParent())
        if (parent==this)
            return true;
    return false;
}

void CNIFMacroWnd::HidePanel()
{
    EndTrip(L"");
    m_editClass=-1;
    if (m_bReady)
    {
        CopyMemory(m_order,m_savedOrder,sizeof(m_order));
        ApplyHuntSettings();
    }
    CloseHuntLists();
    CGWnd* capture=GetCaptureWindow();
    if (ContainsWindow(capture))
        capture->ReleaseCapture();
    if (ContainsWindow(s_pDragWindow))
        SetDragWindow(NULL);
    if (ContainsWindow(GetHoverWindow()))
        SetHoverWindow(NULL);
    CNIFMainFrame::CloseWindow();
}

char CNIFMacroWnd::CloseWindow()
{
    ClosePetFilter();
    filterOwner=0;
    filterName[0]=0;
    filterSettings.Reset();
    PetFilter::Install(0,filterSettings);
    HidePanel();
    m_applyingReply=true;
    StopMacro(L"");
    m_applyingReply=false;
    if (m_syncOwner && g_pLocalPlayer && m_syncOwner==g_pLocalPlayer->m_dwGID)
    {
        // A start acknowledgement can still be in flight during world teardown.
        for (int feature=SroMacro::Hunt;feature>=SroMacro::Skill;--feature)
        {
            CMsgStreamBuffer stop(SroMacro::Request);
            stop << BYTE(SroMacro::Toggle) << BYTE(feature) << BYTE(0);
            SendNetMessage(&stop);
        }
    }
    SetMacroPotionPaused(true);
    m_pending=-1;
    m_synced=false;
    m_syncOwner=0;
    m_gridOwner=0;
    m_gridOwnerName.clear();
    m_huntOwner=0;
    m_huntOwnerName.clear();
    m_huntSwitchTime=GetTickCount()-3000U;
    return 1;
}
