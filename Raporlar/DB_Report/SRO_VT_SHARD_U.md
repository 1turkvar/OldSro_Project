# SRO_VT_SHARD · Tablo incelemesi
[Ana rapor](README.md) · Öncelik ve tarama sınırları ana raporda. Satırlar SQL tanımına göredir.

<a id="o1805822091"></a>
### `CT.Audit` · İzle
39 satır · 16 KiB · 7 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1805822091 · son DDL 2026-12-13

İndeksler — `PK__Audit__3214EC27D79CE457` (ID) UQ O/Y 4/39

Yerel statik çağıran / başvuran (1) — `CT.Run`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1629821464"></a>
### `CT.Convoy` · İzle
8 satır · 16 KiB · 4 sütun · PK RoundID,Side · 1 indeks · 1 FK · 2 CHECK · ID 1629821464 · son DDL 2026-12-13

İndeksler — `PK__Convoy__3EEA5B23F9B1974B` (RoundID, Side) UQ O/Y 1835/31

Yerel statik çağıran / başvuran (1) — `CT.Run`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1533821122"></a>
### `CT.Investment` · İzle
2 satır · 32 KiB · 6 sütun · PK ItemID · 2 indeks · 1 FK · 2 CHECK · ID 1533821122 · son DDL 2026-12-13

İndeksler — `PK__Investme__727E83EBBA41A82B` (ItemID) UQ O/Y 10/2 / `IX_CTInvest` (RoundID, Side, CharID) O/Y 12/2

Yerel statik çağıran / başvuran (1) — `CT.Run`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1741821863"></a>
### `CT.Payout` · İzle
1 satır · 32 KiB · 9 sütun · PK ID · 2 indeks · 1 FK · 0 CHECK · ID 1741821863 · son DDL 2026-12-13

İndeksler — `PK__Payout__3214EC278A12597D` (ID) UQ O/Y 1767/10 / `UQ__Payout__6B4020E01705B692` (RoundID, Side, CharID) UQ O/Y 1/8

Yerel statik çağıran / başvuran (1) — `CT.Run`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1469820894"></a>
### `CT.Round` · İzle
5 satır · 16 KiB · 9 sütun · PK ID · 1 indeks · 0 FK · 1 CHECK · ID 1469820894 · son DDL 2026-12-13

İndeksler — `PK__Round__3214EC27B06710BE` (ID) UQ O/Y 3607/21

Yerel statik çağıran / başvuran (1) — `CT.Run`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1357820495"></a>
### `CT.Route` · İzle
12 satır · 16 KiB · 6 sütun · PK Side,StepNo · 1 indeks · 0 FK · 5 CHECK · ID 1357820495 · son DDL 2026-12-13

İndeksler — `PK__Route__8162151DBB6976F1` (Side, StepNo) UQ O/Y 1793/1

Yerel statik çağıran / başvuran (1) — `CT.Run`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1213819982"></a>
### `CT.Settings` · İzle
1 satır · 16 KiB · 7 sütun · PK ID · 1 indeks · 0 FK · 7 CHECK · ID 1213819982 · son DDL 2026-12-13

İndeksler — `PK__Settings__3214EC274D6E8567` (ID) UQ O/Y 1812/1

Yerel statik çağıran / başvuran (1) — `CT.Run`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1977058079"></a>
### `dbo._AccountJID` · İzle
1 satır · 48 KiB · 3 sütun · PK AccountID · 2 indeks · 0 FK · 0 CHECK · ID 1977058079 · son DDL 2006-04-07

İndeksler — `PK__AccountJID` (AccountID) UQ O/Y 0/2 / `IX__AccountJID` (JID) UQ O/Y 5/2

Yerel statik çağıran / başvuran (19) — `dbo.CompansateItemSellingPriceByRefItemID`, `dbo.Find_ItemChest`, `dbo.InitializeShardDB`, `dbo.TimItemChest_TNET`, `dbo._ADD_ITEM_EXTERN_CHEST`, `dbo._AddNewChar_THINH`, `dbo._AddNewUser`, `dbo._BuildAccountDataDup`, `dbo._GET_USER_GOLD`, `dbo._GetChestItem`, `dbo._GetChestItemBySerial`, `dbo._QueryStatics_GoldAmount`, `dbo._QueryStatics_UserGoldRanking`, `dbo._QueryUserCharByCharName`, `dbo._QueryUserCharByNickName`, `dbo._QueryUserCharByUserID`, `dbo._ReportGoldAmount`, `dbo._SMC_EDIT_USERGOLD`, `dbo._UPDATE_USER_N_CHAR_GOLD`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1993058136"></a>
### `dbo._AlliedClans` · P3
1 satır · 24 KiB · 12 sütun · PK ID · 1 indeks · 8 FK · 0 CHECK · ID 1993058136 · son DDL 2006-04-07

İndeksler — `PK__AlliedClans` (ID) UQ O/Y 84/2

Yerel statik çağıran / başvuran (4) — `dbo.InitializeShardDB`, `dbo._AllianceCreate`, `dbo._AllianceRemove`, `dbo._SiegeFortressStatusUpdateForWeb`

- **P3 FK-IX** — `FK__AlliedClans__Guild1` `Ally2` → `dbo._Guild` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK__AlliedClans__Guild2` `Ally3` → `dbo._Guild` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK__AlliedClans__Guild3` `Ally4` → `dbo._Guild` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK__AlliedClans__Guild4` `Ally5` → `dbo._Guild` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK__AlliedClans__Guild5` `Ally6` → `dbo._Guild` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK__AlliedClans__Guild6` `Ally7` → `dbo._Guild` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK__AlliedClans__Guild7` `Ally8` → `dbo._Guild` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK__AlliedClans__Guild` `Ally1` → `dbo._Guild` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o993959163"></a>
### `dbo._AssociationReputation` · İzle
4 satır · 40 KiB · 4 sütun · PK AssociationCodeName,AssociationTypeName · 2 indeks · 0 FK · 0 CHECK · ID 993959163 · son DDL 2011-01-17

İndeksler — `PK__AssociationReputation` (AssociationCodeName, AssociationTypeName) UQ O/Y 152/0 / `IX__AssociationReputation_AssociationCodeName` (AssociationCodeName) O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._UpdateAssociationReputation`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o769958365"></a>
### `dbo._BindingOptionWithItem` · P3
0 satır · 0 KiB · 8 sütun · PK nItemDBID,bOptType,nSlot · 1 indeks · 0 FK · 0 CHECK · ID 769958365 · son DDL 2011-01-17

İndeksler — `PK__BindingOptionWithItem` (nItemDBID, bOptType, nSlot) UQ O/Y 238/0

Yerel statik çağıran / başvuran (5) — `dbo._Bind_Option_Manager`, `dbo._STRG_ALLOC_ITEM_NoTX`, `dbo._STRG_DEL_ITEM_OPENMARKET_NoTX`, `dbo._STRG_RESTORE_SOLDITEM_EQUIP_NORMAL`, `dbo._STRG_RESTORE_SOLDITEM_ITEM_MAGIC`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1938522385"></a>
### `dbo._BlackNameList` · P2
7640 satır · 216 KiB · 1 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1938522385 · son DDL 2010-04-09

İndeksler — yok

- **P2 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1924618345"></a>
### `dbo._BlockedWhisperers` · P3
0 satır · 0 KiB · 2 sütun · PK — · 0 indeks · 1 FK · 0 CHECK · ID 1924618345 · son DDL 2010-04-13

İndeksler — yok

Yerel statik çağıran / başvuran (3) — `dbo._BlockedWhisperer_Add`, `dbo._BlockedWhisperer_Remove`, `dbo._DeleteCharPermanently_NoTX`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 FK-IX** — `FK___BlockedW__Owner__0D4FE554` `OwnerID` → `dbo._Char` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2009058193"></a>
### `dbo._Char` · İzle
2 satır · 80 KiB · 52 sütun · PK CharID · 3 indeks · 0 FK · 0 CHECK · ID 2009058193 · son DDL 2006-04-07

İndeksler — `PK__Char_1` (CharID) UQ O/Y 588/320 / `IX__Char` (CharName16) UQ O/Y 54/3 / `IX__Char_1` (NickName16) O/Y 0/4

Yerel statik çağıran / başvuran (110) — `ItemChest.DeliverPending`, `ItemChest.Gift`, `ItemChest.TakeLive`, `dbo.CompansateItemSellingPriceByRefItemID`, `dbo.Find_ItemChest`, `dbo.InitializeShardDB`, `dbo.ItemOnChar_TNET`, `dbo.TimItemChest_TNET`, `dbo.TimItemOnChar`, `dbo._ADD_ITEM_EXTERN`, `dbo._AddGPHistory`, `dbo._AddNewChar`, `dbo._AddNewChar_THINH`, `dbo._AddTimedJob`, `dbo._CalcCharWithdrawSkill_n_Mastery`, `dbo._ClearAllStaleCharacters`, `dbo._ClearInvalidCOS`, `dbo._ClearInvalidGuildMember`, `dbo._DeleteCharPermanently`, `dbo._DeleteCharPermanently_NoTX`, `dbo._DeleteCharTemporal`, `dbo._DeleteInventoryItem`, `dbo._EXCHANGE_ITEM_BY_COUPON`, `dbo._EditCharPK`, `dbo._EditCharStat`, `dbo._ExchangeTestClientData`, `dbo._FillTestClientData`, `dbo._FindDuplicatedItemID`, `dbo._ForceDeleteCharacter`, `dbo._Friend_Add`, `dbo._GETJID_BY_CHARNAME`, `dbo._GetAvatarInventoryItem`, `dbo._GetCharIDByName`, `dbo._GetCharTrainingCamp`, `dbo._GetChestItem`, `dbo._GetEngagedCOSID`, `dbo._GetInventoryItem`, `dbo._GetInventoryItemBySerial`, `dbo._GetItemList`, `dbo._GetLatestRegionID`, `dbo._GoriExchange`, `dbo._GoriStack`, `dbo._Guild_DelMember_NoTX`, `dbo._Guild_DeleteGuild_NoTX`, `dbo._Guild_FnAddMember`, `dbo._Guild_Is_Master_Candidators`, `dbo._Guild_Master_Election_Available`, `dbo._InitCharStat`, `dbo._InitializeCharSkill_Invest_n_Withdraw`, `dbo._InsertDummySlotForExtention`, `dbo._InsertEndQuestinCharByName`, `dbo._InsertQuestinCharByName`, `dbo._MakeResurrectAbuserList`, `dbo._Memo_Add`, `dbo._ModifyCharPos`, `dbo._OpenMarket_Insert`, `dbo._OpenMarket_Purchase`, `dbo._QueryCharName`, `dbo._QueryStatics_CharLastLogout`, `dbo._QueryStatics_GoldAmount`, `dbo._QueryStatics_GoldAmount_Level`, `dbo._QueryStatics_LevelDistribution`, `dbo._QueryStatics_UserGoldRanking`, `dbo._QueryUserCharByCharName`, `dbo._QueryUserCharByNickName`, `dbo._QueryUserCharByUserID`, `dbo._RefreshGuildMemberLevel`, `dbo._RemoveAllInvalidData`, `dbo._RemoveQuestByCharName`, `dbo._RenameCharName`, `dbo._ReportCharLastLogout`, `dbo._ReportCharLevel`, `dbo._ReportDailyLog_Level`, `dbo._ReportGoldAmount`, `dbo._ResetCharPos`, `dbo._ResetQuestByCharName`, `dbo._RestoreCharNameTable`, `dbo._RestoreCharNameTable_Faster`, `dbo._ReviveChar`, `dbo._Reward_3Job_Related_Item`, `dbo._RptGuildMemberLv`, `dbo._SMC_DEL_TRAINING_CAMP_MEMBER`, `dbo._SMC_EDIT_GUILDNICK`, `dbo._SMC_EDIT_TRAINING_CAMP_MEMBER`, `dbo._SMC_EDIT_TRIJOB`, `dbo._SMC_EDIT_TRIJOBNICK`, `dbo._SMC_UPDATE_COLLECTION_BOOK`, `dbo._STRG_ADD_PACKAGEITEM_CORE`, `dbo._STRG_DEL_ITEM`, `dbo._STRG_MOVEITEM_P2P`, `dbo._STRG_MOVEITEM_PC_PET`, `dbo._STRG_MOVEITEM_PET_PC`, `dbo._STRG_RESTORE_SOLDITEM_ALCHEMYSTONE`, `dbo._STRG_RESTORE_SOLDITEM_EQUIP_NORMAL`, `dbo._STRG_RESTORE_SOLDITEM_EXPENDABLE`, `dbo._STRG_RESTORE_SOLDITEM_ITEM_MAGIC`, `dbo._SetExpOffsetRatio`, `dbo._SiegeFortressEngageBlessBuff`, `dbo._SiegeFortressEntryDungeon`, `dbo._SiegeFortressHireNPC`, `dbo._SiegeFortressRequestSiege`, `dbo._SiegeFortressTaxCollect`, `dbo._TrainingCamp_FnAddMember`, `dbo._UPDATE_CHAR_GOLD_FOR_GUILDCHEST`, `dbo._UPDATE_COST`, `dbo._UPDATE_GUILD_N_CHAR_GOLD`, `dbo._UPDATE_USER_N_CHAR_GOLD`, `dbo._UpdateTriangleJobWeekly`, `dbo._UpdateTrijobRanking4Web`, `dbo.haipao`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o758150342"></a>
### `dbo._CharCollectionBook` · P3
0 satır · 0 KiB · 4 sütun · PK CharID,ThemeID,SlotIndex · 1 indeks · 0 FK · 0 CHECK · ID 758150342 · son DDL 2011-07-08

İndeksler — `PK__CharCollectionBook` (CharID, ThemeID, SlotIndex) UQ O/Y 62/0

Yerel statik çağıran / başvuran (2) — `dbo._AddCollectionBook_Item`, `dbo._SMC_UPDATE_COLLECTION_BOOK`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1275151588"></a>
### `dbo._CharCOS` · İzle
1 satır · 72 KiB · 13 sütun · PK ID · 3 indeks · 1 FK · 0 CHECK · ID 1275151588 · son DDL 2006-04-20

İndeksler — `PK__CharCOS` (ID) UQ O/Y 63/1 / `IX__CharCOS` (OwnerCharID) O/Y 1/1 / `IX__CharCOS_1` (CharName) O/Y 0/1

Yerel statik çağıran / başvuran (16) — `dbo.InitializeShardDB`, `dbo._ActivateCharCOS`, `dbo._AddNewCOS`, `dbo._AddTimedJobForPet`, `dbo._COS_Naming`, `dbo._COS_Naming_TNET`, `dbo._ChangeCOSState`, `dbo._ClearCOSInvItems`, `dbo._ClearInvalidCOS`, `dbo._DeleteCharCOS_NoTX`, `dbo._Reward_3Job_Related_Item`, `dbo._STRG_ADD_PACKAGEITEM_CORE`, `dbo._STRG_DEL_ITEM`, `dbo._STRG_MOVEITEM_PC_PET`, `dbo._STRG_MOVEITEM_PET_PC`, `dbo._UPDATE_COST`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o897958821"></a>
### `dbo._CharInstanceWorldData` · P3
0 satır · 0 KiB · 12 sütun · PK CharID,WorldID · 1 indeks · 0 FK · 0 CHECK · ID 897958821 · son DDL 2011-01-17

İndeksler — `PK__CharInstanceWorldData` (CharID, WorldID) UQ O/Y 112/0

Yerel statik çağıran / başvuran (4) — `dbo._CharInstanceWorldDataMarkUpLastWorld`, `dbo._CharInstanceWorldDataUpdate`, `dbo._GameWorldInitialize`, `dbo._GameWorldInstanceLeave`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o2041058307"></a>
### `dbo._CharNameList` · İzle
1 satır · 16 KiB · 2 sütun · PK CharName16,CharID · 1 indeks · 0 FK · 0 CHECK · ID 2041058307 · son DDL 2006-04-07

İndeksler — `PK__CharNameList` (CharName16, CharID) UQ O/Y 4/1

Yerel statik çağıran / başvuran (8) — `dbo.InitializeShardDB`, `dbo._AddNewChar`, `dbo._AddNewChar_THINH`, `dbo._BlockedWhisperer_Add`, `dbo._CanAssignThisNickName`, `dbo._ClearAllStaleCharacters`, `dbo._IsExistingCharName`, `dbo._ReportDailyLog_Connection`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1688445139"></a>
### `dbo._CharNickNameList` · İzle
1 satır · 32 KiB · 2 sütun · PK NickName16,CharID · 2 indeks · 0 FK · 0 CHECK · ID 1688445139 · son DDL 2007-06-25

İndeksler — `PK__CharNickNameList` (NickName16, CharID) UQ O/Y 5/1 / `IX_CharNickNameList` (CharID) O/Y 4/1

Yerel statik çağıran / başvuran (6) — `dbo._AssignNickName`, `dbo._CanAssignThisNickName`, `dbo._IsExistingCharName`, `dbo._QueryUserCharByNickName`, `dbo._SMC_EDIT_TRIJOBNICK`, `dbo._UpdateTrijobRanking4Web`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o2057058364"></a>
### `dbo._CharQuest` · İzle
8 satır · 16 KiB · 8 sütun · PK CharID,QuestID · 1 indeks · 0 FK · 0 CHECK · ID 2057058364 · son DDL 2006-04-07

İndeksler — `PK__CharQuest` (CharID, QuestID) UQ O/Y 88/33

Yerel statik çağıran / başvuran (10) — `dbo.InitializeShardDB`, `dbo._AddNewChar`, `dbo._AddNewChar_THINH`, `dbo._ClearAllStaleCharacters`, `dbo._DeleteCharPermanently_NoTX`, `dbo._InsertEndQuestinCharByName`, `dbo._InsertQuestinCharByName`, `dbo._RemoveQuestByCharName`, `dbo._ResetQuestByCharName`, `dbo._quest_manage`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o2073058421"></a>
### `dbo._CharSkill` · İzle
16 satır · 16 KiB · 3 sütun · PK CharID,SkillID · 1 indeks · 1 FK · 0 CHECK · ID 2073058421 · son DDL 2006-04-07

İndeksler — `PK__CharSkill` (CharID, SkillID) UQ O/Y 84/49

Yerel statik çağıran / başvuran (8) — `dbo.InitializeShardDB`, `dbo._AddNewChar`, `dbo._AddNewChar_THINH`, `dbo._CalcInvestedSP_Skill_n_Mastery`, `dbo._ClearAllStaleCharacters`, `dbo._DeleteCharPermanently_NoTX`, `dbo._InitializeCharSkill_Invest_n_Withdraw`, `dbo._skill_manage`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o2089058478"></a>
### `dbo._CharSkillMastery` · İzle
6 satır · 16 KiB · 3 sütun · PK CharID,MasteryID · 1 indeks · 1 FK · 0 CHECK · ID 2089058478 · son DDL 2006-04-07

İndeksler — `PK__CharSkillMastery` (CharID, MasteryID) UQ O/Y 90/28

Yerel statik çağıran / başvuran (9) — `dbo.InitializeShardDB`, `dbo._AddNewChar`, `dbo._AddNewChar_THINH`, `dbo._CalcInvestedSP_Skill_n_Mastery`, `dbo._ClearAllStaleCharacters`, `dbo._DeleteCharPermanently_NoTX`, `dbo._InitCharStat`, `dbo._InitializeCharSkill_Invest_n_Withdraw`, `dbo._skill_manage`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1288443714"></a>
### `dbo._CharTrijob` · P2
1 satır · 24 KiB · 6 sütun · PK CharID · 1 indeks · 1 FK · 0 CHECK · ID 1288443714 · son DDL 2007-06-25

İndeksler — `PK__CharTrijob` (CharID) UQ O/Y 89/5

Yerel statik çağıran / başvuran (6) — `CT.Run`, `dbo._AddNewChar`, `dbo._AddNewChar_THINH`, `dbo._DeleteCharPermanently_NoTX`, `dbo._SMC_EDIT_TRIJOB`, `dbo._UpdateTriangleJobWeekly`

- **P2 KISIT** — `FK__CharTrijob__Char` güvenilir işaretli değil. İhlalleri say, temiz kopyada yeniden doğrula.

<a id="o1812617946"></a>
### `dbo._CharTrijobSafeTrade` · P3
0 satır · 0 KiB · 4 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 1812617946 · son DDL 2010-04-13

İndeksler — `IX__CharTrijobSafeTrade` (CharID) UQ O/Y 1/0

Yerel statik çağıran / başvuran (2) — `dbo._DeleteCharTrijobSafeTradeData`, `dbo._InsertCharTrijobSafeTradeData`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o2105058535"></a>
### `dbo._Chest` · İzle
240 satır · 32 KiB · 3 sütun · PK UserJID,Slot · 2 indeks · 2 FK · 0 CHECK · ID 2105058535 · son DDL 2006-04-07

İndeksler — `PK__Chest` (UserJID, Slot) UQ O/Y 2/1 / `IX__Chest` (ItemID) O/Y 5/1

Yerel statik çağıran / başvuran (21) — `dbo.CompansateItemSellingPriceByRefItemID`, `dbo.DeleteDuplicatedItem`, `dbo.Find_ItemChest`, `dbo.InitializeShardDB`, `dbo.TimItemChest_TNET`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST`, `dbo._AddNewUser`, `dbo._DelExpiredRentItemInStorage`, `dbo._DeleteChestItem`, `dbo._ExpandChestSlot`, `dbo._FN_ADD_INITIAL_EQUIP`, `dbo._FindDuplicatedItemID`, `dbo._GetChestItem`, `dbo._GetChestItemBySerial`, `dbo._InsertToChestInfo`, `dbo._SEEK_N_DESTROY_ITEM`, `dbo._STRG_MERGE_ITEM`, `dbo._STRG_MOVEITEM_NEW`, `dbo._STRG_MOVE_ITEM`, `dbo._STRG_SWAP_ITEM`, `dbo.haipao`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1859134014"></a>
### `dbo._ChestInfo` · P3
1 satır · 16 KiB · 2 sütun · PK — · 0 indeks · 1 FK · 0 CHECK · ID 1859134014 · son DDL 2009-04-27

İndeksler — yok

Yerel statik çağıran / başvuran (3) — `dbo._ADD_ITEM_EXTERN_CHEST_FAST`, `dbo._AddNewUser`, `dbo._InsertToChestInfo`

- **P3 FK-IX** — `FK__ChestInfo__AccountJID` `JID` → `dbo._AccountJID` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o743673697"></a>
### `dbo._ClientConfig` · P1
56 satır · 16 KiB · 5 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 743673697 · son DDL 2006-08-21

İndeksler — `IX__ClientConfig` (CharID) O/Y 151/64

Yerel statik çağıran / başvuran (3) — `dbo.InitializeShardDB`, `dbo._AddNewClientConfig`, `dbo._RemoveClientConfig`

- **P1 YUVA** — ConfigType 1 için 51 satır var. 51–120 aralığı boş. Ana rapordaki geçişi uygula.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2121058592"></a>
### `dbo._DeletedChar` · P3
0 satır · 0 KiB · 3 sütun · PK CharID · 2 indeks · 0 FK · 0 CHECK · ID 2121058592 · son DDL 2006-04-07

İndeksler — `PK__DeletedChar` (CharID) UQ O/Y 38/0 / `IX__DeletedChar` (UserJID) O/Y ?/?

Yerel statik çağıran / başvuran (7) — `dbo.InitializeShardDB`, `dbo._ClearAllStaleCharacters`, `dbo._DeleteCharPermanently`, `dbo._DeleteCharPermanently_NoTX`, `dbo._DeleteCharTemporal`, `dbo._RemoveAllInvalidData`, `dbo._ReviveChar`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o989819184"></a>
### `dbo._ExchangeItem_Payment_Data` · P3
0 satır · 0 KiB · 21 sütun · PK CharID,Slot · 1 indeks · 0 FK · 0 CHECK · ID 989819184 · son DDL 2026-12-13

İndeksler — `PK__ExchangeItem_Payment_Data` (CharID, Slot) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._EXCHANGE_ITEM_BY_COUPON`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o2137058649"></a>
### `dbo._ExploitLog` · P3
0 satır · 0 KiB · 5 sütun · PK ID,CharID · 1 indeks · 0 FK · 0 CHECK · ID 2137058649 · son DDL 2006-04-07

İndeksler — `PK__ExploitLog` (ID, CharID) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1166939529"></a>
### `dbo._FlagWorld_EventParticipants` · P3
0 satır · 0 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1166939529 · son DDL 2008-11-10

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._AddFlagEventParticipant`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o841158142"></a>
### `dbo._FleaMarketNetwork` · P3
0 satır · 0 KiB · 8 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 841158142 · son DDL 2007-10-11

İndeksler — `CIX__FleaMarketNetwork` (CharID, Slot) O/Y 1/0

Yerel statik çağıran / başvuran (5) — `dbo._FleaMarketNetworkDeleteCharAll`, `dbo._FleaMarketNetworkDeleteOne`, `dbo._FleaMarketNetworkInsert`, `dbo._FleaMarketNetworkUpdateCash`, `dbo._FleaMarketNetworkUpdateState`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o5575058"></a>
### `dbo._Friend` · P3
0 satır · 0 KiB · 4 sütun · PK — · 1 indeks · 2 FK · 0 CHECK · ID 5575058 · son DDL 2006-04-07

İndeksler — `IX__Friend` (CharID) O/Y 42/0

Yerel statik çağıran / başvuran (5) — `dbo.InitializeShardDB`, `dbo._CheckFriendValidity`, `dbo._DeleteCharPermanently_NoTX`, `dbo._Friend_Add`, `dbo._Friend_Remove`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 FK-IX** — `FK__Friend__Char1` `FriendCharID` → `dbo._Char` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1117819640"></a>
### `dbo._GoriPayment` · İzle
21 satır · 16 KiB · 9 sütun · PK PaymentID · 1 indeks · 0 FK · 0 CHECK · ID 1117819640 · son DDL 2026-12-13

İndeksler — `PK___GoriPay__9B556A586505BAB7` (PaymentID) UQ O/Y 3/33

Yerel statik çağıran / başvuran (2) — `dbo._GoriExchange`, `dbo._GoriStack`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1021819298"></a>
### `dbo._GoriReward` · İzle
22 satır · 32 KiB · 4 sütun · PK CouponID,Position · 2 indeks · 0 FK · 2 CHECK · ID 1021819298 · son DDL 2026-12-13

İndeksler — `PK___GoriRew__BDE244511399F5BC` (CouponID, Position) UQ O/Y 58/2 / `UQ___GoriRew__B06FF0820A0D97DA` (CouponID, RewardID) UQ O/Y 31/2

Yerel statik çağıran / başvuran (1) — `dbo._GoriChoices`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o694150114"></a>
### `dbo._GPHistory` · P3
0 satır · 0 KiB · 6 sütun · PK ID · 3 indeks · 0 FK · 0 CHECK · ID 694150114 · son DDL 2011-07-08

İndeksler — `PK___GPHistory__2A54081B` (ID) UQ O/Y ?/? / `IX_GPHistory_GuildID` (GuildID) O/Y ?/? / `IX_GPHistory_UsedTime` (UsedTime) O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._AddGPHistory`, `dbo._DeleteGPHistory`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o21575115"></a>
### `dbo._Guild` · P3
1 satır · 48 KiB · 13 sütun · PK ID · 2 indeks · 1 FK · 0 CHECK · ID 21575115 · son DDL 2022-04-24

İndeksler — `PK__Guild` (ID) UQ O/Y 84/1 / `IX__Guild` (Name) UQ O/Y 0/1

Yerel statik çağıran / başvuran (30) — `dbo.CompansateItemSellingPriceByRefItemID`, `dbo.InitializeShardDB`, `dbo._AddGPHistory`, `dbo._AllianceCreate`, `dbo._AllianceRemove`, `dbo._ClearAllStaleCharacters`, `dbo._DeleteCharPermanently_NoTX`, `dbo._DeleteGPHistory`, `dbo._EditGuildStat`, `dbo._GETGUILDID_BY_GUILDNAME`, `dbo._GET_GUILD_GOLD`, `dbo._GetGuildChestItem`, `dbo._GuildWar_EndOfWar`, `dbo._Guild_AddMember`, `dbo._Guild_Create`, `dbo._Guild_DelMember_NoTX`, `dbo._Guild_DeleteGuild_NoTX`, `dbo._Guild_IsExistingGuildName`, `dbo._QueryStatics_Guild`, `dbo._RemoveAllInvalidData`, `dbo._RenameGuildName`, `dbo._RptGuildMemberLv`, `dbo._SMC_EDIT_GUILDGOLD`, `dbo._SMC_EDIT_GUILDNICK`, `dbo._SiegeFortressEngageBlessBuff`, `dbo._SiegeFortressEntryDungeon`, `dbo._SiegeFortressHireNPC`, `dbo._SiegeFortressStatusUpdateForWeb`, `dbo._UPDATE_COST`, `dbo._UPDATE_GUILD_N_CHAR_GOLD`

- **P3 FK-IX** — `FK__Guild__AlliedClans` `Alliance` → `dbo._AlliedClans` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o121767491"></a>
### `dbo._GuildChest` · P2
0 satır · 0 KiB · 3 sütun · PK GuildID,Slot · 1 indeks · 1 FK · 0 CHECK · ID 121767491 · son DDL 2006-11-15

İndeksler — `PK__GuildChest` (GuildID, Slot) UQ O/Y 1/0

Yerel statik çağıran / başvuran (13) — `dbo.CompansateItemSellingPriceByRefItemID`, `dbo.DeleteDuplicatedItem`, `dbo.InitializeShardDB`, `dbo._DelExpiredRentItemInStorage`, `dbo._FindDuplicatedItemID`, `dbo._GetGuildChestItem`, `dbo._Guild_CreateChest_NoTX`, `dbo._Guild_DeleteChest_NoTX`, `dbo._SEEK_N_DESTROY_ITEM`, `dbo._STRG_MERGE_ITEM`, `dbo._STRG_MOVEITEM_NEW`, `dbo._STRG_MOVE_ITEM`, `dbo._STRG_SWAP_ITEM`

- **P2 KISIT** — `FK__GuildChest_Guild` güvenilir işaretli değil. İhlalleri say, temiz kopyada yeniden doğrula.
- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o37575172"></a>
### `dbo._GuildMember` · P3
0 satır · 0 KiB · 14 sütun · PK GuildID,CharID · 2 indeks · 2 FK · 0 CHECK · ID 37575172 · son DDL 2006-04-07

İndeksler — `PK__GuildMember` (GuildID, CharID) UQ O/Y 1/0 / `IX_CharID_GuildMember` (CharID) O/Y 1/0

Yerel statik çağıran / başvuran (19) — `dbo.InitializeShardDB`, `dbo._ClearAllStaleCharacters`, `dbo._ClearInvalidGuildMember`, `dbo._EditCharStat`, `dbo._ForceDeleteCharacter`, `dbo._GuildWar_AccountCombatResult`, `dbo._Guild_Create`, `dbo._Guild_DelMember_NoTX`, `dbo._Guild_Delegate_Master`, `dbo._Guild_DeleteGuild_NoTX`, `dbo._Guild_FnAddMember`, `dbo._Guild_RefreshMemberStatus`, `dbo._Guild_ResetSiegeAuthority`, `dbo._QueryStatics_Guild`, `dbo._RefreshGuildMemberLevel`, `dbo._RptGuildMemberLv`, `dbo._SMC_EDIT_GUILDNICK`, `dbo._SiegeFortressStatusUpdateForWeb`, `dbo._UPDATE_COST`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o53575229"></a>
### `dbo._GuildWar` · P3
0 satır · 0 KiB · 11 sütun · PK ID · 1 indeks · 2 FK · 0 CHECK · ID 53575229 · son DDL 2006-04-07

İndeksler — `PK__GuildWar` (ID) UQ O/Y 76/0

Yerel statik çağıran / başvuran (5) — `dbo.InitializeShardDB`, `dbo._GuildWar_AccountCombatResult`, `dbo._GuildWar_Begin`, `dbo._GuildWar_EndOfWar`, `dbo._RemoveAllInvalidData`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 FK-IX** — `FK__GuildWar__Guild1` `Guild2` → `dbo._Guild` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK__GuildWar__Guild` `Guild1` → `dbo._Guild` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o69575286"></a>
### `dbo._InvCOS` · P3
0 satır · 0 KiB · 3 sütun · PK COSID,Slot · 2 indeks · 2 FK · 0 CHECK · ID 69575286 · son DDL 2006-04-07

İndeksler — `PK__InvCOS` (COSID, Slot) UQ O/Y 1/0 / `IX__InvCOS` (ItemID) O/Y 1/0

Yerel statik çağıran / başvuran (23) — `dbo.CompansateItemSellingPriceByRefItemID`, `dbo.DeleteDuplicatedItem`, `dbo.InitializeShardDB`, `dbo._AddNewCOS`, `dbo._ClearCOSInvItems`, `dbo._DelExpiredRentItemInStorage`, `dbo._FIND_FIRST_EMPTY_SLOTINDEX_INVENTORY_COS`, `dbo._FindDuplicatedItemID`, `dbo._Reward_3Job_Related_Item`, `dbo._SEEK_N_DESTROY_ITEM`, `dbo._STRG_ADD_ALCHEMYSTONE_NoTX`, `dbo._STRG_ADD_EQUIP_NORMAL_NoTX`, `dbo._STRG_ADD_EXPENDABLE_NoTX`, `dbo._STRG_ADD_ITEM_MAGIC_NoTX`, `dbo._STRG_ADD_PACKAGEITEM_CORE`, `dbo._STRG_ADD_SPECIALTY_NoTX`, `dbo._STRG_DEL_ITEM_NoTX`, `dbo._STRG_MERGE_ITEM`, `dbo._STRG_MOVEITEM_NEW`, `dbo._STRG_MOVEITEM_PC_PET`, `dbo._STRG_MOVEITEM_PET_PC`, `dbo._STRG_MOVE_ITEM`, `dbo._STRG_SWAP_ITEM`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o85575343"></a>
### `dbo._Inventory` · İzle
109 satır · 32 KiB · 3 sütun · PK CharID,Slot · 2 indeks · 2 FK · 0 CHECK · ID 85575343 · son DDL 2006-04-07

İndeksler — `PK_Inventory` (CharID, Slot) UQ O/Y 692/131 / `IX__Inventory` (ItemID) O/Y 190/131

Yerel statik çağıran / başvuran (49) — `CT.Run`, `ItemChest.DeliverPending`, `ItemChest.TakeLive`, `dbo.CompansateItemSellingPriceByRefItemID`, `dbo.DeleteDuplicatedItem`, `dbo.InitializeShardDB`, `dbo.ItemOnChar_TNET`, `dbo.TimItemOnChar`, `dbo._ADD_ITEM_EXTERN`, `dbo._AddNewChar`, `dbo._AddNewChar_THINH`, `dbo._ClearAllStaleCharacters`, `dbo._DelExpiredRentItemInStorage`, `dbo._DeleteCharPermanently_NoTX`, `dbo._EXCHANGE_ITEM_BY_COUPON`, `dbo._FIND_FIRST_EMPTY_SLOTINDEX_INVENTORY`, `dbo._FN_ADD_INITIAL_EQUIP`, `dbo._FindDuplicatedItemID`, `dbo._GetInventoryItem`, `dbo._GetInventoryItemBySerial`, `dbo._GetInventoryItem_sk`, `dbo._GetItemList`, `dbo._GoriExchange`, `dbo._GoriStack`, `dbo._InsertDummySlotForExtention`, `dbo._OpenMarket_Cancle`, `dbo._OpenMarket_Insert`, `dbo._OpenMarket_Purchase`, `dbo._Reward_3Job_Related_Item`, `dbo._SEEK_N_DESTROY_ITEM`, `dbo._STRG_ADD_ALCHEMYSTONE_NoTX`, `dbo._STRG_ADD_EQUIP_NORMAL_NoTX`, `dbo._STRG_ADD_EXPENDABLE_NoTX`, `dbo._STRG_ADD_ITEM_MAGIC_NoTX`, `dbo._STRG_ADD_LINKED_STORAGE`, `dbo._STRG_ADD_PACKAGEITEM_CORE`, `dbo._STRG_DEL_ITEM_NoTX`, `dbo._STRG_MERGE_ITEM`, `dbo._STRG_MOVEITEM_NEW`, `dbo._STRG_MOVEITEM_P2P`, `dbo._STRG_MOVEITEM_PC_PET`, `dbo._STRG_MOVEITEM_PET_PC`, `dbo._STRG_MOVE_ITEM`, `dbo._STRG_MUTATE_ITEM`, `dbo._STRG_SPLIT_ITEM`, `dbo._STRG_SPLIT_ITEM_BETWEEN_STORAGE`, `dbo._STRG_SWAP_ITEM`, `nhatnh.NHAT_TEST`, `nhatnh.SP_Test`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o2007834365"></a>
### `dbo._InventoryForAvatar` · İzle
5 satır · 32 KiB · 3 sütun · PK CharID,Slot · 2 indeks · 2 FK · 0 CHECK · ID 2007834365 · son DDL 2008-04-29

İndeksler — `PK__InventoryForAvatar` (CharID, Slot) UQ O/Y 270/7 / `IX__InventoryForAvatar` (ItemID) O/Y 31/7

Yerel statik çağıran / başvuran (7) — `dbo._AddNewChar`, `dbo._DelExpiredRentItemInStorage`, `dbo._DeleteCharPermanently_NoTX`, `dbo._GetAvatarInventoryItem`, `dbo._SEEK_N_DESTROY_ITEM`, `dbo._STRG_MOVEITEM_NEW`, `dbo._STRG_MOVE_ITEM`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o486149373"></a>
### `dbo._InventoryForLinkedStorage` · P3
0 satır · 0 KiB · 3 sütun · PK LinkedItemID,Slot · 1 indeks · 1 FK · 0 CHECK · ID 486149373 · son DDL 2011-03-29

İndeksler — `PK__InventoryForLinkedStorage` (LinkedItemID, Slot) UQ O/Y 1/0

Yerel statik çağıran / başvuran (5) — `dbo._STRG_ADD_LINKED_STORAGE`, `dbo._STRG_DEL_ITEM_NoTX`, `dbo._STRG_DEL_ITEM_OPENMARKET_NoTX`, `dbo._STRG_MOVE_ITEM`, `dbo._STRG_SPLIT_ITEM_BETWEEN_STORAGE`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 FK-IX** — `FK__InventoryForLinkedStorage__Items` `ItemID` → `dbo._Items` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o101575400"></a>
### `dbo._ItemPool` · İzle
33 satır · 32 KiB · 2 sütun · PK ItemID · 2 indeks · 1 FK · 0 CHECK · ID 101575400 · son DDL 2006-04-07

İndeksler — `IX__ItemPool` (InUse) O/Y 78/151 / `PK__ItemPool` (ItemID) UQ O/Y 151/151

Yerel statik çağıran / başvuran (12) — `dbo.DeleteDuplicatedItem`, `dbo.InitializeShardDB`, `dbo._ClearAllStaleCharacters`, `dbo._ClearCOSInvItems`, `dbo._DelExpiredRentItemInStorage`, `dbo._DeleteCharPermanently_NoTX`, `dbo._SEEK_N_DESTROY_ITEM`, `dbo._STRG_ADD_PACKAGEITEM_CORE`, `dbo._STRG_ALLOC_ITEM_NoTX`, `dbo._STRG_DEL_ITEM_NoTX`, `dbo._STRG_DEL_ITEM_OPENMARKET_NoTX`, `dbo._STRG_FREE_ITEM_NoTX`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o772054382"></a>
### `dbo._ItemQuotation` · İzle
492 satır · 48 KiB · 10 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 772054382 · son DDL 2011-03-29

İndeksler — `PK__ItemQuotation` (ID) UQ O/Y 1564/1240

Yerel statik çağıran / başvuran (1) — `dbo._InsertQuotation`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o133575514"></a>
### `dbo._Items` · İzle
34 satır · 32 KiB · 20 sütun · PK ID64 · 1 indeks · 0 FK · 0 CHECK · ID 133575514 · son DDL 2006-04-07

İndeksler — `PK__Items` (ID64) UQ O/Y 1136/281

Yerel statik çağıran / başvuran (56) — `CT.Run`, `ItemChest.DeliverPending`, `ItemChest.TakeLive`, `dbo.CompansateItemSellingPriceByRefItemID`, `dbo.DeleteDuplicatedItem`, `dbo.Find_ItemChest`, `dbo.InitializeShardDB`, `dbo.ItemOnChar_TNET`, `dbo.TimItemChest_TNET`, `dbo.TimItemOnChar`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST`, `dbo._AddNewCOS`, `dbo._DelExpiredRentItemInStorage`, `dbo._DeleteCharCOS`, `dbo._DeleteCharPermanently_NoTX`, `dbo._EXCHANGE_ITEM_BY_COUPON`, `dbo._ExistsServiceOffRentItem`, `dbo._FN_ADD_INITIAL_EQUIP`, `dbo._FindDuplicatedItemID`, `dbo._GetAvatarInventoryItem`, `dbo._GetChestItem`, `dbo._GetChestItemBySerial`, `dbo._GetGuildChestItem`, `dbo._GetInventoryItem`, `dbo._GetInventoryItemByID64_sk`, `dbo._GetInventoryItemBySerial`, `dbo._GetInventoryItem_sk`, `dbo._GoriExchange`, `dbo._GoriStack`, `dbo._OpenMarket_Cancle`, `dbo._OpenMarket_Insert`, `dbo._Reward_3Job_Related_Item`, `dbo._SEEK_N_DESTROY_ITEM`, `dbo._STRG_ADD_ALCHEMYSTONE_NoTX`, `dbo._STRG_ADD_EQUIP_NORMAL_NoTX`, `dbo._STRG_ADD_EXPENDABLE_NoTX`, `dbo._STRG_ADD_ITEM_MAGIC_NoTX`, `dbo._STRG_ADD_LINKED_STORAGE`, `dbo._STRG_ADD_PACKAGEITEM_CORE`, `dbo._STRG_ADD_SPECIALTY_NoTX`, `dbo._STRG_ALLOC_ITEM_NoTX`, `dbo._STRG_CHECKITEM_CANBE_EQUIPED`, `dbo._STRG_DEL_ITEM_NoTX`, `dbo._STRG_DEL_ITEM_OPENMARKET_NoTX`, `dbo._STRG_FREE_ITEM_NoTX`, `dbo._STRG_MERGE_ITEM`, `dbo._STRG_MOVEITEM_NEW`, `dbo._STRG_MOVEITEM_P2P`, `dbo._STRG_MOVEITEM_PC_PET`, `dbo._STRG_MOVEITEM_PET_PC`, `dbo._STRG_MOVE_ITEM`, `dbo._STRG_MUTATE_ITEM`, `dbo._STRG_SPLIT_ITEM`, `dbo._STRG_SPLIT_ITEM_BETWEEN_STORAGE`, `dbo._STRG_SWAP_ITEM`, `dbo.haipao`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1022939016"></a>
### `dbo._LatestItemSerial` · P3
1 satır · 16 KiB · 1 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1022939016 · son DDL 2008-11-10

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._GetLatestItemSerial`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1879833909"></a>
### `dbo._Log_SEEK_N_DESTROY_ITEM_FAST` · P3
0 satır · 0 KiB · 8 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1879833909 · son DDL 2008-04-29

İndeksler — yok

Yerel statik çağıran / başvuran (2) — `dbo._Log_SEEK_N_DESTROY_ITEM_SELECT`, `dbo._SEEK_N_DESTROY_ITEM`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o839674039"></a>
### `dbo._Memo` · P3
0 satır · 0 KiB · 7 sütun · PK ID64 · 2 indeks · 1 FK · 0 CHECK · ID 839674039 · son DDL 2006-08-21

İndeksler — `IX__Memo` (CharID) O/Y 63/0 / `PK__Memo` (ID64) UQ O/Y ?/?

Yerel statik çağıran / başvuran (4) — `dbo.InitializeShardDB`, `dbo._DeleteCharPermanently_NoTX`, `dbo._Memo_Add`, `dbo._Memo_Delete`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1208443429"></a>
### `dbo._OldTrijob` · İzle
1 satır · 24 KiB · 7 sütun · PK CharID · 1 indeks · 0 FK · 0 CHECK · ID 1208443429 · son DDL 2007-06-25

İndeksler — `PK__OldTrijob` (CharID) UQ O/Y 2/0

Yerel statik çağıran / başvuran (3) — `dbo._DeleteOldTrijobData`, `dbo._GetOldTrijobData`, `dbo._QueryOldTrijobInfo`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1014151254"></a>
### `dbo._OpenMarket` · P3
0 satır · 0 KiB · 16 sütun · PK — · 4 indeks · 2 FK · 0 CHECK · ID 1014151254 · son DDL 2011-07-08

İndeksler — `IX__OpenMarket_RefItemID` (JID) O/Y ?/? / `IX__OpenMarket_TID_STATUS_REGDATE` (TidGroupID, Status, EndDate) O/Y ?/? / `IX__OpenMarket_JID_STATUS` (JID, Status) O/Y 1/0 / `IX__OpenMarket_For_SMC` (Status, TidGroupID, ItemClass, RegDate) O/Y ?/?

Yerel statik çağıran / başvuran (7) — `dbo._OpenMarket_Cancle`, `dbo._OpenMarket_Insert`, `dbo._OpenMarket_Purchase`, `dbo._OpenMarket_Receipt`, `dbo._OpenMarket_Update`, `dbo._STRG_DEL_ITEM_OPENMARKET`, `dbo._STRG_DEL_ITEM_OPENMARKET_NoTX`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 FK-IX** — `FK__OpenMarket__ItemID` `ItemID` → `dbo._Items` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1366152508"></a>
### `dbo._RefAbilityByItemOptLevel` · P3
178 satır · 48 KiB · 4 sütun · PK — · 2 indeks · 1 FK · 0 CHECK · ID 1366152508 · son DDL 2022-07-16

İndeksler — `IX__RefAbilityByItemOptLevel_1` (RefItemID, ItemOptLevel) UQ O/Y ?/? / `IX__RefAbilityByItemOptLevel` (ID) UQ O/Y ?/?

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o1382152565"></a>
### `dbo._RefAccessPermissionOfShop` · P3
1 satır · 32 KiB · 13 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 1382152565 · son DDL 2011-07-08

İndeksler — `IX__RefAccessPermissionOfShop` (Country, RefShopCodeName, FourCC) UQ O/Y ?/?

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o1398152622"></a>
### `dbo._RefAlchemyMerit` · P3
51 satır · 16 KiB · 14 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1398152622 · son DDL 2011-07-08

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1414152679"></a>
### `dbo._RefCharDefault_Quest` · P3
15 satır · 16 KiB · 5 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1414152679 · son DDL 2011-07-08

İndeksler — yok

Yerel statik çağıran / başvuran (2) — `dbo._AddNewChar`, `dbo._AddNewChar_THINH`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1430152736"></a>
### `dbo._RefCharDefault_Skill` · P3
13 satır · 16 KiB · 2 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1430152736 · son DDL 2011-07-08

İndeksler — yok

Yerel statik çağıran / başvuran (4) — `dbo._AddNewChar`, `dbo._AddNewChar_THINH`, `dbo._CalcInvestedSP_Skill_n_Mastery`, `dbo._InitializeCharSkill_Invest_n_Withdraw`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1446152793"></a>
### `dbo._RefCharDefault_SkillMastery` · P3
13 satır · 16 KiB · 2 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1446152793 · son DDL 2011-07-08

İndeksler — yok

Yerel statik çağıran / başvuran (2) — `dbo._AddNewChar`, `dbo._AddNewChar_THINH`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1462152850"></a>
### `dbo._RefCharGen` · P3
104 satır · 16 KiB · 2 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1462152850 · son DDL 2011-07-08

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._InsertRefCharGen`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1478152907"></a>
### `dbo._RefClimate` · P3
13 satır · 16 KiB · 13 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1478152907 · son DDL 2011-07-08

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo.SP_InsertRefClimate`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1494152964"></a>
### `dbo._RefCollectionBook_Item` · P3
32 satır · 16 KiB · 7 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1494152964 · son DDL 2011-07-08

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1510153021"></a>
### `dbo._RefCollectionBook_Theme` · P3
4 satır · 16 KiB · 7 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1510153021 · son DDL 2011-07-08

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1526153078"></a>
### `dbo._RefConditionToBuyScrapItem` · P3
1 satır · 32 KiB · 18 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 1526153078 · son DDL 2011-07-08

İndeksler — `IX__RefConditionToBuyScrapItem` (Country, Cash, TypeID1, TypeID2, TypeID3, TypeID4, RefItemCodeName, AcceptOrReject, FourCC) UQ O/Y ?/?

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o1542153135"></a>
### `dbo._RefConditionToSellPackageItem` · P3
1 satır · 32 KiB · 13 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 1542153135 · son DDL 2011-07-08

İndeksler — `IX__RefConditionToSellPackageItem` (Country, RefPackageItemCodeName, FourCC) UQ O/Y ?/?

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o1558153192"></a>
### `dbo._RefConditionToSellScrapItem` · P3
1 satır · 32 KiB · 18 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 1558153192 · son DDL 2011-07-08

İndeksler — `IX__RefConditionToSellScrapItem` (Country, Cash, TypeID1, TypeID2, TypeID3, TypeID4, RefItemCodeName, AcceptOrReject, FourCC) UQ O/Y ?/?

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o1574153249"></a>
### `dbo._RefCustomizingReservedItemDropForMonster` · P3
659 satır · 40 KiB · 9 sütun · PK — · 0 indeks · 1 FK · 0 CHECK · ID 1574153249 · son DDL 2022-07-16

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._InsertRefCustomizingReservedItemDropForMonster`

- **P3 FK-IX** — `FK__RefCustomizingReservedItemDropForMonster__RefObjCommon` `RefMonsterID` → `dbo._RefObjCommon` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1590153306"></a>
### `dbo._RefDropClassSel_Alchemy_ATTRStone` · P3
180 satır · 24 KiB · 13 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1590153306 · son DDL 2011-07-08

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1606153363"></a>
### `dbo._RefDropClassSel_Alchemy_MagicStone` · P3
180 satır · 24 KiB · 13 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1606153363 · son DDL 2011-07-08

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1622153420"></a>
### `dbo._RefDropClassSel_Alchemy_Tablet` · P3
180 satır · 24 KiB · 13 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1622153420 · son DDL 2011-07-08

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1638153477"></a>
### `dbo._RefDropClassSel_Ammo` · P3
180 satır · 16 KiB · 7 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1638153477 · son DDL 2011-07-08

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._InsertRefDropClassSel_Ammo`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1654153534"></a>
### `dbo._RefDropClassSel_Cure` · P3
180 satır · 24 KiB · 15 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1654153534 · son DDL 2011-07-08

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._InsertRefDropClassSel_Cure`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1670153591"></a>
### `dbo._RefDropClassSel_Equip` · P3
180 satır · 40 KiB · 37 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1670153591 · son DDL 2011-07-08

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._InsertRefDropClassSel_Equip`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1686153648"></a>
### `dbo._RefDropClassSel_RareEquip` · P3
180 satır · 40 KiB · 37 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1686153648 · son DDL 2011-07-08

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._InsertRefDropClassSel_RareEquip`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1702153705"></a>
### `dbo._RefDropClassSel_Recover` · P3
180 satır · 16 KiB · 8 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1702153705 · son DDL 2011-07-08

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._InsertRefDropClassSel_Recover`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1718153762"></a>
### `dbo._RefDropClassSel_Reinforce` · P3
180 satır · 16 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1718153762 · son DDL 2011-07-08

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._InsertRefDropClassSel_Reinforce`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1734153819"></a>
### `dbo._RefDropClassSel_Scroll` · P3
180 satır · 16 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1734153819 · son DDL 2011-07-08

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._InsertRefDropClassSel_Scroll`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1750153876"></a>
### `dbo._RefDropGold` · P3
140 satır · 16 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1750153876 · son DDL 2011-07-08

İndeksler — yok

Yerel statik çağıran / başvuran (3) — `dbo._CalcWithdrawGold_Mastery`, `dbo._CalcWithdrawGold_Skill`, `dbo._InsertRefDropGold`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1766153933"></a>
### `dbo._RefDropItemAssign` · P2
8966 satır · 320 KiB · 6 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1766153933 · son DDL 2011-07-08

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._InsertRefDropItemAssign`

- **P2 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1782153990"></a>
### `dbo._RefDropItemGroup` · P3
126 satır · 32 KiB · 6 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 1782153990 · son DDL 2022-07-16

İndeksler — `IX__RefDropItemGroup` (RefItemGroupID, RefItemID) UQ O/Y ?/?

- **P3 FK-IX** — `FK__RefDropItemGroup__RefObjCommon` `RefItemID` → `dbo._RefObjCommon` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o1798154047"></a>
### `dbo._RefDropOptLvlSel` · P3
13 satır · 16 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1798154047 · son DDL 2011-07-08

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._InsertRefDropOptLevel`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1814154104"></a>
### `dbo._RefDummySlot` · P3
240 satır · 16 KiB · 1 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1814154104 · son DDL 2011-07-08

İndeksler — yok

Yerel statik çağıran / başvuran (9) — `dbo._AddNewChar`, `dbo._AddNewChar_THINH`, `dbo._AddNewClientConfig`, `dbo._AddNewUser`, `dbo._ExpandChestSlot`, `dbo._Guild_CreateChest_NoTX`, `dbo._InsertDummySlotForExtention`, `dbo._STRG_ADD_LINKED_STORAGE`, `dbo._TrainingCamp_FnAddMember`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1830154161"></a>
### `dbo._RefEvent` · P3
3 satır · 16 KiB · 6 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1830154161 · son DDL 2011-07-08

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._InsertRefEvent`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1846154218"></a>
### `dbo._RefEventReward` · P3
0 satır · 0 KiB · 24 sütun · PK EventID · 1 indeks · 0 FK · 0 CHECK · ID 1846154218 · son DDL 2011-07-08

İndeksler — `PK__RefEventReward` (EventID) UQ O/Y 36/0

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1862154275"></a>
### `dbo._RefEventRewardItems` · P3
0 satır · 0 KiB · 11 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 1862154275 · son DDL 2011-07-08

İndeksler — `IX__RefEventRewardItems_EventID` (EventID) O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1878154332"></a>
### `dbo._RefEventZone` · İzle
341 satır · 72 KiB · 14 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1878154332 · son DDL 2011-07-08

İndeksler — `PK__RefEventZone` (ID) UQ O/Y 794/0

Yerel statik çağıran / başvuran (2) — `dbo._InsertRefEventZone`, `dbo._InsertSiegeFortressStruct`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1894154389"></a>
### `dbo._RefFmnCategoryTree` · P3
79 satır · 16 KiB · 6 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1894154389 · son DDL 2011-07-08

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1910154446"></a>
### `dbo._RefFmnTidGroup` · P3
63 satır · 16 KiB · 2 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1910154446 · son DDL 2011-07-08

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1926154503"></a>
### `dbo._RefFmnTidGroupMap` · P3
181 satır · 16 KiB · 6 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1926154503 · son DDL 2011-07-08

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1942154560"></a>
### `dbo._RefGachaCode` · P3
2 satır · 16 KiB · 2 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1942154560 · son DDL 2011-07-08

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1958154617"></a>
### `dbo._RefGachaItemSet` · P2
3888 satır · 392 KiB · 15 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1958154617 · son DDL 2011-07-08

İndeksler — yok

- **P2 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1974154674"></a>
### `dbo._RefGachaNpcMap` · İzle
1 satır · 24 KiB · 4 sütun · PK NPC_ID · 1 indeks · 0 FK · 0 CHECK · ID 1974154674 · son DDL 2011-07-08

İndeksler — `PK__RefGachaNpc` (NPC_ID) UQ O/Y 40/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1990154731"></a>
### `dbo._RefGame_World` · İzle
94 satır · 24 KiB · 11 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1990154731 · son DDL 2011-07-08

İndeksler — `PK__RefGame_World` (ID) UQ O/Y 187/0

Yerel statik çağıran / başvuran (4) — `dbo._InsertRefGameWorld`, `dbo._InsertRefGameWorldBindGameWorldGroup`, `dbo._InsertRefTeleport`, `dbo._InsertSiegeFortressStruct`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o2006154788"></a>
### `dbo._RefGame_World_Config` · P3
824 satır · 112 KiB · 6 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 2006154788 · son DDL 2011-07-08

İndeksler — `IX__RefGame_World_Config` (GroupCodeName128) O/Y 1741/0

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2022154845"></a>
### `dbo._RefGameWorldBindGameWorldGroup` · P3
22 satır · 24 KiB · 4 sütun · PK ID · 1 indeks · 2 FK · 0 CHECK · ID 2022154845 · son DDL 2011-07-08

İndeksler — `PK__RefGameWorldBindGroupGameWorld` (ID) UQ O/Y 36/0

Yerel statik çağıran / başvuran (1) — `dbo._InsertRefGameWorldBindGameWorldGroup`

- **P3 FK-IX** — `FK__RefGameWorldBindGroupGameWorld__RefGame_World` `GameWorldID` → `dbo._RefGame_World` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK__RefGameWorldBindGroupGameWorld__RefGroupGameWorld` `GameWorldGroupID` → `dbo._RefGameWorldGroup` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o2038154902"></a>
### `dbo._RefGameWorldBindTriggerCategory` · P3
130 satır · 24 KiB · 4 sütun · PK ID · 1 indeks · 2 FK · 0 CHECK · ID 2038154902 · son DDL 2011-07-08

İndeksler — `PK__RefGameWorldBindTriggerCategory` (ID) UQ O/Y 36/0

- **P3 FK-IX** — `FK__RefGameWorldBindTriggerCategory__RefGame_World` `GameWorldID` → `dbo._RefGame_World` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK__RefGameWorldBindTriggerCategory__RefTriggerCategory` `TriggerCategoryID` → `dbo._RefTriggerCategory` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o2054154959"></a>
### `dbo._RefGameWorldGroup` · İzle
1 satır · 24 KiB · 4 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 2054154959 · son DDL 2011-07-08

İndeksler — `PK__RefGroupGameWorld` (ID) UQ O/Y 36/0

Yerel statik çağıran / başvuran (2) — `dbo._InsertRefGameWorldBindGameWorldGroup`, `dbo._InsertRefGameWorldGroup`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o2070155016"></a>
### `dbo._RefGameWorldGroup_Config` · İzle
5 satır · 40 KiB · 6 sütun · PK ID · 2 indeks · 0 FK · 0 CHECK · ID 2070155016 · son DDL 2011-07-08

İndeksler — `PK__RefGroupGameWorld_Config` (ID) UQ O/Y 36/0 / `IX__RefGroupGameWorld_Config` (GroupCodeName128) O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._InsertRefGameWorldGroupConfig`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o2086155073"></a>
### `dbo._RefGameWorldNPC` · P3
340 satır · 48 KiB · 17 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 2086155073 · son DDL 2011-07-08

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o861818728"></a>
### `dbo._RefGift_ExchangeCoupon` · P3
0 satır · 0 KiB · 4 sütun · PK CouponIndex · 1 indeks · 1 FK · 0 CHECK · ID 861818728 · son DDL 2026-12-13

İndeksler — `PK__RefGift_ExchangeCoupon` (CouponIndex) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._EXCHANGE_ITEM_BY_COUPON`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 FK-IX** — `FK__RefGift_ExchangeCoupon` `RefItemID` → `dbo._RefObjCommon` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o909818899"></a>
### `dbo._RefGift_ExchangeItem` · P3
0 satır · 0 KiB · 8 sütun · PK CouponIndex,RefItemID · 1 indeks · 2 FK · 0 CHECK · ID 909818899 · son DDL 2026-12-13

İndeksler — `PK__RefGift_ExchangeItem` (CouponIndex, RefItemID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._EXCHANGE_ITEM_BY_COUPON`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 FK-IX** — `FK__RefGift_ExchangeItem_2` `RefItemID` → `dbo._RefObjCommon` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o2102155130"></a>
### `dbo._RefHWANLevel` · İzle
7 satır · 24 KiB · 14 sütun · PK HwanLevel · 1 indeks · 0 FK · 0 CHECK · ID 2102155130 · son DDL 2011-07-08

İndeksler — `PK__RefHWANLevel` (HwanLevel) UQ O/Y 38/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o2118155187"></a>
### `dbo._RefInstance_World_Region` · P2
5731 satır · 104 KiB · 2 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 2118155187 · son DDL 2011-07-08

İndeksler — yok

- **P2 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2134155244"></a>
### `dbo._RefInstance_World_Start_Pos` · P3
64 satır · 16 KiB · 6 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 2134155244 · son DDL 2011-07-08

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2671653"></a>
### `dbo._RefLatestItemSerial` · P3
2 satır · 16 KiB · 1 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 2671653 · son DDL 2011-07-08

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o18671710"></a>
### `dbo._RefLevel` · İzle
140 satır · 24 KiB · 9 sütun · PK Lvl · 1 indeks · 0 FK · 0 CHECK · ID 18671710 · son DDL 2011-07-08

İndeksler — `PK__RefLevel` (Lvl) UQ O/Y 60/0

Yerel statik çağıran / başvuran (3) — `dbo._CalcInvestedSP_Mastery`, `dbo._InsertRefLevel`, `dbo._SetExpOffsetRatio`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o34671767"></a>
### `dbo._RefMagicOpt` · İzle
494 satır · 200 KiB · 49 sütun · PK ID · 3 indeks · 0 FK · 0 CHECK · ID 34671767 · son DDL 2011-07-08

İndeksler — `PK__RefMagicOpt_ID` (ID) UQ O/Y 4752/0 / `IX__RefMagicOpt_MOptName128` (MOptName128) O/Y ?/? / `IX__RefMagicOpt_MLevel` (MLevel) O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._InsertRefCustomizingReservedItemDropForMonster`, `dbo._InsertRefMagicOpt`, `dbo._InsertRefMonster_AssignedItemDrop`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o50671824"></a>
### `dbo._RefMagicOptAssign` · P3
74 satır · 24 KiB · 29 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 50671824 · son DDL 2011-07-08

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._InsertRefMagicOptAssign`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o66671881"></a>
### `dbo._RefMagicOptByItemOptLevel` · P3
496 satır · 56 KiB · 5 sütun · PK — · 1 indeks · 2 FK · 0 CHECK · ID 66671881 · son DDL 2011-07-08

İndeksler — `IX__RefMagicOptByItemOptLevel` (RefMagicOptID, Link) UQ O/Y ?/?

- **P3 FK-IX** — `FK__RefMagicOptByItemOptLevel__RefAbilityByItemOptLevel` `Link` → `dbo._RefAbilityByItemOptLevel` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o82671938"></a>
### `dbo._RefMagicOptGroup` · P3
87 satır · 32 KiB · 11 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 82671938 · son DDL 2011-07-08

İndeksler — `IX__RefMagicOptGroup` (LinkID, MagicType, MOptID) UQ O/Y ?/?

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o98671995"></a>
### `dbo._RefMappingShopGroup` · İzle
109 satır · 24 KiB · 4 sütun · PK Country,RefShopGroupCodeName,RefShopCodeName · 1 indeks · 1 FK · 0 CHECK · ID 98671995 · son DDL 2011-07-08

İndeksler — `PK__RefMappingShopGroup` (Country, RefShopGroupCodeName, RefShopCodeName) UQ O/Y 95/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o114672052"></a>
### `dbo._RefMappingShopWithTab` · İzle
105 satır · 24 KiB · 4 sütun · PK Country,RefShopCodeName,RefTabGroupCodeName · 1 indeks · 1 FK · 0 CHECK · ID 114672052 · son DDL 2011-07-08

İndeksler — `PK__RefMappingShopWithTab` (Country, RefShopCodeName, RefTabGroupCodeName) UQ O/Y 96/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o130672109"></a>
### `dbo._RefMonster_AssignedItemDrop` · P3
991 satır · 104 KiB · 26 sütun · PK — · 0 indeks · 2 FK · 0 CHECK · ID 130672109 · son DDL 2022-07-16

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._InsertRefMonster_AssignedItemDrop`

- **P3 FK-IX** — `FK__RefMonster_AssignedItemDrop__RefObjCommon1` `RefItemID` → `dbo._RefObjCommon` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK__RefMonster_AssignedItemDrop__RefObjCommon` `RefMonsterID` → `dbo._RefObjCommon` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o146672166"></a>
### `dbo._RefMonster_AssignedItemRndDrop` · P3
97 satır · 32 KiB · 10 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 146672166 · son DDL 2022-07-16

İndeksler — `IX__RefMonster_AssignedItemRndDrop` (RefMonsterID, RefItemGroupID) UQ O/Y ?/?

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o929294966"></a>
### `dbo._RefObjChar` · İzle
16298 satır · 5048 KiB · 81 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 929294966 · son DDL 2022-06-09

İndeksler — `PK__RefObjChar` (ID) UQ O/Y 47059/5

Yerel statik çağıran / başvuran (7) — `dbo._AddNewCOS`, `dbo._ExchangeTestClientData`, `dbo._InsertRefChar`, `dbo._InsertSiegeFortressStruct`, `dbo._STRG_ADD_PACKAGEITEM_CORE`, `dbo._SiegeFortressResetStruct_NoTx`, `dbo._SiegeFortressResetTempStruct_NoTx`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o178672280"></a>
### `dbo._RefObjCharExtraSkill` · İzle
1 satır · 24 KiB · 22 sütun · PK CharID · 1 indeks · 0 FK · 0 CHECK · ID 178672280 · son DDL 2011-07-08

İndeksler — `PK__RefObjCharExtraSkill` (CharID) UQ O/Y 36/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o77815935"></a>
### `dbo._RefObjCommon` · İzle
38025 satır · 14912 KiB · 58 sütun · PK ID · 2 indeks · 0 FK · 0 CHECK · ID 77815935 · son DDL 2026-12-13

İndeksler — `PK__RefObjCommon` (ID) UQ O/Y 289360/21 / `IX_RefObjCommon_CodeName` (CodeName128) O/Y 118/20

Yerel statik çağıran / başvuran (57) — `ItemChest.DeliverPending`, `ItemChest.Deposit`, `ItemChest.GrantReward`, `ItemChest.RollBook`, `ItemChest.TakeLive`, `dbo.CompansateItemSellingPriceByRefItemID`, `dbo.Find_ItemChest`, `dbo.ItemOnChar_TNET`, `dbo.SP_InsertRefTactics`, `dbo.SP_UpdateRefTactics`, `dbo.TimItemChest_TNET`, `dbo.TimItemOnChar`, `dbo._ADD_ITEM_EXTERN`, `dbo._ADD_ITEM_EXTERN_CHEST`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST`, `dbo._AddNewCOS`, `dbo._CASHITEM_STATISTIC`, `dbo._ConvertPremiumExpTime`, `dbo._DeleteCharPermanently_NoTX`, `dbo._EXCHANGE_ITEM_BY_COUPON`, `dbo._ExchangeTestClientData`, `dbo._FindDuplicatedItemID`, `dbo._FindRefObjCommonID`, `dbo._GetInventoryItemByID64_sk`, `dbo._GetInventoryItem_sk`, `dbo._GetNPCPosByCodeName`, `dbo._GetNeededSlotCountByBuyPackageItem`, `dbo._GetObjCountry`, `dbo._GetRestrictTeleLink`, `dbo._GoriChoices`, `dbo._GoriExchange`, `dbo._InsertRefChar`, `dbo._InsertRefCustomizingReservedItemDropForMonster`, `dbo._InsertRefItem`, `dbo._InsertRefMonster_AssignedItemDrop`, `dbo._InsertRefObjCommon`, `dbo._InsertRefStruct`, `dbo._InsertSiegeFortressStruct`, `dbo._OPEN_MARKET_STATISTIC`, `dbo._ResetCharPos`, `dbo._Reward_3Job_Related_Item`, `dbo._SEEK_N_DESTROY_ITEM`, `dbo._STRG_ADD_LINKED_STORAGE`, `dbo._STRG_ADD_PACKAGEITEM_CORE`, `dbo._STRG_CHECKITEM_CANBE_EQUIPED`, `dbo._STRG_DEL_ITEM_NoTX`, `dbo._STRG_DEL_ITEM_OPENMARKET_NoTX`, `dbo._SelectRandomEquip`, `dbo._SiegeFortressCollectForgedItem`, `dbo._SiegeFortressFinished`, `dbo._SiegeFortressResetStruct_NoTx`, `dbo._SiegeFortressResetTempStruct_NoTx`, `dbo._SiegeFortressTempFinished`, `dbo._UpdateTriangleJobWeekly`, `dbo._UpdateTrijobRanking4Web`, `dbo.haipao`, `nhatnh._InsertRefItem_Nhat_Test`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o210672394"></a>
### `dbo._RefObjItem` · İzle
21630 satır · 13456 KiB · 105 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 210672394 · son DDL 2011-07-08

İndeksler — `PK__RefObjItem` (ID) UQ O/Y 411008/15

Yerel statik çağıran / başvuran (13) — `ItemChest.DeliverPending`, `ItemChest.Deposit`, `ItemChest.GrantReward`, `ItemChest.RollBook`, `ItemChest.TakeLive`, `dbo._ADD_ITEM_EXTERN`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST`, `dbo._ConvertPremiumExpTime`, `dbo._GoriChoices`, `dbo._InsertRefItem`, `dbo._STRG_ADD_LINKED_STORAGE`, `dbo._SelectRandomEquip`, `nhatnh._InsertRefItem_Nhat_Test`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o226672451"></a>
### `dbo._RefObjStruct` · İzle
96 satır · 24 KiB · 2 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 226672451 · son DDL 2011-07-08

İndeksler — `PK__RefObjStruct` (ID) UQ O/Y 74/0

Yerel statik çağıran / başvuran (1) — `dbo._InsertRefStruct`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o242672508"></a>
### `dbo._RefOptionalTeleport` · İzle
43 satır · 24 KiB · 19 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 242672508 · son DDL 2011-07-08

İndeksler — `IX_RefOptionalTeleport` (ID) UQ O/Y 110/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1761297930"></a>
### `dbo._RefPackageItem` · İzle
1794 satır · 408 KiB · 17 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1761297930 · son DDL 2022-06-12

İndeksler — `PK__RefPackageItem` (ID) UQ O/Y 5463/0

Yerel statik çağıran / başvuran (3) — `dbo._STRG_ADD_PACKAGEITEM_CORE`, `dbo._STRG_ADD_PACKAGEITEM_WITH_STOCKQUANTITY`, `dbo._UPDATE_COST`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1793298044"></a>
### `dbo._RefPricePolicyOfItem` · İzle
2865 satır · 320 KiB · 15 sütun · PK index · 1 indeks · 0 FK · 0 CHECK · ID 1793298044 · son DDL 2022-06-12

İndeksler — `PK__RefPricePolicyOfItem` (index) UQ O/Y 4721/0

Yerel statik çağıran / başvuran (2) — `dbo._IsValidPaymentDeviceOfPackageItemCost`, `dbo._STRG_ADD_PACKAGEITEM_CORE`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o290672679"></a>
### `dbo._RefQuest` · P2
1041 satır · 208 KiB · 11 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 290672679 · son DDL 2011-07-08

İndeksler — yok

Yerel statik çağıran / başvuran (5) — `dbo._AddNewChar`, `dbo._InsertEndQuestinCharByName`, `dbo._InsertQuestinCharByName`, `dbo._InsertRefQuest`, `dbo._RemoveQuestByCharName`

- **P2 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o306672736"></a>
### `dbo._RefQuestReward` · İzle
828 satır · 112 KiB · 26 sütun · PK QuestID · 1 indeks · 0 FK · 0 CHECK · ID 306672736 · son DDL 2011-07-08

İndeksler — `PK__RefQuestReward` (QuestID) UQ O/Y 1514/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o322672793"></a>
### `dbo._RefQuestRewardItems` · P3
339 satır · 64 KiB · 13 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 322672793 · son DDL 2011-07-08

İndeksler — `IX__RefQuestRewardItems_QuestID` (QuestID) O/Y ?/?

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o338672850"></a>
### `dbo._RefRegion` · İzle
3276 satır · 584 KiB · 21 sütun · PK wRegionID · 1 indeks · 0 FK · 0 CHECK · ID 338672850 · son DDL 2011-07-08

İndeksler — `PK__RefRegion` (wRegionID) UQ O/Y 10452/0

Yerel statik çağıran / başvuran (5) — `dbo.SP_InsertRefNest`, `dbo.SP_UpdateRefNest`, `dbo._InsertRefRegion`, `dbo._LinkRefRegions`, `dbo._MoveRegionCoordSpace`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o354672907"></a>
### `dbo._RefRegionBindAssocServer` · P3
54 satır · 16 KiB · 2 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 354672907 · son DDL 2011-07-08

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._LinkRefRegions`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o370672964"></a>
### `dbo._RefRentItem` · P3
0 satır · 0 KiB · 14 sütun · PK RentCodeName,RefItemID · 2 indeks · 0 FK · 1 CHECK · ID 370672964 · son DDL 2011-07-08

İndeksler — `PK__RefRentItem` (RentCodeName, RefItemID) UQ O/Y 93/0 / `UQ___RefRentItem__68A6404F` (RentCodeName) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._EXCHANGE_ITEM_BY_COUPON`, `dbo._ExistsServiceOffRentItem`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o386673021"></a>
### `dbo._RefRewardPolicyToBuyScrapItem` · P3
1 satır · 32 KiB · 18 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 386673021 · son DDL 2011-07-08

İndeksler — `IX__RefRewardPolicyToBuyScrapItem` (Country, Cash, TypeID1, TypeID2, TypeID3, TypeID4, RefItemCodeName, AcceptOrReject, FourCC) UQ O/Y ?/?

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o402673078"></a>
### `dbo._RefRewardPolicyToSellPackageItem` · İzle
1 satır · 40 KiB · 13 sütun · PK RefPackageItemCodeName,FourCC,Country · 2 indeks · 1 FK · 0 CHECK · ID 402673078 · son DDL 2011-07-08

İndeksler — `PK__RefRewardPolicyToSellPackageItem` (RefPackageItemCodeName, FourCC, Country) UQ O/Y 36/0 / `IX__RefRewardPolicyToSellPackageItem` (Country, RefPackageItemCodeName, FourCC) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o418673135"></a>
### `dbo._RefRewardPolicyToSellScrapItem` · P3
1 satır · 32 KiB · 18 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 418673135 · son DDL 2011-07-08

İndeksler — `IX__RefRewardPolicyToSellScrapItem` (Country, Cash, TypeID1, TypeID2, TypeID3, TypeID4, RefItemCodeName, AcceptOrReject, FourCC) UQ O/Y ?/?

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o1065575380"></a>
### `dbo._RefScheduleDefine` · İzle
31 satır · 24 KiB · 3 sütun · PK ScheduleDefineIdx · 1 indeks · 0 FK · 0 CHECK · ID 1065575380 · son DDL 2010-11-30

İndeksler — `PK___RefScheduleDefi__4077880D` (ScheduleDefineIdx) UQ O/Y 18/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1825298158"></a>
### `dbo._RefScrapOfPackageItem` · İzle
1794 satır · 440 KiB · 29 sütun · PK Index · 1 indeks · 0 FK · 0 CHECK · ID 1825298158 · son DDL 2022-06-12

İndeksler — `PK__RefScrapOfPackageItem` (Index) UQ O/Y 4764/0

Yerel statik çağıran / başvuran (3) — `dbo._GetNeededSlotCountByBuyPackageItem`, `dbo._GetScrapItemCount`, `dbo._STRG_ADD_PACKAGEITEM_CORE`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o450673249"></a>
### `dbo._RefServerEvent` · İzle
4 satır · 40 KiB · 14 sütun · PK ID · 2 indeks · 0 FK · 0 CHECK · ID 450673249 · son DDL 2011-07-08

İndeksler — `PK___RefServerEvent__67280C31` (ID) UQ O/Y 74/0 / `IX_RefServerEvent_Name` (Name) O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._InitializeServerEvent`, `dbo._InsertServerEvent`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o466673306"></a>
### `dbo._RefServerEventReward` · P3
82 satır · 24 KiB · 7 sütun · PK RewardID · 1 indeks · 1 FK · 0 CHECK · ID 466673306 · son DDL 2011-07-08

İndeksler — `PK___RefServerEventR__681C306A` (RewardID) UQ O/Y 74/0

- **P3 FK-IX** — `FK__RefServerEventReward__RefServerEvent` `OwnerServerEventID` → `dbo._RefServerEvent` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o482673363"></a>
### `dbo._RefServerEventReward_ExpUPForPlayers` · P3
1 satır · 24 KiB · 4 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 482673363 · son DDL 2011-07-08

İndeksler — `IX_RefServerEventReward_ExpUPForPlayers` (OwnerRewardID) O/Y 74/0

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o498673420"></a>
### `dbo._RefServerEventReward_SpawnMonster` · P3
80 satır · 24 KiB · 5 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 498673420 · son DDL 2011-07-08

İndeksler — `IX_RefServerEventReward_SpawnMonster` (OwnerRewardID) O/Y 74/0

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o514673477"></a>
### `dbo._RefSetItemGroup` · P3
42 satır · 32 KiB · 18 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 514673477 · son DDL 2011-07-08

İndeksler — `IX__RefSetItemGroup` (ID) UQ O/Y ?/?

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o530673534"></a>
### `dbo._RefShardContentConfig` · P3
8 satır · 24 KiB · 6 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 530673534 · son DDL 2011-07-08

İndeksler — `IX__RefShardContentService` (CodeName128) UQ O/Y 36/0

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o546673591"></a>
### `dbo._RefShop` · P3
89 satır · 24 KiB · 12 sütun · PK ID,Country · 1 indeks · 1 FK · 0 CHECK · ID 546673591 · son DDL 2011-07-08

İndeksler — `PK__RefShop_renewal` (ID, Country) UQ O/Y 187/0

Yerel statik çağıran / başvuran (2) — `dbo._InsertQuotation`, `dbo._InsertRefShop`

- **P3 FK-IX** — `FK__RefShop__RefShopObject` `Country` → `dbo._RefShopObject` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1857298272"></a>
### `dbo._RefShopGoods` · İzle
2886 satır · 352 KiB · 14 sütun · PK index · 1 indeks · 0 FK · 0 CHECK · ID 1857298272 · son DDL 2022-06-12

İndeksler — `PK__RefShopGoods` (index) UQ O/Y 5804/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o578673705"></a>
### `dbo._RefShopGroup` · İzle
110 satır · 32 KiB · 13 sütun · PK Country,ID,RefNPCCodeName · 1 indeks · 1 FK · 0 CHECK · ID 578673705 · son DDL 2011-07-08

İndeksler — `PK__RefShopGroup_renewal` (Country, ID, RefNPCCodeName) UQ O/Y 256/0

Yerel statik çağıran / başvuran (1) — `dbo._STRG_ADD_PACKAGEITEM_WITH_STOCKQUANTITY`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o594673762"></a>
### `dbo._RefShopItemGroup` · İzle
81 satır · 24 KiB · 4 sütun · PK GroupID · 1 indeks · 0 FK · 0 CHECK · ID 594673762 · son DDL 2011-07-08

İndeksler — `PK__RefShopItemGroup` (GroupID) UQ O/Y 2/0

Yerel statik çağıran / başvuran (2) — `dbo._InsertRefShopItemGroup`, `dbo._InsertRefShopTab`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o610673819"></a>
### `dbo._RefShopItemStockPeriod` · İzle
8 satır · 24 KiB · 8 sütun · PK Country,RefShopGroupCodeName,RefPackageItemCodeName · 1 indeks · 0 FK · 0 CHECK · ID 610673819 · son DDL 2011-07-08

İndeksler — `PK__RefShopItemStockQuantity` (Country, RefShopGroupCodeName, RefPackageItemCodeName) UQ O/Y 36/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o626673876"></a>
### `dbo._RefShopObject` · İzle
1 satır · 24 KiB · 2 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 626673876 · son DDL 2022-06-11

İndeksler — `PK__RefShopObject` (ID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o642673933"></a>
### `dbo._RefShopTab` · P3
227 satır · 40 KiB · 6 sütun · PK ID,Country · 1 indeks · 1 FK · 0 CHECK · ID 642673933 · son DDL 2011-07-08

İndeksler — `PK__RefShopTab_renewal` (ID, Country) UQ O/Y 240/0

Yerel statik çağıran / başvuran (2) — `dbo._FindRefShopTab`, `dbo._InsertRefShopTab`

- **P3 FK-IX** — `FK__RefShopTab__RefShopObject` `Country` → `dbo._RefShopObject` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o658673990"></a>
### `dbo._RefShopTabGroup` · P3
100 satır · 24 KiB · 5 sütun · PK ID,Country · 1 indeks · 1 FK · 0 CHECK · ID 658673990 · son DDL 2011-07-08

İndeksler — `PK__RefShopTabGroup` (ID, Country) UQ O/Y 92/0

- **P3 FK-IX** — `FK__RefShopTabGroup__RefShopObject1` `Country` → `dbo._RefShopObject` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o674674047"></a>
### `dbo._RefSiegeBlessBuff` · İzle
8 satır · 56 KiB · 6 sütun · PK BlessID · 3 indeks · 1 FK · 0 CHECK · ID 674674047 · son DDL 2022-06-05

İndeksler — `PK___RefSiegeBlessBu__71A59AA4` (BlessID) UQ O/Y 38/0 / `IX_RefSiegeBlessBuff_FortressID` (FortressID) O/Y ?/? / `IX_RefSiegeBlessBuff_RefBlessBuffID` (RefBlessBuffID) O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._SiegeFortressEngageBlessBuff`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o690674104"></a>
### `dbo._RefSiegeDungeon` · İzle
3 satır · 24 KiB · 6 sütun · PK FortressID · 1 indeks · 0 FK · 0 CHECK · ID 690674104 · son DDL 2011-07-08

İndeksler — `PK___RefSiegeDungeon__7299BEDD` (FortressID) UQ O/Y 38/0

Yerel statik çağıran / başvuran (1) — `dbo._SiegeFortressEntryDungeon`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o706674161"></a>
### `dbo._RefSiegeFortress` · İzle
8 satır · 24 KiB · 14 sütun · PK FortressID · 1 indeks · 0 FK · 0 CHECK · ID 706674161 · son DDL 2011-07-08

İndeksler — `PK__RefSiegeFortress` (FortressID) UQ O/Y 86/4

Yerel statik çağıran / başvuran (4) — `dbo._InsertSiegeFortress`, `dbo._InsertSiegeFortressStruct`, `dbo._SiegeFortressStatusUpdateForWeb`, `dbo._UpdateSiegeFortressTaxRatio`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o722674218"></a>
### `dbo._RefSiegeFortressBattleRank` · İzle
6 satır · 24 KiB · 6 sütun · PK RankLvl · 1 indeks · 0 FK · 0 CHECK · ID 722674218 · son DDL 2011-07-08

İndeksler — `PK__RefSiegeFortressBattleRank` (RankLvl) UQ O/Y 38/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o738674275"></a>
### `dbo._RefSiegeFortressGuard` · İzle
11200 satır · 240 KiB · 3 sütun · PK FortressID,GuardRefObjID · 1 indeks · 0 FK · 0 CHECK · ID 738674275 · son DDL 2011-07-08

İndeksler — `PK__RefSiegeFortressGuard` (FortressID, GuardRefObjID) UQ O/Y 542/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o754674332"></a>
### `dbo._RefSiegeFortressItemForge` · İzle
188 satır · 24 KiB · 6 sütun · PK FortressID,RefItemID · 1 indeks · 0 FK · 0 CHECK · ID 754674332 · son DDL 2011-07-08

İndeksler — `PK__RefSiegeFortressItemForge` (FortressID, RefItemID) UQ O/Y 56/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o770674389"></a>
### `dbo._RefSiegeFortressRewards` · P3
6 satır · 32 KiB · 5 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 770674389 · son DDL 2011-07-08

İndeksler — `IX__RefSiegeFortressRewards_FortressID` (FortressID) O/Y 0/6

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o786674446"></a>
### `dbo._RefSiegeLvlSummonMonster` · İzle
560 satır · 32 KiB · 3 sütun · PK RefObjID · 1 indeks · 0 FK · 0 CHECK · ID 786674446 · son DDL 2011-07-08

İndeksler — `PK__RefSiegeLvlSummonMonster` (RefObjID) UQ O/Y 54/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o802674503"></a>
### `dbo._RefSiegeQuest` · İzle
12 satır · 40 KiB · 6 sütun · PK QuestID · 2 indeks · 0 FK · 0 CHECK · ID 802674503 · son DDL 2011-07-08

İndeksler — `PK___RefSiegeQuest__78529833` (QuestID) UQ O/Y 36/0 / `IX_RefSiegeQuest_QuestName` (QuestName) O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o818674560"></a>
### `dbo._RefSiegeQuestReward` · P3
19 satır · 32 KiB · 5 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 818674560 · son DDL 2011-07-08

İndeksler — `IX_RefSiegeQuestReward_QuestID` (QuestID) O/Y ?/?

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o834674617"></a>
### `dbo._RefSiegeStructUpgrade` · P3
128 satır · 24 KiB · 7 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 834674617 · son DDL 2011-07-08

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._SiegeFortressResetTempStruct_NoTx`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o193292344"></a>
### `dbo._RefSkill` · İzle
33821 satır · 17672 KiB · 118 sütun · PK ID · 2 indeks · 0 FK · 0 CHECK · ID 193292344 · son DDL 2022-06-05

İndeksler — `PK__RefSkill` (ID) UQ O/Y 321352/5 / `IX_RefSkill_BasicCode` (Basic_Code) O/Y 0/5

Yerel statik çağıran / başvuran (5) — `dbo._CalcInvestedSP_Skill`, `dbo._CalcWithdrawGold_Skill`, `dbo._GetRefSkillID`, `dbo._InsertRefChar`, `dbo._InsertRefSkill`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o866674731"></a>
### `dbo._RefSkillByItemOptLevel` · P3
306 satır · 32 KiB · 2 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 866674731 · son DDL 2022-06-05

İndeksler — `IX__RefSkillByItemOptLevel` (RefSkillID, Link) UQ O/Y 38/0

- **P3 FK-IX** — `FK__RefSkillByItemOptLevel__RefAbilityByItemOptLevel` `Link` → `dbo._RefAbilityByItemOptLevel` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o882674788"></a>
### `dbo._RefSkillGroup` · İzle
861 satır · 64 KiB · 2 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 882674788 · son DDL 2011-07-08

İndeksler — `PK___RefSkillGroup__52593CB8` (ID) UQ O/Y 5/5

Yerel statik çağıran / başvuran (2) — `dbo._GetRefSkillGroupID`, `dbo._InsertRefSkillGroupID`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o898674845"></a>
### `dbo._RefSkillMastery` · İzle
18 satır · 24 KiB · 3 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 898674845 · son DDL 2011-07-08

İndeksler — `PK__Tab_RefSkillMast__23DE44F1` (ID) UQ O/Y 76/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o914674902"></a>
### `dbo._RefTeleLink` · P3
292 satır · 48 KiB · 22 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 914674902 · son DDL 2011-07-08

İndeksler — `IX__RefTeleLinks` (OwnerTeleport) O/Y 261/0

Yerel statik çağıran / başvuran (1) — `dbo._InsertRefTeleLink`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o930674959"></a>
### `dbo._RefTeleport` · İzle
241 satır · 40 KiB · 16 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 930674959 · son DDL 2011-07-08

İndeksler — `PK__RefTeleport` (ID) UQ O/Y 595/0

Yerel statik çağıran / başvuran (3) — `dbo._InsertRefTeleLink`, `dbo._InsertRefTeleport`, `dbo._ResetCharPos`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o946675016"></a>
### `dbo._RefTreatItemOfShop` · P3
1 satır · 32 KiB · 19 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 946675016 · son DDL 2011-07-08

İndeksler — `IX__RefTreatItemOfShop` (Country, RefShopCodeName, Cash, TypeID1, TypeID2, TypeID3, TypeID4, RefItemCodeName, AcceptOrReject, FourCC) UQ O/Y ?/?

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o962675073"></a>
### `dbo._RefTrigger` · İzle
468 satır · 72 KiB · 7 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 962675073 · son DDL 2011-07-08

İndeksler — `PK__RefTrigger` (ID) UQ O/Y 792/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o978675130"></a>
### `dbo._RefTriggerAction` · P3
2219 satır · 184 KiB · 5 sütun · PK ID · 1 indeks · 1 FK · 0 CHECK · ID 978675130 · son DDL 2011-07-08

İndeksler — `PK__RefTriggerAction` (ID) UQ O/Y 846/0

- **P3 FK-IX** — `FK__RefTriggerAction__RefTriggerCommon` `RefTriggerCommonID` → `dbo._RefTriggerCommon` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o994675187"></a>
### `dbo._RefTriggerActionParam` · İzle
3243 satır · 392 KiB · 6 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 994675187 · son DDL 2011-07-08

İndeksler — `PK__RefTriggerActionParam` (ID) UQ O/Y 3276/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1010675244"></a>
### `dbo._RefTriggerBindAction` · P3
2219 satır · 80 KiB · 4 sütun · PK ID · 1 indeks · 2 FK · 0 CHECK · ID 1010675244 · son DDL 2011-07-08

İndeksler — `PK__RefTriggerBindAction` (ID) UQ O/Y 180/0

- **P3 FK-IX** — `FK__RefTriggerBindAction__RefTriggerAction` `TriggerActionID` → `dbo._RefTriggerAction` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK__RefTriggerBindAction__RefTrigger` `TriggerID` → `dbo._RefTrigger` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1026675301"></a>
### `dbo._RefTriggerBindCondition` · P3
470 satır · 32 KiB · 4 sütun · PK ID · 1 indeks · 2 FK · 0 CHECK · ID 1026675301 · son DDL 2011-07-08

İndeksler — `PK__RefTriggerBindCondition` (ID) UQ O/Y 54/0

- **P3 FK-IX** — `FK__RefTriggerBindCondition__RefTriggerCondition` `TriggerConditionID` → `dbo._RefTriggerCondition` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK__RefTriggerBindCondition__RefTrigger` `TriggerID` → `dbo._RefTrigger` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1042675358"></a>
### `dbo._RefTriggerBindEvent` · P3
468 satır · 32 KiB · 4 sütun · PK ID · 1 indeks · 2 FK · 0 CHECK · ID 1042675358 · son DDL 2011-07-08

İndeksler — `PK__RefTriggerBindEvent` (ID) UQ O/Y 54/0

- **P3 FK-IX** — `FK__RefTriggerBindEvent__RefTriggerEvent` `TriggerEventID` → `dbo._RefTriggerEvent` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK__RefTriggerBindEvent__RefTrigger` `TriggerID` → `dbo._RefTrigger` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1058675415"></a>
### `dbo._RefTriggerCategory` · İzle
130 satır · 32 KiB · 5 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1058675415 · son DDL 2011-07-08

İndeksler — `PK__RefTriggerCategory` (ID) UQ O/Y 108/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1074675472"></a>
### `dbo._RefTriggerCategoryBindTrigger` · P3
468 satır · 32 KiB · 4 sütun · PK ID · 1 indeks · 1 FK · 0 CHECK · ID 1074675472 · son DDL 2011-07-08

İndeksler — `PK__RefTriggerCategoryBindTrigger` (ID) UQ O/Y 54/0

- **P3 FK-IX** — `FK__RefTriggerCategoryBindTrigger__RefTrigger` `TriggerID` → `dbo._RefTrigger` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1090675529"></a>
### `dbo._RefTriggerCommon` · İzle
32 satır · 24 KiB · 8 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1090675529 · son DDL 2011-07-08

İndeksler — `PK__RefTriggerCommon` (ID) UQ O/Y 54/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1106675586"></a>
### `dbo._RefTriggerCondition` · P3
470 satır · 64 KiB · 7 sütun · PK ID · 1 indeks · 1 FK · 0 CHECK · ID 1106675586 · son DDL 2011-07-08

İndeksler — `PK__RefTriggerCondition` (ID) UQ O/Y 252/0

- **P3 FK-IX** — `FK__RefTriggerCondition__RefTriggerCommon` `RefTriggerCommonID` → `dbo._RefTriggerCommon` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1122675643"></a>
### `dbo._RefTriggerConditionParam` · İzle
499 satır · 72 KiB · 6 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1122675643 · son DDL 2011-07-08

İndeksler — `PK__RefTriggerConditionParam` (ID) UQ O/Y 522/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1138675700"></a>
### `dbo._RefTriggerEvent` · P3
468 satır · 32 KiB · 3 sütun · PK ID · 1 indeks · 1 FK · 0 CHECK · ID 1138675700 · son DDL 2011-07-08

İndeksler — `PK__RefTriggerEvent` (ID) UQ O/Y 54/0

- **P3 FK-IX** — `FK__RefTriggerEvent__RefTriggerCommon` `RefTriggerCommonID` → `dbo._RefTriggerCommon` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1154675757"></a>
### `dbo._RefTriggerVariable` · P3
0 satır · 0 KiB · 7 sütun · PK ID · 1 indeks · 1 FK · 0 CHECK · ID 1154675757 · son DDL 2011-07-08

İndeksler — `PK__TriggerVariable` (ID) UQ O/Y 36/0

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 FK-IX** — `FK__RefTriggerVariable__RefTrigger` `BindTriggerID` → `dbo._RefTrigger` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1170675814"></a>
### `dbo._RefUIString_Mt` · P3
0 satır · 0 KiB · 5 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1170675814 · son DDL 2011-07-08

İndeksler — `PK__RefDesignString_Mt` (ID) UQ O/Y 36/0

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o646149943"></a>
### `dbo._RentItemInfo` · P3
0 satır · 0 KiB · 9 sütun · PK nItemDBID · 1 indeks · 0 FK · 0 CHECK · ID 646149943 · son DDL 2011-07-08

İndeksler — `PK__RentItemInfo` (nItemDBID) UQ O/Y 208/0

Yerel statik çağıran / başvuran (5) — `dbo._ClearCOSInvItems`, `dbo._DelExpiredRentItemInStorage`, `dbo._EXCHANGE_ITEM_BY_COUPON`, `dbo._STRG_DEL_ITEM_NoTX`, `dbo._STRG_MERGE_ITEM`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o609957795"></a>
### `dbo._ResultOfPackageItemToMappingWithServerSide` · P3
0 satır · 16 KiB · 8 sütun · PK CharID,Slot,RefItemSerial64,RefItemDBID · 1 indeks · 0 FK · 0 CHECK · ID 609957795 · son DDL 2011-01-17

İndeksler — `PK__ResultOfPackageItemToMappingWithServerSide` (CharID, Slot, RefItemSerial64, RefItemDBID) UQ O/Y 69/118

Yerel statik çağıran / başvuran (2) — `dbo._STRG_ADD_PACKAGEITEM_CORE`, `dbo._UPDATE_COST`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1097575494"></a>
### `dbo._Schedule` · İzle
102 satır · 24 KiB · 18 sütun · PK ScheduleIdx · 1 indeks · 0 FK · 0 CHECK · ID 1097575494 · son DDL 2010-11-30

İndeksler — `PK___Schedule__425FD07F` (ScheduleIdx) UQ O/Y 18/0

Yerel statik çağıran / başvuran (1) — `dbo._InsertSchedule`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1014659058"></a>
### `dbo._ServerEvent` · P3
4 satır · 24 KiB · 4 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 1014659058 · son DDL 2009-11-17

İndeksler — `IX_ServerEvent` (ID) O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._InitializeServerEvent`, `dbo._InsertServerEvent`, `dbo._UpdateServerEvent`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1046659172"></a>
### `dbo._ServerEventReward` · P3
0 satır · 0 KiB · 3 sütun · PK — · 2 indeks · 0 FK · 0 CHECK · ID 1046659172 · son DDL 2009-11-17

İndeksler — `IX_ServerEventReward_ServerEventID` (ServerEventID) O/Y ?/? / `IX_ServerEventReward_RewardID` (RewardID) O/Y ?/?

Yerel statik çağıran / başvuran (4) — `dbo._DeleteServerEventReward`, `dbo._InitializeServerEvent`, `dbo._InsertServerEventReward`, `dbo._UpdateServerEventReward`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1988618573"></a>
### `dbo._ShopItemStockQuantity` · P3
0 satır · 0 KiB · 6 sütun · PK Country,RefShopGroupCodeName,RefPackageItemCodeName · 1 indeks · 0 FK · 0 CHECK · ID 1988618573 · son DDL 2010-04-14

İndeksler — `PK__ShopItemStockQuantity` (Country, RefShopGroupCodeName, RefPackageItemCodeName) UQ O/Y 72792/0

Yerel statik çağıran / başvuran (1) — `dbo._STRG_ADD_PACKAGEITEM_WITH_STOCKQUANTITY`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o717818215"></a>
### `dbo._SiegeFortress` · İzle
3 satır · 32 KiB · 10 sütun · PK FortressID · 2 indeks · 0 FK · 0 CHECK · ID 717818215 · son DDL 2026-12-13

İndeksler — `PK___SiegeFo__0657D177BB217A22` (FortressID) UQ O/Y 54/22 / `IX__SiegeFortress` (GuildID) O/Y 0/2

Yerel statik çağıran / başvuran (7) — `dbo._InsertSiegeFortress`, `dbo._SiegeFortressFinished`, `dbo._SiegeFortressHireNPC`, `dbo._SiegeFortressStatusUpdateForWeb`, `dbo._SiegeFortressTaxCollect`, `dbo._SiegeFortressTempFinished`, `dbo._UpdateSiegeFortressTaxRatio`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1851465970"></a>
### `dbo._SiegeFortressBattleRecord` · P3
0 satır · 0 KiB · 6 sütun · PK FortressID,CharID · 1 indeks · 0 FK · 0 CHECK · ID 1851465970 · son DDL 2022-04-24

İndeksler — `PK__SiegeFortressBattleRecord` (FortressID, CharID) UQ O/Y 108/0

Yerel statik çağıran / başvuran (1) — `dbo._SiegeFortressFinished`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1643465229"></a>
### `dbo._SiegeFortressItemForge` · P3
0 satır · 0 KiB · 6 sütun · PK FortressID,ItemRefID · 1 indeks · 0 FK · 0 CHECK · ID 1643465229 · son DDL 2022-04-24

İndeksler — `PK__SiegeFortressItemForge` (FortressID, ItemRefID) UQ O/Y 108/0

Yerel statik çağıran / başvuran (2) — `dbo._SiegeFortressCollectForgedItem`, `dbo._SiegeFortressFinished`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1595465058"></a>
### `dbo._SiegeFortressObject` · P3
0 satır · 0 KiB · 11 sütun · PK ID · 2 indeks · 0 FK · 0 CHECK · ID 1595465058 · son DDL 2022-04-24

İndeksler — `PK__SiegeFortressObject` (ID) UQ O/Y 108/0 / `IX__SiegeFortressObject` (FortressID) O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._AddSiegeFortressObject`, `dbo._SiegeFortressFinished`, `dbo._SiegeFortressTempFinished`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1723465514"></a>
### `dbo._SiegeFortressRequest` · P2
0 satır · 0 KiB · 3 sütun · PK FortressID,GuildID · 1 indeks · 1 FK · 0 CHECK · ID 1723465514 · son DDL 2022-04-24

İndeksler — `PK__SiegeFortressRequest` (FortressID, GuildID) UQ O/Y 109/0

Yerel statik çağıran / başvuran (2) — `dbo._SiegeFortressFinished`, `dbo._SiegeFortressRequestSiege`

- **P2 KISIT** — `FK__SiegeFortressRequest__Guild` güvenilir işaretli değil. İhlalleri say, temiz kopyada yeniden doğrula.
- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 FK-IX** — `FK__SiegeFortressRequest__Guild` `GuildID` → `dbo._Guild` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1947466312"></a>
### `dbo._SiegeFortressStoneState` · P3
0 satır · 0 KiB · 3 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 1947466312 · son DDL 2022-04-24

İndeksler — `IX__SiegeFortressStoneState` (FortressID) O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._SiegeFortressFinished`, `dbo._SiegeFortressTempFinished`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1803465799"></a>
### `dbo._SiegeFortressStruct` · P3
93 satır · 32 KiB · 7 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 1803465799 · son DDL 2022-04-24

İndeksler — `IX__SiegeFortressStruct` (FortressID) O/Y 2/148

Yerel statik çağıran / başvuran (6) — `dbo._InsertSiegeFortressStruct`, `dbo._SiegeFortressFinished`, `dbo._SiegeFortressResetStruct_NoTx`, `dbo._SiegeFortressResetTempStruct_NoTx`, `dbo._SiegeFortressStructInsert`, `dbo._SiegeFortressTempFinished`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1618469190"></a>
### `dbo._Skill_BaoHiem_TNET` · İzle
8 satır · 24 KiB · 5 sütun · PK CharID · 1 indeks · 0 FK · 0 CHECK · ID 1618469190 · son DDL 2009-09-22

İndeksler — `PK__Skill_BaoHiem_TNET` (CharID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o741577680"></a>
### `dbo._StaticAvatar` · İzle
1 satır · 16 KiB · 17 sütun · PK CharID · 1 indeks · 1 FK · 0 CHECK · ID 741577680 · son DDL 2006-04-07

İndeksler — `PK__StaticAvatar` (CharID) UQ O/Y 63/1

Yerel statik çağıran / başvuran (4) — `dbo.InitializeShardDB`, `dbo._AddNewChar`, `dbo._AddNewChar_THINH`, `dbo._DeleteCharPermanently_NoTX`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o757577737"></a>
### `dbo._TimedJob` · İzle
3 satır · 32 KiB · 15 sütun · PK ID · 2 indeks · 1 FK · 0 CHECK · ID 757577737 · son DDL 2006-04-07

İndeksler — `IX__TimedJob` (CharID) O/Y 63/65 / `PK__TimedJob` (ID) UQ O/Y 61/5

Yerel statik çağıran / başvuran (5) — `dbo.InitializeShardDB`, `dbo._AddTimedJob`, `dbo._ClearAllStaleCharacters`, `dbo._ConvertPremiumExpTime`, `dbo._DeleteCharPermanently_NoTX`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o384264674"></a>
### `dbo._TimedJobForPet` · P3
0 satır · 0 KiB · 15 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 384264674 · son DDL 2008-10-21

İndeksler — `PK__TimedJobForPet` (ID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._AddTimedJobForPet`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1779745643"></a>
### `dbo._TrainingCamp` · P3
0 satır · 24 KiB · 8 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1779745643 · son DDL 2008-10-21

İndeksler — `PK__TrainingCamp` (ID) UQ O/Y 81/4

Yerel statik çağıran / başvuran (7) — `dbo._SMC_EDIT_TRAINING_CAMP`, `dbo._TRAINING_CAMP_ADDMEMBER`, `dbo._TRAINING_CAMP_CREATE`, `dbo._TRAINING_CAMP_DELCAMP`, `dbo._TRAINING_CAMP_DELMEMBER`, `dbo._TRAINING_CAMP_MEMBER_GRADUATE`, `dbo._TRAINING_CAMP_UPDATEHONORRANK`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o2051746612"></a>
### `dbo._TrainingCampBuffStatus` · P3
0 satır · 0 KiB · 7 sütun · PK CampID,RecipientCharID,BuffSlotIdx · 1 indeks · 0 FK · 0 CHECK · ID 2051746612 · son DDL 2008-10-21

İndeksler — `PK__TrainingCampBuffStatus` (CampID, RecipientCharID, BuffSlotIdx) UQ O/Y ?/?

Yerel statik çağıran / başvuran (5) — `dbo._DeleteCharPermanently_NoTX`, `dbo._TRAINING_CAMP_DELCAMP`, `dbo._TRAINING_CAMP_DELMEMBER`, `dbo._TRAINING_CAMP_MEMBER_GRADUATE`, `dbo._TrainingCamp_FnAddMember`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o2003746441"></a>
### `dbo._TrainingCampHonorRank` · İzle
50 satır · 16 KiB · 3 sütun · PK Ranking · 1 indeks · 0 FK · 0 CHECK · ID 2003746441 · son DDL 2008-10-21

İndeksler — `PK__TrainingCampHonorRank` (Ranking) UQ O/Y 40/54

Yerel statik çağıran / başvuran (3) — `dbo._Begin_TrainingCampHonorRank`, `dbo._TRAINING_CAMP_UPDATEHONORRANK`, `dbo._TrainingCampRanking`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o2035746555"></a>
### `dbo._TrainingCampHonorRankUpdateDate` · P3
1 satır · 16 KiB · 1 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 2035746555 · son DDL 2008-10-21

İndeksler — yok

Yerel statik çağıran / başvuran (2) — `dbo._TRAINING_CAMP_STARTUP_HONOR_UPDATE_NEEDED`, `dbo._TRAINING_CAMP_UPDATEHONORRANK`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1875745985"></a>
### `dbo._TrainingCampMember` · P2
0 satır · 0 KiB · 10 sütun · PK CampID,CharID · 1 indeks · 2 FK · 0 CHECK · ID 1875745985 · son DDL 2008-10-21

İndeksler — `PK__TrainingCampMember` (CampID, CharID) UQ O/Y 2/0

Yerel statik çağıran / başvuran (13) — `dbo._DeleteCharPermanently_NoTX`, `dbo._GetCharTrainingCamp`, `dbo._SMC_DEL_TRAINING_CAMP`, `dbo._SMC_EDIT_TRAINING_CAMP_MEMBER`, `dbo._TRAINING_CAMP_ADDMEMBER`, `dbo._TRAINING_CAMP_CREATE`, `dbo._TRAINING_CAMP_DELCAMP`, `dbo._TRAINING_CAMP_DELMEMBER`, `dbo._TRAINING_CAMP_MEMBER_GRADUATE`, `dbo._TRAINING_CAMP_REFRESHMEMBERSTATUS`, `dbo._TrainingCampRanking`, `dbo._TrainingCamp_FnAddMember`, `dbo._UPDATE_COST`

- **P2 KISIT** — `FK__TrainingCampMember__Char` güvenilir işaretli değil. İhlalleri say, temiz kopyada yeniden doğrula.
- **P2 KISIT** — `FK__TrainingCampMember__TrainingCamp` güvenilir işaretli değil. İhlalleri say, temiz kopyada yeniden doğrula.
- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 FK-IX** — `FK__TrainingCampMember__Char` `CharID` → `dbo._Char` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1955746270"></a>
### `dbo._TrainingCampSubMentorHonorPoint` · P2
0 satır · 0 KiB · 2 sütun · PK CharID · 1 indeks · 1 FK · 0 CHECK · ID 1955746270 · son DDL 2008-10-21

İndeksler — `PK__TrainingCampSubMentorHonorPoint` (CharID) UQ O/Y 1/0

Yerel statik çağıran / başvuran (6) — `dbo._DeleteCharPermanently_NoTX`, `dbo._TRAINING_CAMP_ADDMEMBER`, `dbo._TRAINING_CAMP_CREATE`, `dbo._TRAINING_CAMP_DELCAMP`, `dbo._TRAINING_CAMP_DELMEMBER`, `dbo._TRAINING_CAMP_MEMBER_GRADUATE`

- **P2 KISIT** — `FK__TrainingCampSubMentorHonorPoint__Char` güvenilir işaretli değil. İhlalleri say, temiz kopyada yeniden doğrula.
- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1784445481"></a>
### `dbo._TrijobRanking4WEB` · P3
0 satır · 0 KiB · 9 sütun · PK TrijobType,RankType,Rank · 2 indeks · 0 FK · 0 CHECK · ID 1784445481 · son DDL 2007-06-25

İndeksler — `PK__TrijobRanking4WEB` (TrijobType, RankType, Rank) UQ O/Y ?/? / `IX__TrijobRanking4WEB` (NickName) O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._UpdateTrijobRanking4Web`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1416444170"></a>
### `dbo._TrijobRewards` · İzle
2 satır · 24 KiB · 2 sütun · PK JobType · 1 indeks · 0 FK · 0 CHECK · ID 1416444170 · son DDL 2007-06-25

İndeksler — `PK__TrijobRewards` (JobType) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._AddTrijobReward`, `dbo._UpdateTriangleJobWeekly`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o773577794"></a>
### `dbo._User` · P3
1 satır · 32 KiB · 2 sütun · PK — · 2 indeks · 2 FK · 0 CHECK · ID 773577794 · son DDL 2006-04-07

İndeksler — `IX__User` (UserJID) O/Y 50/1 / `IX__CharID` (CharID) UQ O/Y 65/1

Yerel statik çağıran / başvuran (29) — `ItemChest.DeliverPending`, `ItemChest.Deposit`, `ItemChest.Gift`, `ItemChest.RequestAll`, `ItemChest.RequestClaim`, `ItemChest.RollBook`, `ItemChest.TakeLive`, `dbo.Find_ItemChest`, `dbo.InitializeShardDB`, `dbo.TimItemChest_TNET`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST`, `dbo._AddNewChar`, `dbo._AddNewChar_THINH`, `dbo._ClearAllStaleCharacters`, `dbo._DeleteCharPermanently`, `dbo._DeleteCharPermanently_NoTX`, `dbo._ForceDeleteCharacter`, `dbo._GETJID_BY_CHARNAME`, `dbo._GetChestItem`, `dbo._InsertToChestInfo`, `dbo._QueryCharName`, `dbo._QueryStatics_UserGoldRanking`, `dbo._QueryUserCharByCharName`, `dbo._QueryUserCharByNickName`, `dbo._QueryUserCharByUserID`, `dbo._RestoreCharNameTable`, `dbo._RestoreCharNameTable_Faster`, `dbo._UPDATE_COST`, `dbo.haipao`

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o1714469532"></a>
### `dbo._UserBalance_Nhat` · P3
0 satır · 0 KiB · 2 sütun · PK JID · 1 indeks · 0 FK · 0 CHECK · ID 1714469532 · son DDL 2009-09-23

İndeksler — `PK__UserBalance_Nhat` (JID) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o789577851"></a>
### `dbo._UserOld` · P3
0 satır · 0 KiB · 5 sütun · PK UserJID · 1 indeks · 0 FK · 0 CHECK · ID 789577851 · son DDL 2006-04-07

İndeksler — `PK__UserCharList` (UserJID) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1586469076"></a>
### `dbo._WebShop_SRO_Log` · P3
0 satır · 0 KiB · 6 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1586469076 · son DDL 2009-09-22

İndeksler — `PK__WebShop_SRO_Log` (ID) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o612561616"></a>
### `dbo.Item_Quay_TNET` · P3
24 satır · 16 KiB · 1 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 612561616 · son DDL 2009-11-03

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1186675871"></a>
### `dbo.Tab_DBSafe_CheckState` · P3
1 satır · 16 KiB · 1 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1186675871 · son DDL 2011-07-08

İndeksler — yok

Yerel statik çağıran / başvuran (2) — `dbo.SP_RefSpawnToolLogOff`, `dbo.SP_RefSpawnToolLogin`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1202675928"></a>
### `dbo.Tab_RefAISkill` · P3
319 satır · 40 KiB · 5 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1202675928 · son DDL 2011-07-08

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1218675985"></a>
### `dbo.Tab_RefHive` · İzle
989 satır · 96 KiB · 10 sütun · PK dwHiveID · 1 indeks · 0 FK · 0 CHECK · ID 1218675985 · son DDL 2011-07-08

İndeksler — `PK_Tab_RefHive` (dwHiveID) UQ O/Y 450/0

Yerel statik çağıran / başvuran (7) — `dbo.SP_DeleteRefHive`, `dbo.SP_InsertRefHive`, `dbo.SP_InsertRefNest`, `dbo.SP_UpdateRefHive`, `dbo.SP_UpdateRefNest`, `dbo._CopyNestAndHiveFromDesignDB`, `dbo._GetNPCPosByCodeName`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1234676042"></a>
### `dbo.Tab_RefNest` · İzle
16634 satır · 1216 KiB · 17 sütun · PK dwNestID · 1 indeks · 0 FK · 0 CHECK · ID 1234676042 · son DDL 2011-07-08

İndeksler — `PK_Tab_RefNest` (dwNestID) UQ O/Y 4575/0

Yerel statik çağıran / başvuran (7) — `dbo.SP_DeleteRefHive`, `dbo.SP_DeleteRefNest`, `dbo.SP_InsertRefNest`, `dbo.SP_UpdateRefNest`, `dbo._CopyNestAndHiveFromDesignDB`, `dbo._FillTestClientData`, `dbo._GetNPCPosByCodeName`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1250676099"></a>
### `dbo.Tab_RefRanking_HunterActivity` · P3
0 satır · 0 KiB · 5 sütun · PK Rank · 1 indeks · 0 FK · 0 CHECK · ID 1250676099 · son DDL 2011-07-08

İndeksler — `PK_Tab_RefRanking_HunterActivity` (Rank) UQ O/Y 36/0

Yerel statik çağıran / başvuran (2) — `dbo._UpdateTriangleJobWeekly`, `dbo._UpdateTrijobRanking4Web`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1512444512"></a>
### `dbo.Tab_RefRanking_HunterContribution` · İzle
50 satır · 24 KiB · 4 sütun · PK Rank · 1 indeks · 0 FK · 0 CHECK · ID 1512444512 · son DDL 2007-06-25

İndeksler — `PK_Tab_RefRanking_HunterContribution` (Rank) UQ O/Y 36/0

Yerel statik çağıran / başvuran (2) — `dbo._UpdateTriangleJobWeekly`, `dbo._UpdateTrijobRanking4Web`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1266676156"></a>
### `dbo.Tab_RefRanking_RobberActivity` · P3
0 satır · 0 KiB · 5 sütun · PK Rank · 1 indeks · 0 FK · 0 CHECK · ID 1266676156 · son DDL 2011-07-08

İndeksler — `PK_Tab_RefRanking_RobberActivity` (Rank) UQ O/Y 36/0

Yerel statik çağıran / başvuran (2) — `dbo._UpdateTriangleJobWeekly`, `dbo._UpdateTrijobRanking4Web`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1544444626"></a>
### `dbo.Tab_RefRanking_RobberContribution` · İzle
50 satır · 24 KiB · 4 sütun · PK Rank · 1 indeks · 0 FK · 0 CHECK · ID 1544444626 · son DDL 2007-06-25

İndeksler — `PK_Tab_RefRanking_RobberContribution` (Rank) UQ O/Y 36/0

Yerel statik çağıran / başvuran (2) — `dbo._UpdateTriangleJobWeekly`, `dbo._UpdateTrijobRanking4Web`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1282676213"></a>
### `dbo.Tab_RefRanking_TraderActivity` · P3
0 satır · 0 KiB · 5 sütun · PK Rank · 1 indeks · 0 FK · 0 CHECK · ID 1282676213 · son DDL 2011-07-08

İndeksler — `PK_Tab_RefRanking_TraderActivity` (Rank) UQ O/Y 36/0

Yerel statik çağıran / başvuran (2) — `dbo._UpdateTriangleJobWeekly`, `dbo._UpdateTrijobRanking4Web`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1480444398"></a>
### `dbo.Tab_RefRanking_TraderContribution` · İzle
50 satır · 24 KiB · 4 sütun · PK Rank · 1 indeks · 0 FK · 0 CHECK · ID 1480444398 · son DDL 2007-06-25

İndeksler — `PK_Tab_RefRanking_TraderContribution` (Rank) UQ O/Y 36/0

Yerel statik çağıran / başvuran (2) — `dbo._UpdateTriangleJobWeekly`, `dbo._UpdateTrijobRanking4Web`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1298676270"></a>
### `dbo.Tab_RefSpawnToolVersion` · İzle
1 satır · 24 KiB · 2 sütun · PK dwRefDataVersion · 1 indeks · 0 FK · 0 CHECK · ID 1298676270 · son DDL 2011-07-08

İndeksler — `PK__Tab_RefSpawnTool__0F35FD8B` (dwRefDataVersion) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1314676327"></a>
### `dbo.Tab_RefTactics` · İzle
1901 satır · 328 KiB · 43 sütun · PK dwTacticsID · 1 indeks · 0 FK · 0 CHECK · ID 1314676327 · son DDL 2011-07-08

İndeksler — `PK__Tab_RefTactics__62065FF3` (dwTacticsID) UQ O/Y 1828/5

Yerel statik çağıran / başvuran (5) — `dbo.SP_DeleteRefTactics`, `dbo.SP_InsertRefNest`, `dbo.SP_InsertRefTactics`, `dbo.SP_UpdateRefTactics`, `dbo._GetNPCPosByCodeName`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o644561730"></a>
### `dbo.test_item_TNET` · P3
29 satır · 16 KiB · 2 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 644561730 · son DDL 2009-11-04

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o10339697"></a>
### `ItemChest.Attendance` · İzle
1 satır · 16 KiB · 2 sütun · PK JID,Stamp · 1 indeks · 0 FK · 0 CHECK · ID 10339697 · son DDL 2026-12-14

İndeksler — `PK__Attendan__3F755EFDD0B774CB` (JID, Stamp) UQ O/Y 34/1

Yerel statik çağıran / başvuran (1) — `ItemChest.RollBook`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1917822490"></a>
### `ItemChest.Entry` · P3
7 satır · 32 KiB · 9 sütun · PK ID · 2 indeks · 1 FK · 2 CHECK · ID 1917822490 · son DDL 2026-12-13

İndeksler — `PK__Entry__3214EC274F3B9153` (ID) UQ O/Y 50/11 / `IX_ItemChestEntry_Account` (UserJID, ReceivedAt, ID) O/Y 11/9

5 teslim bekliyor. Eksik satın alma ve tutarsız teslim sonucu sayıları sıfır. Bekleme süresi ayrıca izlenmeli.

Yerel statik çağıran / başvuran (5) — `ItemChest.DeliverPending`, `ItemChest.Deposit`, `ItemChest.RequestAll`, `ItemChest.RequestClaim`, `ItemChest.TakeLive`

- **P3 FK-IX** — `FK__Entry__752C12C5` `UserJID`, `RequestID` → `ItemChest.Purchase` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o2077823060"></a>
### `ItemChest.GiftBatch` · P3
0 satır · 0 KiB · 7 sütun · PK RequestID · 1 indeks · 0 FK · 0 CHECK · ID 2077823060 · son DDL 2026-12-14

İndeksler — `PK__GiftBatc__33A8519AE3C8AD7B` (RequestID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `ItemChest.Gift`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1869822319"></a>
### `ItemChest.Purchase` · İzle
7 satır · 16 KiB · 10 sütun · PK UserJID,RequestID · 1 indeks · 0 FK · 0 CHECK · ID 1869822319 · son DDL 2026-12-14

İndeksler — `PK_ItemChestPurchase` (UserJID, RequestID) UQ O/Y 40/12

Yerel statik çağıran / başvuran (2) — `ItemChest.Deposit`, `ItemChest.GrantReward`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o42339811"></a>
### `ItemChest.RollClaim` · P3
2 satır · 16 KiB · 4 sütun · PK JID,Period,EventID · 1 indeks · 1 FK · 0 CHECK · ID 42339811 · son DDL 2026-12-14

İndeksler — `PK__RollClai__C4C348588BAE39E1` (JID, Period, EventID) UQ O/Y 39/2

Yerel statik çağıran / başvuran (1) — `ItemChest.RollBook`

- **P3 FK-IX** — `FK__RollClaim__046E5655` `JID`, `RequestID` → `ItemChest.Purchase` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o90339982"></a>
### `ItemChest.RollReward` · İzle
10 satır · 16 KiB · 5 sütun · PK EventID,Code · 1 indeks · 0 FK · 3 CHECK · ID 90339982 · son DDL 2026-12-14

İndeksler — `PK__RollRewa__03610DDA836D7AE3` (EventID, Code) UQ O/Y 10/1

Yerel statik çağıran / başvuran (1) — `ItemChest.RollBook`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.
