#pragma once

#include "CNIFMainFrame.h"
#include "AutoPotion.h"
#include "HuntNavigation.h"
#include "HuntAreaLibrary.h"
#include "HuntRules.h"
class CICharactor;
#include "../../../../Common/SroMacro.h"
class CMsgStreamBuffer;

class CNIFButton;
class CNIFCheckBox;
class CNIFComboBox;
class CNIFEdit;
class CNIFSpinButtonCtrl;
class CNIFSliderCtrl;

class CNIFMacroWnd : public CNIFMainFrame
{
public:
    enum { WINDOW_ID = 0x7A10, WINDOW_WIDTH = 420, WINDOW_HEIGHT = 250, ORDER_SIZE = 24 };

    CNIFMacroWnd();
    virtual ~CNIFMacroWnd();
    virtual void* GetClassMetadataAddress();
    virtual int GetClassMetadataValue();
    virtual void* GetSharedDispatchMetadata();
    virtual char OnCreate(int nParam);
    virtual char CloseWindow();
    virtual void OnTimer(DWORD dwTimerId);

    static CNIFMacroWnd* CreateObject();
    static void DestroyObject(CNIFMacroWnd* pWnd);
    bool OpenSettings(bool show = true);
    bool IsRunning() const { return m_buffEnabled || m_huntEnabled; }
    bool IsHunting() const { return m_huntEnabled; }
    void ShowAutoHunt();
    void ShowAutoPotion();
    bool IsAutoPotionShown() const;
    void HidePanel();
    void ShowMenu();
    void OnMenuAction();
    enum { FILTER_WINDOW_ID=0x7A13 };
    void OnPetFilter();
    static bool ClosePetFilter();
    void RefreshFilterSwitch();
    void OnSavePage();
    void OnHuntMapAction();
    void OnRuleAction();
    static void NoteHuntHit(CICharactor* caster,DWORD victim);
    static void OnLearnedSkillsChanged();
    void OnAreaAction();
    void OnTrip();
    void OnSession();
    void MarkHuntPoint(WORD region,float x,float z);
    void UpdateHuntMap();
    void OnCancelPage();
    void OnCloseMenu();
    void OnGridAction();
    void DropSkill(CGWnd* source, int x, int y);
    void DropSkillOnCell(CGWnd* source, int control);
    void RemoveSlot(int control);

    void OnSelectPage();
    void OnApply();
    void OnPotionTab();
    void OnPotionThreshold(const MSG* pMsg, HWND hWnd);
    void AssignPotionItem(int control, CGWnd* source);
    void DropPotionItem(CGWnd* source, int x, int y);
    static void ReceiveMacro(CMsgStreamBuffer* msg);
    void OnStart();
    void OnStop();

private:
    bool ContainsWindow(const CGWnd* window) const;
    void SelectPage(int nPage);
    DWORD GetAttackSkill(int nShortcut) const;
    bool TryNextSkill(int order,int group=-1);
    bool IsModeRunning(int page) const;
    bool HasSkillsForMode(int order) const;
    void StopMode(int page, const wchar_t* status);
    void LoadSkillOrders();
    bool m_synced, m_applyingReply;
    DWORD m_syncOwner, m_requestTime;
    int m_pending;
    BYTE m_requestedState;
    SroMacro::Profile m_pendingProfile;
    void SyncProfile();
    bool SendMacro(BYTE op,BYTE feature,const void* data,unsigned size);
    void ApplyReply(CMsgStreamBuffer& msg);
    void ApplySection(BYTE feature,SroMacro::Profile& profile);
    void SetServerState(int page,bool active);
    void RefreshActionControls();
    void RefreshSkillGrid();
    enum { CATALOG_SIZE = 40, ATTACK_ORDER = 0, BUFF_ORDER, ORDER_COUNT };
    DWORD m_catalog[CATALOG_SIZE];
    DWORD m_order[ORDER_COUNT][ORDER_SIZE];
    DWORD m_savedOrder[ORDER_COUNT][ORDER_SIZE];
    void StartMacro(int page);
    void SetMacroStatus(int page, const wchar_t* text, bool notify = false);
    void RefreshMenuIcons();
    void RefreshPotionIcons();
    DWORD m_characterItems[AUTO_POTION_COUNT+1];
    bool m_vigorPage;
    DWORD m_petItems[PET_OPTION_COUNT];
    void LoadPotionRows();
    void RefreshPotionPage();
    CNIFSliderCtrl* m_thresholdSliders[2];
    bool m_petPotionPage;
    DWORD m_gridOwner;
    LWString m_gridOwnerName;
    int m_catalogPage;
    bool m_buffCatalog;
    bool m_gridReady;
    enum HuntOption { BERSERK, REVIVE, RETURN_TIME, REPAIR, RETURN_FULL, RETURN_POTION, PICKUP, ENERGY, OPTION_COUNT };
    enum { MODE_COUNT = RETURN_FULL, MODE_OFF = 0, MODE_ALTERNATIVE = 2 };
    struct SHuntSettings
    {
        DWORD range;
        DWORD option[OPTION_COUNT];
    };
    void LoadHuntSettings();

    void ApplyHuntSettings();
    SHuntSettings ReadHuntControls() const;
    void CloseHuntLists();
    SHuntSettings m_savedHunt;
    SHuntSettings m_activeHunt;
    DWORD m_huntOwner;
    LWString m_huntOwnerName;
    CNIFComboBox* m_huntModes[MODE_COUNT];
    CNIFCheckBox* m_huntOptions[OPTION_COUNT];
    bool HuntEnabled(HuntOption option) const;
    bool TryEnergyOfLife(int slot);
    bool ReturnToTown(int slot);
    bool ProcessSupplies();
    bool ProcessPickup();
    bool SelectHuntTarget(const DWORD* skipped, unsigned skippedCount);
    void ProcessDeath();
    DWORD m_lastPickup;
    DWORD m_pickupTime;
    DWORD m_deathTime;
    DWORD m_repairTime;
    DWORD m_huntStartTime;
    struct Session
    {
        DWORD duration,selections,attacks,misses,routes,pickups,searchMs,walkMs,stamp;
        int state;
    } m_session;
    bool m_sessionPage;
    void AccountTime(int state);
    void RefreshSession();
    bool m_travel;
    DWORD m_tripOwner,m_tripAt;
    NavPlace m_tripGoal;
    HuntPolygon m_tripArea;
    CHuntNavigation m_tripNavigation;
    void EndTrip(const wchar_t* reason);
    void TickTrip();
    bool ReadAreaDraft(NamedHuntArea& area);
    void PreviewArea(const NamedHuntArea& area,const HuntPolygon& shape);
    DWORD m_huntSwitchTime;
    bool CanSwitchHunt();
    void RequestStop(int page);
    DWORD m_energyAttemptTime;
    bool m_energyAttempted;
    bool m_reviveSent;
    bool m_berserkSent;
    bool m_repairSent;
    bool m_hadHP;
    bool m_hadMP;
    void StopMacro(const wchar_t* pszStatus);

    enum { ATTACK_SLOT_COUNT = 4 };

    struct SPotionControls
    {
        CNIFStatic* pName;
        CNIFCheckBox* pEnabled;
        CNIFSpinButtonCtrl* pThreshold;
    };

    SPotionControls m_aPotion[AUTO_POTION_COUNT];
    CNIFStatic* m_pThresholdTitle;
    CNIFStatic* m_pDescription;
    CNIFStatic* m_pStatus;
    CNIFButton* m_pApply;
    CNIFStatic* m_pSkillTitle;
    CNIFSpinButtonCtrl* m_apAttackSlot[ATTACK_SLOT_COUNT];
    CNIFStatic* m_pRangeTitle;
    CNIFComboBox* m_pRange;
    enum { SWEEP, COMPACT, WAIT_HERE, SEARCH_COUNT };
    struct HuntPoint { WORD region; float x,z; };
    struct HuntPreferences
    {
        int filter, search, chase, pickup;
        HuntRules rules;
        HuntPoint point;
        HuntPolygon polygon;
        bool usePolygon;
    };
    HuntRules m_ruleDraft;
    HuntHits m_hits;
    int m_classCursor[HuntRules::CLASSES];
    bool m_targetPage;
    int m_editClass;
    DWORD m_editOrder[ORDER_SIZE];
    enum { NEAR_LIMIT=64 };
    DWORD m_nearIds[NEAR_LIMIT];
    int m_ruleSlots[HuntRules::LIMIT];
    unsigned m_nearCount,m_ruleCount;
    bool CreateRules(int x,int y);
    void UpdateRules(bool nearby);
    void ReadRules(HuntRules& rules);
    DWORD* EditOrder();
    bool UnderAttack() const;
    HuntPolygon m_draftPolygon;
    bool m_usePolygon;
    void RefreshMapMode();
    HuntPoint m_draftPoint;
    CNIFComboBox* m_chase;
    CNIFComboBox* m_areaList;
    CNIFEdit* m_areaName;
    int m_areaSlots[HUNT_AREA_LIMIT];
    int m_areaCount, m_areaConfirm;
    DWORD m_areaConfirmAt;
    NamedHuntArea m_areaConfirmData;
    void RefreshAreaList(int selected);
    void ReleaseAreaFocus();
    bool m_mapPage;
    CNIFComboBox* m_filter;
    CNIFComboBox* m_search;
    HuntPreferences m_preferences, m_pendingPreferences, m_activePreferences;
    void EncodePreferences(const HuntPreferences& prefs,void* buffer) const;
    void ReceiveSetting(BYTE op,BYTE key,bool ok,CMsgStreamBuffer& msg);
    void ImportSettings();
    CNIFButton* m_pStart;
    CNIFButton* m_pStop;
    int m_nPage;
    bool m_buffEnabled;
    bool m_huntEnabled;
    int m_nNextSkill[ORDER_COUNT];
    DWORD m_dwOwner;
    WORD m_wHuntingRegion;
    D3DXVECTOR3 m_vHuntingCenter;
    NavPlace m_huntCenterPlace;
    CHuntNavigation m_huntNavigation;
    wchar_t m_huntHistory[3][128];
    DWORD m_historyAt[3];
    unsigned m_outside, m_filtered, m_skippedCount;
    void ShowSearchStatus();
    DWORD m_huntSelection;
    float m_fHuntingRange;
    bool m_bReady;
    bool m_hasLayout;
    bool m_showMenu;
    RECT m_menuRoot;
    RECT m_settingsRoot;
    void SetLayoutSize(const RECT& root);
};

extern SGWndRuntimeClass g_CNIFMacroWndRuntimeClass;
