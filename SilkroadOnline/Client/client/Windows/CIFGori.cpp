#include "CIFGori.h"
#include "CIFNormalTile.h"
#include "CIFStretchWnd.h"
#include "CIFBarWnd.h"
#include "CIFHelperBubbleWindow.h"
#include "../../../GoriExchange.h"
#include "CIFListCtrl.h"
#include "CIFVerticalScroll.h"
#include "CIFButton.h"
#include "CIFSlotWithHelp.h"
#include "CIFMainPopup.h"
#include "CIFInventory.h"
#include "CGInterface.h"
#include "CGFXMainFrame.h"
#include "CSOItem.h"
#include "CGlobalDataManager.h"
#include "Data/CItemData.h"
#include "CTextStringManager.h"
#include "CInterfaceNetSender.h"
#include "SGWndRuntimeClass.h"
#include "EngineCommon/MemPoolManager.h"
#include <new>

SGWndRuntimeClass g_CIFGoriRuntimeClass("CIFGori", CIFGori::CreateObject, CIFGori::DestroyObject,
    &g_CIFMainFrameRuntimeClass, sizeof(CIFGori), 0);
BEGIN_MSGMAP(CIFGori, CIFMainFrame)
    MSGMAP_ENTRY(2,0x806D,10,10,MSGSIG_V_MESSAGE_HWND,CIFGori::OnSelect)
    MSGMAP_ENTRY(1,0,12,12,MSGSIG_V,CIFGori::OnExchange)
    MSGMAP_ENTRY(1,0,13,13,MSGSIG_V,CIFGori::OnCancel)
END_MSGMAP()

namespace
{
    enum { GoriWnd = 1761 };
    const wchar_t* Text(const wchar_t* key) { return g_TextStringManager.GetText(key)->c_str(); }
    CIFInventory* Inventory()
    {
        CIFMainPopup* popup = g_pCGInterface->GetMainPopup();
        return popup ? popup->GetInventory() : NULL;
    }
}

CIFGori* CIFGori::CreateObject()
{
    void* mem = MemCacheAlloc(sizeof(CIFGori));
    return mem ? new(mem) CIFGori() : NULL;
}
void CIFGori::DestroyObject(CIFGori* w)
{
    if (w) { w->~CIFGori(); MemCacheFree(w); }
}
void* CIFGori::GetClassMetadataAddress() { return &g_CIFGoriRuntimeClass; }
int CIFGori::GetClassMetadataValue() { return (int)g_CIFGoriRuntimeClass.pParent; }
void* CIFGori::GetSharedDispatchMetadata() { return &g_CIFGoriMessageMap; }

CIFWnd* CIFGori::Child(SGWndRuntimeClass* type,int id,int x,int y,int w,int h,const char* tex)
{
    RECT rc = {x,y,w,h};
    CIFWnd* child = static_cast<CIFWnd*>(CGWnd::CreateWnd(this,type,&rc,id,0));
    if (child)
    {
        child->SetFontHandle(g_pMainFrame->GetFontHandle(0));
        child->SetLayoutValue1(1);
        child->SetLayoutValue2(0);
        if (type == &g_CIFStretchWndRuntimeClass)
        {
            // The six-piece skin rotates the two side textures for top and bottom.
            CIFStretchWnd* frame = static_cast<CIFStretchWnd*>(child);
            frame->LoadFrameTextures(LString(tex));
            frame->VirtualHook47(0);
            frame->VirtualHook40();
            frame->m_dwBackColor = 0xFF000000;
        }
        else if (tex)
        {
            child->SetPrimaryTextureName(LString(tex),0,0);
            if (type == &g_CIFNormalTileRuntimeClass)
            {
                // NormalTile divides by the texture size when drawing the background.
                CIFNormalTile* bg = static_cast<CIFNormalTile*>(child);
                const SIZE& size = bg->m_aEdgeSize[CIFTileWnd::EDGE_LEFT];
                if (!bg->m_apEdgeTex[CIFTileWnd::EDGE_LEFT] || size.cx <= 0 || size.cy <= 0)
                {
                    bg->SetVisible(0);
                    return child;
                }
            }
            child->RebuildGeometry();
        }
    }
    return child;
}

char CIFGori::OnCreate(int param)
{
    if (!CIFMainFrame::OnCreate(param)) return 0;
    SetPrimaryTextureName(LString("interface\\frame\\mframe_wnd_"),0,0);
    const char* box = "interface\\ifcommon\\com_blacksquare_";
    const char* button = "interface\\ifcommon\\com_button.ddj";
    if (!Child(&g_CIFNormalTileRuntimeClass,20,10,39,284,157,"interface\\ifcommon\\bg_tile\\com_bg_tile_b.ddj") ||
        !Child(&g_CIFFrameRuntimeClass,21,8,36,288,164,"interface\\option\\opt_inner_box_") ||
        !Child(&g_CIFStaticRuntimeClass,22,22,55,48,48,"interface\\messagebox\\msgbox_itemwindow.ddj") ||
        !Child(&g_CIFStretchWndRuntimeClass,23,81,50,201,96,box) ||
        !Child(&g_CIFStretchWndRuntimeClass,24,129,161,120,22,box) ||
        !Child(&g_CIFStaticRuntimeClass,25,108,161,20,20,"interface\\ifcommon\\com_moneybutton.ddj"))
        return 0;
    CIFWnd* title = Child(&g_CIFBarWndRuntimeClass,26,85,54,177,22,"interface\\ifcommon\\com_bar01_");
    slot = static_cast<CIFSlotWithHelp*>(Child(&g_CIFSlotWithHelpRuntimeClass,9,30,63,32,32,NULL));
    preview = static_cast<CIFSlotWithHelp*>(Child(&g_CIFSlotWithHelpRuntimeClass,15,255,78,1,1,NULL));
    list = static_cast<CIFListCtrl*>(Child(&g_CIFListCtrlRuntimeClass,10,91,78,163,63,NULL));
    scroll = static_cast<CIFVerticalScroll*>(Child(&g_CIFVerticalScrollRuntimeClass,11,263,94,15,15,NULL));
    cost = static_cast<CIFStatic*>(Child(&g_CIFStaticRuntimeClass,14,132,163,114,18,NULL));
    exchange = static_cast<CIFButton*>(Child(&g_CIFButtonRuntimeClass,12,36,209,110,22,button));
    CIFButton* cancel = static_cast<CIFButton*>(Child(&g_CIFButtonRuntimeClass,13,157,209,110,22,button));
    if (!preview || !title || !slot || !list || !scroll || !cost || !exchange || !cancel) return 0;
    cost->SetLayoutValue2(1);
    exchange->SetLayoutValue2(1);
    cancel->SetLayoutValue2(1);
    title->SetText(Text(L"UIO_CTL_SELECT"));
    cancel->SetText(Text(L"UIIT_CTL_CANCEL"));
    exchange->SetText(Text(L"UIIT_STT_EXCHANGE"));
    preview->SetVisible(0);
    preview->SetSlotKind(GoriWnd);
    preview->SetFlag64(0);
    previewRow = -1;
    scroll->SetLinkedView(list);
    slot->SetSlotKind(GoriWnd);
    slot->SetHelpKind(0);
    slot->SetFlag64(0);
    list->m_nMaxVisibleRows = 3;
    list->SetRowHeight(21);
    list->SetTextWidthRect(0);
    list->SetFullRowHeightRect(1);
    list->SetFullRowHitTest(1);
    list->SetTrackHover(1);
    list->SetShowHoverRect(1);
    list->SetHoverRectColor(0xAA397A40);
    list->m_bShowSelectionRect = 1;
    list->m_dwSelectionRectColor = 0xFF387D3B;
    list->SetStateTextColors(0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF);
    Reset();
    return 1;
}

void CIFGori::Reset()
{
    HidePreview();
    list->ClearHover();
    pending = false;
    hasGold = false;
    sourceIndex = -1;
    sourceId = fee = 0;
    slot->SetSlotObject(NULL);
    slot->SetPrimaryTextureName(LString(),0,0);
    list->DeleteAllItems();
    list->OnScrollPos(0);
    scroll->SetRange(0,0,1);
    cost->FontTexture().SetAllColorSlots(0xFFFFFFFF);
    cost->SetNumberText(0,true);
    exchange->SetEnabled(false);
}

static CIFGori* FindGoriWindow()
{
    CGWnd* wnd = g_pCGInterface ? g_pCGInterface->GetChildById(GoriWnd) : NULL;
    return wnd && wnd->IsKindOf(&g_CIFGoriRuntimeClass) ?
        static_cast<CIFGori*>(wnd) : NULL;
}

CIFGori* CIFGori::Active()
{
    CIFGori* window = FindGoriWindow();
    return window && window->IsVisible() ? window : NULL;
}

void CIFGori::Open(DWORD npc, bool item)
{
    g_pCGInterface->ShowInventoryPanel();
    if (!Inventory()) return;
    CGWnd* child = g_pCGInterface->GetChildById(GoriWnd);
    if (!child)
    {
        RECT rc = {0,0,304,248};
        child = CGWnd::CreateWnd(g_pCGInterface,&g_CIFGoriRuntimeClass,&rc,GoriWnd,0);
        if (!child) return;
        g_pCGInterface->CenterWndAndSavePosition(GoriWnd,NULL);
    }
    if (!child->IsKindOf(&g_CIFGoriRuntimeClass)) return;
    CIFGori* w = static_cast<CIFGori*>(child);
    // A terminal reply carries no request ID. Keep one request across close/reopen.
    if (w->pending)
        return;
    w->Reset();
    w->npcId = npc;
    w->coupon = item;
    w->SetText(Text(item ? L"UIIT_STT_ITEM_CHANGE_TITLE" : L"UIIT_STT_CHARGE_GOLD_TITLE"));
    w->SetVisible(1);
    g_pCGInterface->OnWndToggled(w);
}

char CIFGori::CloseWindow()
{
    if (pending)
        HidePreview();
    else
        Reset();
    SetVisible(0);
    g_pCGInterface->OnWndToggled(this);
    return 1;
}
void CIFGori::OnCancel() { CloseWindow(); }
void CIFGori::HidePreview()
{
    CIFHelperBubbleWindow* bubble = g_pCGInterface->GetHelperBubble();
    if (bubble && bubble->m_pTargetWnd == preview)
    {
        bubble->m_pTargetWnd = NULL;
        bubble->SetVisible(0);
        if (g_pCGInterface->GetWindow103()) g_pCGInterface->GetWindow103()->SetVisible(0);
    }
    previewRow = -1;
    preview->SetSlotObject(NULL);
}

void CIFGori::UpdateChildrenAndOrder()
{
    CIFMainFrame::UpdateChildrenAndOrder();
    if (!list || !preview || !IsVisible()) return;
    if (sourceIndex >= 0 && !pending)
    {
        CIFInventory* inv = Inventory();
        CSOItem* current = inv ? inv->GetItemAt(sourceIndex) : NULL;
        if (!current || !current->IsValid() || current->GetRefItemId() != sourceId)
        {
            Reset();
            return;
        }
        const bool enough = inv->m_n64Gold >= fee;
        if (enough != hasGold)
        {
            hasGold = enough;
            cost->FontTexture().SetAllColorSlots(enough ? 0xFFFFFFFF : 0xFFFF4A4A);
            OnSelect(0,0);
        }
    }
    int row = list->m_nHoverRow;
    if (row == previewRow) return;
    HidePreview();
    DWORD id = 0;
    if (row < 0 || !list->GetItemData(row,&id) || !slot->GetSlotObject() ||
        !g_pCGInterface->GetHelperBubble() || !g_pCGInterface->GetWindow103()) return;
    CSOItem result;
    result = *slot->GetSlotObject();
    if (coupon || (Gori::ApplyRigidRules && Gori::RollBlue)) result.ClearMagicParams();
    if (coupon || (Gori::ApplyRigidRules && Gori::RollWhite)) result.SetVariance(0);
    if (coupon) { result.SetOptLevel(0); result.SetQuantity(1); }
    result.SetRefItemId(id);
    if (!result.GetRefObjData()) return;
    result.ApplyAllStatRolls(result.GetRefObjData()->wTypeBits);
    preview->SetSlotObjectFromValue(&result);
    RECT rc;
    list->GetRect(&rc);
    preview->MoveTo(rc.left+rc.right,rc.top+(row-list->m_nFirstVisibleRow)*21);
    previewRow = row;
    preview->ShowTooltip();
}

void CIFGori::OnSelect(int,int)
{
    exchange->SetEnabled(!pending && sourceIndex >= 0 && list->GetSelectedRow() >= 0 &&
        Inventory() && Inventory()->m_n64Gold >= fee);
}

char CIFGori::DefaultReject(CGWnd* from,int,int)
{
    if (!IsVisible() || pending || !from || !from->IsKindOf(&g_CIFSlotWithHelpRuntimeClass)) return 1;
    CIFSlotWithHelp* src = static_cast<CIFSlotWithHelp*>(from);
    if (src == slot) { Reset(); return 1; }
    int i = src->GetSourceIndex();
    CIFInventory* inv = Inventory();
    if (!inv || src->GetSlotKind()!=70 || !src->ReadSlotState() || i<0 ||
        i>=inv->GetItemListSize() || i>242) return 1;
    CSOItem* item = inv->GetItemAt(i);
    if (!item || item!=src->GetSlotObject() || !item->IsValid()) return 1;
    SItemRecord* rec = item->GetRefObjData();
    if (!rec) return 1;
    Reset();
    if (item->GetRentInfo()->GetFlags())
    {
        g_pCGInterface->ShowSystemMessageByType(0,Text(L"UIIT_STT_ITEM_CHANGE_ERROR"));
        return 1;
    }
    if (coupon)
    {
        if (!Gori::CouponSource(rec->wTypeBits) || !item->GetOverlapCount() || item->GetOverlapCount()>65535)
        {
            g_pCGInterface->ShowSystemMessageByType(0,Text(L"UIIT_STT_ITEM_CHANGE_ERROR"));
            return 1;
        }
        sourceId = item->GetRefItemId();
        sourceIndex = i;
        slot->SetSlotObjectFromValue(item);
        pending = g_InterfaceNetSender.SendGori(Gori::Coupon,npcId,(BYTE)(i+13),sourceId,0);
        if (!pending) Reset();
        return 1;
    }
    if (!Gori::EquipmentSource(rec->wTypeBits) || !rec->byCanTrade ||
        !rec->byCanRepair || !item->IsRepairable())
    {
        g_pCGInterface->ShowSystemMessageByType(0,Text(L"UIIT_STT_CHARGE_GOLD_APPRAISAL_GEMSTONE_ERROR"));
        return 1;
    }
    std::string code(rec->strCodeName.begin(),rec->strCodeName.end());
    int count = 0;
    for (int n=0;n<Gori::MaxChoices;++n)
    {
        std::string target;
        const char* label = Gori::Choice(code,n,target);
        if (!label) break;
        std::wstring name(target.begin(),target.end());
        DWORD id = g_GlobalDataManager.GetItemIdByWideName(name.c_str());
        CItemData* data = id ? g_GlobalDataManager.FindItemDataOnDemand(id) : NULL;
        SItemRecord* result = data ? data->GetRecord() : NULL;
        if (!result || !Gori::EquipmentPair(rec->wTypeBits,result->wTypeBits) ||
            result->byCountry != rec->byCountry || result->dwExt1C4 != rec->dwExt1C4 ||
            result->byExt1D0 != rec->byExt1D0 || result->dwRarity != rec->dwRarity) continue;
        std::wstring text(label,label+strlen(label));
        list->AddItem(-1,LWString(text.c_str()),id,0);
        ++count;
    }
    if (!count || !Gori::Fee(rec->qwPrice,fee))
    {
        Reset();
        g_pCGInterface->ShowSystemMessageByType(0,Text(L"UIIT_STT_CHARGE_GOLD_APPRAISAL_GEMSTONE_ERROR"));
        return 1;
    }
    sourceId = item->GetRefItemId();
    sourceIndex = i;
    slot->SetSlotObjectFromValue(item);
    scroll->SetRange(0,count>3 ? count-3 : 0,1);
    cost->SetNumberText(fee,true);
    bool enough = hasGold = inv->m_n64Gold >= fee;
    cost->FontTexture().SetAllColorSlots(enough ? 0xFFFFFFFF : 0xFFFF4A4A);
    if (Gori::ApplyRigidRules)
    {
        if (Gori::RollPlus && !item->GetOptLevel())
            g_pCGInterface->ShowSystemMessageByType(0,L"Gori: +0 will roll between +0 and +5.");
        if (Gori::RollWhite) g_pCGInterface->ShowSystemMessageByType(0,L"Gori: White stats will be rerolled.");
        if (Gori::RollBlue) g_pCGInterface->ShowSystemMessageByType(0,L"Gori: Blue options will be replaced and may be lost.");
    }
    if (!enough) g_pCGInterface->ShowSystemMessageByType(0,Text(L"UIIT_MSG_STRGERR_NOT_ENOUGH_GOLD"));
    list->SetSelectedRow(count==1 ? 0 : -1);
    OnSelect(0,0);
    return 1;
}

void CIFGori::OnExchange()
{
    DWORD target = 0;
    CIFInventory* inv = Inventory();
    if (!inv || pending || sourceIndex<0 || sourceIndex>=inv->GetItemListSize() ||
        list->GetSelectedRow()<0 || !list->GetItemData(list->GetSelectedRow(),&target)) return;
    CSOItem* item = inv->GetItemAt(sourceIndex);
    if (!item || !item->IsValid() || item->GetRefItemId()!=sourceId || inv->m_n64Gold<fee)
    {
        Reset();
        return;
    }
    if (coupon && item->GetOverlapCount()>1)
    {
        int n = 0;
        for (; n<inv->GetItemListSize(); ++n)
        {
            CSOItem* other = inv->GetItemAt(n);
            if (!other || !other->IsValid()) break;
        }
        if (n == inv->GetItemListSize())
        {
            g_pCGInterface->ShowSystemMessageByType(0,L"Gori: One empty inventory slot is required.");
            return;
        }
    }
    pending = g_InterfaceNetSender.SendGori(coupon ? Gori::Coupon : Gori::Equipment,
        npcId,(BYTE)(sourceIndex+13),sourceId,target);
    if (pending) exchange->SetEnabled(false);
}

void CIFGori::Choices(BYTE slotId, DWORD source, const DWORD* ids, BYTE count)
{
    CIFGori* w = FindGoriWindow();
    if (!w || !w->coupon || !w->pending || w->sourceIndex+13 != slotId || source != w->sourceId) return;
    if (!w->IsVisible())
    {
        w->Reset();
        return;
    }
    w->pending = false;
    int rows = 0;
    for (int i=0;i<count;++i)
    {
        CItemData* data = g_GlobalDataManager.FindItemDataOnDemand(ids[i]);
        SItemRecord* item = data ? data->GetRecord() : NULL;
        if (!item) continue;
        w->list->AddItem(-1,LWString(Text(item->strNameStrID.c_str())),ids[i],0);
        ++rows;
    }
    if (!rows)
    {
        w->Reset();
        g_pCGInterface->ShowSystemMessageByType(0,Text(L"UIIT_STT_ITEM_CHANGE_ERROR"));
        return;
    }
    w->scroll->SetRange(0,rows>3 ? rows-3 : 0,1);
    w->list->SetSelectedRow(rows==1 ? 0 : -1);
    w->OnSelect(0,0);
}

void CIFGori::Answer()
{
    CIFGori* w = FindGoriWindow();
    if (w && w->pending) w->Reset();
}
