# GameServer Hataları (`GS-*`)

Toplam `183` `GS-*` hata dokümanı listelenmiştir.

| ID | Alan | Önem | Özet | `OldSro_Project` Konumu |
|---|---|---|---|---|
| `GS-004` | SR_GameServer agent messages | `wrong` | CAgentMsg sends wrong client lists to agents with more than 1019 clients | `SilkroadOnline\Server\SR_GameServer\AgentMsg.cpp:136` |
| `GS-005` | SR_GameServer agent jobs | `minor` | The town return of AJStateChanger keeps the job alive | `SilkroadOnline\Server\SR_GameServer\AsyncJobMgr.cpp:192` |
| `GS-020` | SR_GameServer client configuration | `minor` | Resetting the client configuration does not reset the option records | `SilkroadOnline\Server\SR_GameServer\PCClientConfig.cpp:247` |
| `GS-040` | SR_GameServer reference data | `minor` | A random value of an empty parameter range is 0 instead of the minimum | `SilkroadOnline\Server\SR_GameServer\Formulae.cpp:723`, `SilkroadOnline\Server\SR_GameServer\Formulae.cpp:734` |
| `GS-041` | SR_GameServer reference data | `minor` | The skill level cost uses a stale or uninitialised grade | `SilkroadOnline\Server\SR_GameServer\Formulae.cpp:1267` |
| `GS-100` | SR_GameServer buy-back | `minor` | A refused sale still drops the oldest buy-back item | `SilkroadOnline\Server\SR_GameServer\InstanceItem.cpp:107` |
| `GS-1031` | SR_GameServer AI navigation | `wrong` | CRefBlock::GetPortalPoints returns the current cell ID for an out-of-range cell instead of -1 | `SilkroadOnline\Server\SR_GameServer\RefBlock.cpp:101` |
| `GS-1050` | SR_GameServer AI | `wrong` | AI_GetDirectionSlot divides the angle by 180, so the slot is always 0 and places are handed out in a fixed order | `SilkroadOnline\Server\SR_GameServer\AISquad.cpp:210` |
| `GS-1070` | SR_GameServer AI hive | `minor` | GetSlotValue: a random pick of 0 gives no spawn nest | `SilkroadOnline\Server\SR_GameServer\AIHive.cpp:307` |
| `GS-1071` | SR_GameServer AI hive | `minor` | OnNestLeave clamps a pick % (n+1), so the last nest is chosen twice as often | `SilkroadOnline\Server\SR_GameServer\AIHive.cpp:274` |
| `GS-1073` | SR_GameServer AI hive | `wrong` | UpdateSpawnRate divides by a MaxCount of 0 | `SilkroadOnline\Server\SR_GameServer\AIHive.cpp:352` |
| `GS-1171` | SR_GameServer quest manager | `crash` | sub_580240 erases inside a ++ loop; erasing the last value steps past the end and throws out_of_range | `SilkroadOnline\Server\SR_GameServer\GameServer_2.cpp:159` |
| `GS-1331` | SR_GameServer skills | `wrong` | The party test of the skill areas reads +0x1CB8 of characters that are not players | `SilkroadOnline\Server\SR_GameServer\ZoeZoeRnd.cpp:2633`, `SilkroadOnline\Server\SR_GameServer\ZoeZoeRnd.cpp:5739` |
| `GS-1333` | SR_GameServer skills | `minor` | The stun test of a shield is dead code: any shield keeps 'st' away | `SilkroadOnline\Server\SR_GameServer\ZoeZoeRnd.cpp:3501` |
| `GS-1334` | SR_GameServer skills | `wrong` | The attack rate of an area attack is divided by every target's parameter 57 in turn | `SilkroadOnline\Server\SR_GameServer\ZoeZoeRnd.cpp:3646` |
| `GS-1352` | SR_GameServer skills | `minor` | The MP drain of a 'dmgt' skill is capped by the target's HP instead of its MP | `SilkroadOnline\Server\SR_GameServer\ZoeZoeRnd.cpp:4097` |
| `GS-1354` | SR_GameServer skills | `minor` | A skill with 'reqn' and five used 'reqi' slots never passes the equipment check | `SilkroadOnline\Server\SR_GameServer\ZoeZoeRnd.cpp:357`, `SilkroadOnline\Server\SR_GameServer\ZoeZoeRnd.cpp:1150` (+1) |
| `GS-1390` | SR_GameServer skills | `minor` | A mastery request for several levels charges all of them and raises the mastery by one | `SilkroadOnline\Server\SR_GameServer\ZoeZoeRnd.cpp:7860` |
| `GS-1391` | SR_GameServer skills | `minor` | A recovery status with both 'pmdg' and 'pmdp' never applies 'pmdp' (one shared flag) | `SilkroadOnline\Server\SR_GameServer\ZoeZoeRnd.cpp:7236` |
| `GS-161` | SR_GameServer lobby | `minor` | A duplicated JID at the world exit deletes the other lobby entry and leaks the new one | `SilkroadOnline\Server\SR_GameServer\Lobby.cpp:465` |
| `GS-1610` | SR_GameServer reference data | `minor` | The item option level lookup returns the rows of the nearest lower key (another level or item) for a key without rows | `SilkroadOnline\Server\SR_GameServer\SiegeFortressCommon.cpp:82` |
| `GS-1730` | SR_GameServer guild | `minor` | The guild permission update leaks the list for the master when a pair names an unknown member | `SilkroadOnline\Server\SR_GameServer\Guild.cpp:2227`, `SilkroadOnline\Server\SR_GameServer\Guild.h:129` |
| `GS-1734` | SR_GameServer guild war | `wrong` | The guild war kill notification writes an extra empty string before a name taken from the packet | `SilkroadOnline\Server\SR_GameServer\Guild.cpp:446`, `SilkroadOnline\Server\SR_GameServer\Guild.h:403` |
| `GS-1752` | SR_GameServer training camp | `wrong` | The save-up buff job gets the one-character result of _itoa_s instead of the converted RemainBuffPoint | `SilkroadOnline\Server\SR_GameServer\TrainingCamp.cpp:1198`, `SilkroadOnline\Server\SR_GameServer\TrainingCamp.cpp:2310` (+2) |
| `GS-1753` | SR_GameServer teleport | `wrong` | A refused 0x3833 teleport answer maps an entry result that holds a byte of the packet pointer to the error code | `SilkroadOnline\Server\SR_GameServer\Party.cpp:302` |
| `GS-1770` | SR_GameServer server event | `wrong` | Re-registered ExpUPForPlayers rewards add uninitialised stack values as the exp / SP rates | `SilkroadOnline\Server\SR_GameServer\ServerEvent_Middleman.cpp:988` |
| `GS-1771` | SR_GameServer trade | `minor` | The thief / hunter monster pick never uses the level 1 band | `SilkroadOnline\Server\SR_GameServer\TrijobMgr.cpp:73` |
| `GS-180` | SR_GameServer character data load | `minor` | The binding options of the avatar inventory are selected with the item columns | `SilkroadOnline\Server\SR_GameServer\AsyncQuery_CharDataLoader.cpp:123` |
| `GS-1950` | SR_GameServer navigation | `crash` | The region manager's object value setter has its found / not found test inverted and writes through the end iterator | `JMX_Library\NavMesh_new\RegionManagerBody.cpp:312`, `JMX_Library\NavMesh_new\RegionManagerBody.h:318` |
| `GS-1970` | SR_GameServer navigation | `wrong` | The navmesh builder's triangle corner match joins all nine corner tests with "and" and only matches six equal values | `JMX_Library\NavMesh_new\RTNavMeshObj.cpp:296`, `JMX_Library\NavMesh_new\RTNavMeshObj.cpp:876` (+1) |
| `GS-200` | SR_GameServer database jobs | `minor` | The gold of a trade is logged only when it is negative | `SilkroadOnline\Server\SR_GameServer\AsyncQuery_ItemXChanger.cpp:202` |
| `GS-201` | SR_GameServer database jobs | `minor` | A new COS record gets the maximum HP as its MP | `SilkroadOnline\Server\SR_GameServer\AsyncQuery.cpp:577` |
| `GS-2030` | SR_GameServer events | `minor` | Every event constructor allocates a new event script data object and leaks the previous one | `SilkroadOnline\Server\SR_GameServer\Quest\BasicQuest.cpp:463`, `SilkroadOnline\Server\SR_GameServer\Quest\NormalEvent.cpp:201` (+2) |
| `GS-2050` | SR_GameServer cool times | `wrong` | The world entry cool time packet counts every entry but writes only the entries with a record | `SilkroadOnline\Server\SR_GameServer\CoolTime.cpp:521`, `SilkroadOnline\Server\SR_GameServer\TJ_PenaltyKeeper.h:84` |
| `GS-2053` | SR_GameServer collection book | `minor` | Registering an item uses (and saves into) a theme object released after a failed Init | `SilkroadOnline\Server\SR_GameServer\CollectionBook.cpp:246`, `SilkroadOnline\Server\SR_GameServer\GObjPC.h:234` |
| `GS-2071` | SR_GameServer triggers | `crash` | Events of a trigger that failed to load stay in the layer's event map | `SilkroadOnline\Server\SR_GameServer\GameTriggerAction.cpp:538` |
| `GS-2074` | SR_GameServer siege | `wrong` | The fortress introduction is cached before its statement is posted | `SilkroadOnline\Server\SR_GameServer\SiegeFortressCommon.cpp:928` |
| `GS-2075` | SR_GameServer siege | `wrong` | The saved fortress tax moves on when the tax statement could not be posted | `SilkroadOnline\Server\SR_GameServer\SiegeFortressCommon.cpp:796` |
| `GS-2150` | SR_GameServer navmesh | `wrong` | A dungeon block's circles never stop a move without x extent (vertical line skipped) | `JMX_Library\NavMesh_new\RTNavMeshDungeon.cpp:58` |
| `GS-2151` | SR_GameServer navmesh | `minor` | CJArchiveFm::Refill can leave fewer bytes buffered than the caller reads | `JMX_Library\GFXFileManager\JArchiveFm.cpp:101` |
| `GS-2170` | SR_GameServer trigger | `wrong` | A layer's variable lookup swaps the "Layer" and "Trigger" scopes | `SilkroadOnline\Server\SR_GameServer\EventArg.cpp:92`, `SilkroadOnline\Server\SR_GameServer\EventArg.h:69` |
| `GS-2172` | SR_GameServer trigger | `wrong` | A game world's own variables are looked up by the scope string, not the name | `SilkroadOnline\Server\SR_GameServer\GameWorld.cpp:842` |
| `GS-220` | SR_GameServer database jobs | `minor` | AQ_BindOptionWithItem binds two parameters to a statement with one marker | `SilkroadOnline\Server\SR_GameServer\AsyncQuery_BindOptionWithItem.cpp:113`, `SilkroadOnline\Server\SR_GameServer\AsyncQuery_BindOptionWithItem.cpp:145` |
| `GS-2230` | SR_GameServer item | `wrong` | A set that falls below two items takes the bonus group of the set before it | `SilkroadOnline\Server\SR_GameServer\BattleArenaInfoFlag.cpp:1908` |
| `GS-230` | SR_GameServer database jobs | `wrong` | AQ_QuestDataManager always passes operation 0 to _quest_manage | `SilkroadOnline\Server\SR_GameServer\AsyncQuery_QuestDataManager.cpp:29` |
| `GS-2332` | SR_GameServer siege | `wrong` | The siege quest reward goes to the killer when the top attacker is offline | `SilkroadOnline\Server\SR_GameServer\SiegeFortressMgr.cpp:778` |
| `GS-2333` | SR_GameServer event daemon | `minor` | The height step of the event daemon monster spawn has no effect | `SilkroadOnline\Server\SR_GameServer\EventDaemon_Action.cpp:377` |
| `GS-2352` | SR_GameServer siege | `minor` | A stone state with 0 damage is treated as missing | `SilkroadOnline\Server\SR_GameServer\SiegeFortressMgr.cpp:2272` |
| `GS-2430` | SR_GameServer quest scripts | `wrong` | QNO_WC_SOLDIER_SO_1 looks the chosen reward item up by the quest ID | `SilkroadOnline\Server\SR_GameServer\Quest\QNO_WC_SOLDIER_SO_1.cpp:197` |
| `GS-2451` | SR_GameServer NavMesh_new | `minor` | NavMesh builder segment test misses collinear overlaps | `JMX_Library\NavMesh_new\RTNavMeshObj.cpp:117`, `JMX_Library\NavMesh_new\RTNavMeshObj.h:206` |
| `GS-2455` | SR_GameServer quest scripts | `wrong` | Quest reward choice looks up the item by the quest ID (find); the chosen item is not marked | `SilkroadOnline\Server\SR_GameServer\Quest\QNO_WC_PRIEST3_1.cpp:294`, `SilkroadOnline\Server\SR_GameServer\Quest\QSP_ALL_POTION_1.cpp:472` (+2) |
| `GS-2461` | SR_GameServer quest scripts | `wrong` | Quest start check uses a stale index for the "any quest done" list | `SilkroadOnline\Server\SR_GameServer\Quest\BasicQuest.cpp:3256`, `SilkroadOnline\Server\SR_GameServer\Quest\QTUTORIAL2_EU_1.cpp:214` |
| `GS-2470` | SR_GameServer timed jobs | `minor` | Premium ticket start never removes the minute parameters | `SilkroadOnline\Server\SR_GameServer\TJ_PremiumKeeper.cpp:249` |
| `GS-2471` | SR_GameServer game worlds | `minor` | Roc top layer data starts with uninitialised high DWORDs | `SilkroadOnline\Server\SR_GameServer\GameWorld_Siege.cpp:957` |
| `GS-2510` | SR_GameServer trijob | `wrong` | Contribution offset: decreases ignored, overflow past the cap adds twice | `SilkroadOnline\Server\SR_GameServer\TrijobMgr.cpp:498` |
| `GS-2590` | SR_GameServer guild | `wrong` | Hostile war list writes a bare DWORD 0 for an unknown other guild | `SilkroadOnline\Server\SR_GameServer\Guild.cpp:1846` |
| `GS-2591` | SR_GameServer triggers | `wrong` | Hive kill condition keeps the spawn slot of the first layer for good | `SilkroadOnline\Server\SR_GameServer\GameTriggerCondition_2.cpp:364` |
| `GS-2690` | SR_GameServer rent items | `minor` | Rent meter time always takes the first value of the rent row | `SilkroadOnline\Server\ServerCommon\ReferenceData.cpp:2464`, `SilkroadOnline\Server\ServerCommon\ReferenceData.h:472` |
| `GS-2730` | SR_GameServer shop | `wrong` | Goods list cached per _RefShop ID is shared between shop groups and emptied by any shop | `SilkroadOnline\Server\ServerCommon\ShopApp.cpp:248`, `SilkroadOnline\Server\ServerCommon\ShopApp.h:101` (+1) |
| `GS-2731` | SR_GameServer shop | `wrong` | Yearly stock period rebuilt with the day of the month as the hour | `SilkroadOnline\Server\SR_GameServer\GPackageItem.cpp:848`, `SilkroadOnline\Server\SR_GameServer\GPackageItem.h:249` |
| `GS-2732` | SR_GameServer shop | `minor` | Failed rent info frees the item record into table 0x34 and leaks the item copy | `SilkroadOnline\Server\SR_GameServer\GPackageItem.cpp:1260`, `SilkroadOnline\Server\SR_GameServer\GPackageItem.h:291` |
| `GS-2733` | SR_GameServer shop | `minor` | Gold reason of a shop purchase has uninitialised upper bytes | `SilkroadOnline\Server\SR_GameServer\GPackageItem.cpp:1033` |
| `GS-2790` | SR_GameServer training camp | `minor` | Manager Clear / Reload empty the camp map without deleting the camps | `SilkroadOnline\Server\SR_GameServer\TrainingCamp.cpp:1047`, `SilkroadOnline\Server\SR_GameServer\TrainingCamp.cpp:1061` |
| `GS-2930` | SR_GameServer item drop | `wrong` | The magic options of an assigned monster drop all go into the same parameter slot | `SilkroadOnline\Server\ServerCommon\RefItemDrop.cpp:329` |
| `GS-2931` | SR_GameServer schedule | `minor` | The running copy of an ended game schedule job deletes its own NULL instance and leaks | `SilkroadOnline\Server\SR_GameServer\GameSJ_TempleOfSelkisAndNeithGate.cpp:852` |
| `GS-3070` | SR_GameServer instance world | `wrong` | The wicket deletes the instance world row with the world key DWORD as WorldID, so layered rows stay | `SilkroadOnline\Server\SR_GameServer\BoxOffice.cpp:462` |
| `GS-3071` | SR_GameServer siege fortress | `wrong` | Any guild member without an alliance passes the owner check of the fortress dungeon answer | `SilkroadOnline\Server\SR_GameServer\SiegeFortressMgr.cpp:2588` |
| `GS-3072` | SR_GameServer Roc world | `minor` | The Tahomet Roc of the Roc front spawns with an uninitialised place WORD | `SilkroadOnline\Server\SR_GameServer\GameWorld_Siege.cpp:777` |
| `GS-3073` | SR_GameServer Roc world | `minor` | The Roc top escape notice indexes its minute table without a bound | `SilkroadOnline\Server\SR_GameServer\GameWorld_Siege.cpp:1217` |
| `GS-3074` | SR_GameServer Roc world | `minor` | A non-spirit death in the Roc top writes the layer value RocTop_ | `SilkroadOnline\Server\SR_GameServer\GameWorld_Siege.cpp:1280` |
| `GS-311` | SR_GameServer transactions | `wrong` | The training camp failure of a wait response loses the high byte of the error | `SilkroadOnline\Server\SR_GameServer\Transaction.cpp:2231` |
| `GS-3110` | SR_GameServer trigger | `minor` | a trigger bound twice to a game world leaks | `SilkroadOnline\Server\SR_GameServer\GameTriggerAction.cpp:425` |
| `GS-312` | SR_GameServer transactions | `wrong` | Game server transactions never time out | `SilkroadOnline\Server\SR_GameServer\OverlappedJobMgr.cpp:34` |
| `GS-3131` | SR_GameServer monster drops | `minor` | an accessory skips MATTR_NOT_REPARABLE and draws one more item | `SilkroadOnline\Server\ServerCommon\RefItemDrop.cpp:904` |
| `GS-3311` | SR_GameServer skill | `minor` | The attack link tick clears the target ID of the first target block instead of the second | `SilkroadOnline\Server\SR_GameServer\skill\SkillGlobal.cpp:1728` |
| `GS-3312` | SR_GameServer skill | `minor` | The parasite spread reads the party (+0x1CB8) of a non-player caster | `SilkroadOnline\Server\SR_GameServer\skill\SkillGlobal.cpp:1501` |
| `GS-333` | SR_GameServer open market | `wrong` | A partly failed receipt leaves goods marked as received | `SilkroadOnline\Server\SR_GameServer\OpenMarketMgr.cpp:536` |
| `GS-3372` | SR_GameServer siege | `minor` | The structure update answer sends an empty packet for an unknown value | `SilkroadOnline\Server\SR_GameServer\SiegeFortressCommon.cpp:4711` |
| `GS-3395` | SR_GameServer battle arena | `minor` | The arena registration indexes the open state table with the client's kind unchecked | `SilkroadOnline\Server\SR_GameServer\BattleArenaInfoFlag.cpp:2134`, `SilkroadOnline\Server\SR_GameServer\BattleArenaInfoFlag.h:75` |
| `GS-3410` | SR_GameServer schedule | `crash` | the 0x34FE handler reads a NULL packet raw through CMassiveMsg::Read (unreachable) | `SilkroadOnline\Server\SR_GameServer\GameSJ_TempleOfSelkisAndNeithGate.cpp:892` |
| `GS-3650` | SR_GameServer navmesh | `wrong` | The dungeon mesh loader ignores the result of the dungeon file load | `JMX_Library\NavMesh_new\MapLoader.cpp:756`, `JMX_Library\NavMesh_new\MapLoader.h:310` |
| `GS-3652` | SR_GameServer navmesh | `crash` | The terrain loader dereferences a missing object instance | `JMX_Library\NavMesh_new\RTNavMeshTerrain.cpp:448` |
| `GS-3670` | SR_GameServer quest script | `crash` | unknown quest IDs make the quest script functions use an argument as the quest pointer | `SilkroadOnline\Server\SR_GameServer\Quest\NormalEvent.cpp:898`, `SilkroadOnline\Server\SR_GameServer\Quest\QuestBase.cpp:120` (+1) |
| `GS-3671` | SR_GameServer quest script | `wrong` | LuaGetQuestAchievementCount pushes the quest ID instead of the count | `SilkroadOnline\Server\SR_GameServer\Quest\QuestBase.cpp:474` |
| `GS-3673` | SR_GameServer quest | `wrong` | kind-9 missions are built but never pushed into m_vecMission | `SilkroadOnline\Server\SR_GameServer\Quest\BasicQuest.cpp:4076` |
| `GS-3674` | SR_GameServer quest | `minor` | the block mission NPC list (LuaInsertMissionNPC) is not emptied after the copy | `SilkroadOnline\Server\SR_GameServer\Quest\BasicQuest.cpp:4197` |
| `GS-3676` | SR_GameServer quest | `minor` | each CBasicQuest constructor re-registers the script functions and leaks the previous quest script data | `SilkroadOnline\Server\SR_GameServer\Quest\BasicQuest.cpp:3910` |
| `GS-3692` | SR_GameServer quest | `wrong` | the QEV_ALL_BASIC dialog missions list NPC_EU_POTION twice and miss NPC_WC_POTION | `SilkroadOnline\Server\SR_GameServer\Quest\QuestTemplates.h:1212` |
| `GS-3694` | SR_GameServer quest missions | `minor` | the catch-monster mission clears its done bit only for mission 0 | `SilkroadOnline\Server\SR_GameServer\Quest\BasicQuest.cpp:5007` |
| `GS-3695` | SR_GameServer quest missions | `minor` | the talisman mission tests bit 0 instead of its own bit | `SilkroadOnline\Server\SR_GameServer\Quest\BasicQuest.cpp:5076` |
| `GS-371` | SR_GameServer trades | `wrong` | DealIt stops in the middle of a trade and keeps what it moved | `SilkroadOnline\Server\SR_GameServer\TradeMgr.cpp:671`, `SilkroadOnline\Server\SR_GameServer\TradeMgr.cpp:693` |
| `GS-3711` | SR_GameServer quest scripts | `wrong` | QSP_ALL_POTION_2 takes the herbs but only dry-runs the potions | `SilkroadOnline\Server\SR_GameServer\Quest\QSP_ALL_POTION_1.cpp:285`, `SilkroadOnline\Server\SR_GameServer\Quest\QSP_ALL_POTION_2.cpp:246` |
| `GS-3712` | SR_GameServer quest scripts | `minor` | QSP_ALL_POTION_2 exchanges reward group 0, which is never loaded | `SilkroadOnline\Server\SR_GameServer\Quest\QSP_ALL_POTION_2.cpp:511` |
| `GS-373` | SR_GameServer trades | `wrong` | A close by an object that is no side deletes the trade but not the trade state | `SilkroadOnline\Server\SR_GameServer\TradeMgr.cpp:789` |
| `GS-3730` | SR_GameServer quest scripts | `wrong` | LuaSetStep reads the quest ID twice and stores it as the step | `SilkroadOnline\Server\SR_GameServer\Quest\QuestBase.cpp:1941` |
| `GS-3731` | SR_GameServer quest scripts | `minor` | LuaQuestChk returns two results without pushing them | `SilkroadOnline\Server\SR_GameServer\Quest\QuestBase.cpp:1691` |
| `GS-3750` | SR_GameServer quests | `minor` | QNO_RM_OLDWOMAN_2 switches the completion chat of the quest object for every player | `SilkroadOnline\Server\SR_GameServer\Quest\QNO_RM_OLDWOMAN_2.cpp:127` |
| `GS-3751` | SR_GameServer quests | `wrong` | The kind-11 time mission of QNO_RM_OLDWOMAN_2 is smaller than the mission handler reads | `SilkroadOnline\Server\SR_GameServer\Quest\QNO_RM_OLDWOMAN_2.cpp:30` |
| `GS-3752` | SR_GameServer quests | `minor` | QNO_EU_EASTEU_14_1 shows the "cannot pay" text of QNO_EU_IVY_1 | `SilkroadOnline\Server\SR_GameServer\Quest\QNO_EU_EASTEU_14_1.cpp:161`, `SilkroadOnline\Server\SR_GameServer\Quest\QNO_EU_GENERAL_1.cpp:139` |
| `GS-3753` | SR_GameServer quests | `wrong` | QNO_EU_IVY_1 closes its fetch menu at once | `SilkroadOnline\Server\SR_GameServer\Quest\QNO_EU_IVY_1.cpp:350` |
| `GS-3754` | SR_GameServer quests | `minor` | QNO_EU_IVY_3 leaves the reward menu open without the proof item | `SilkroadOnline\Server\SR_GameServer\Quest\QNO_EU_IVY_3.cpp:732` |
| `GS-3790` | SR_GameServer quests | `minor` | LuaGetInsDungeon stores the player object address in the quest data | `SilkroadOnline\Server\SR_GameServer\Quest\QuestBase.cpp:1232` |
| `GS-3811` | SR_GameServer quests | `wrong` | LuaNpcMethodCanAchieveEvent gives the NPC a stack buffer address as its talk menu title | `SilkroadOnline\Server\SR_GameServer\Quest\NormalEvent.cpp:1579` |
| `GS-3813` | SR_GameServer quests | `wrong` | CQNO_CH_BIGMAN_1 page 3 tests a stale stack value, not the AddItem_EXT result | `SilkroadOnline\Server\SR_GameServer\Quest\QNO_CH_BIGMAN_1.cpp:259` |
| `GS-382` | SR_GameServer log builder | `minor` | The item log serial of some operations is the BOOL of IsTeleportGate | `SilkroadOnline\Server\SR_GameServer\Transaction.cpp:1202`, `SilkroadOnline\Server\SR_GameServer\Transaction.cpp:1208` |
| `GS-3831` | SR_GameServer quest | `crash` | CQNO_CA_THIEF_2's full-inventory path writes page 150 into the mission handler vector (corrupts a handler pointer) | `SilkroadOnline\Server\SR_GameServer\Quest\QNO_CA_THIEF_2.cpp:222` |
| `GS-3832` | SR_GameServer quest | `wrong` | CQNO_CA_WAREHOUSE_2's full-inventory path writes page 150 into the saved quest data and reads the NPC index from the handler object | `SilkroadOnline\Server\SR_GameServer\Quest\QNO_CA_WAREHOUSE_2.cpp:308` |
| `GS-3850` | SR_GameServer quest | `minor` | CQNO_CA_GORIA_6's hand-in swaps the step and the seconds: the timer runs on and sends the time-over text | `SilkroadOnline\Server\SR_GameServer\Quest\QNO_CA_THIEF_2.cpp:331`, `SilkroadOnline\Server\SR_GameServer\Quest\QuestScriptUtil.h:665` |
| `GS-3851` | SR_GameServer quest | `minor` | CQNO_CA_GORIA_6's talk enters the pay path with a reward key or the item instead of both | `SilkroadOnline\Server\SR_GameServer\Quest\QNO_CA_THIEF_2.cpp:340` |
| `GS-3852` | SR_GameServer quest | `minor` | CQNO_TQ_BAEKRYOUNG_16's lost-COS slot (folded with BAEKRYOUNG_14) compares BAEKRYOUNG_14's COS name | `SilkroadOnline\Server\SR_GameServer\Quest\QNO_TQ_BAEKRYOUNG_16.cpp:2142`, `SilkroadOnline\Server\SR_GameServer\Quest\QuestScriptUtil.h:2096` |
| `GS-3853` | SR_GameServer quest | `minor` | QEV_WINTER_EVENT_2009's talk shows the "not enough" page and goes on to the exchange (several menus) | `SilkroadOnline\Server\SR_GameServer\Quest\QEV_WINTER_EVENT_2009.cpp:673` |
| `GS-3854` | SR_GameServer quest | `minor` | CQEV_PANDORA_BOX_100LV lists level 28 twice; the second monster is never used | `SilkroadOnline\Server\SR_GameServer\Quest\QEV_WINTER_EVENT_2009.cpp:1011` |
| `GS-3870` | SR_GameServer quest | `minor` | QNO_EU_HWAN_1_1 shows the "no job" text of QNO_CH_HWAN_1_1 | `SilkroadOnline\Server\SR_GameServer\Quest\QNO_EU_HWAN_1_1.cpp:292` |
| `GS-3871` | SR_GameServer quest | `wrong` | QNO_EU_HWAN_1_4_1 reacts to every item but the fetch item | `SilkroadOnline\Server\SR_GameServer\Quest\QHwan141.h:31`, `SilkroadOnline\Server\SR_GameServer\Quest\QHwan141.inl:359` (+1) |
| `GS-3873` | SR_GameServer quest | `minor` | QNO_RM_SLAVE2_2 shows the text code SN_TALK_RM_SLAVE2_2_05 | `SilkroadOnline\Server\SR_GameServer\Quest\QNO_RM_SLAVE2_2.cpp:178` |
| `GS-3890` | SR_GameServer quest | `minor` | QNO_WC_POTION_4 accepts with the text of QNO_WC_POTION_3 | `SilkroadOnline\Server\SR_GameServer\Quest\QNO_WC_POTION_4.cpp:145` |
| `GS-3891` | SR_GameServer quest | `minor` | QNO_KT_SMITH_2 checks the quest data of quest ID 42 when it reopens QNO_KT_SMITH_3 | `SilkroadOnline\Server\SR_GameServer\Quest\QNO_KT_SMITH_3.cpp:532` |
| `GS-3892` | SR_GameServer quest | `minor` | The Qin-Shi tomb treasure boxes skip the key check when FindEmptySlotNum gives 0 or 1 | `SilkroadOnline\Server\SR_GameServer\Quest\QEVChinsBox.inl:58` |
| `GS-3930` | SR_GameServer quest | `wrong` | QTUTORIAL2_EU_5 gives the step weapon twice on the accepted page | `SilkroadOnline\Server\SR_GameServer\Quest\QTutorial2Step5.h:15`, `SilkroadOnline\Server\SR_GameServer\Quest\QTUTORIAL2_EU_5.h:14` (+1) |
| `GS-394` | SR_GameServer movers | `wrong` | The destination mover compares angles without wrapping them | `SilkroadOnline\Server\SR_GameServer\GObjMoverByDest.cpp:135` |
| `GS-3970` | SR_GameServer quest | `wrong` | The TQ OnDeadForGeneral4 handlers attach the teleport inside the user loop | `SilkroadOnline\Server\SR_GameServer\Quest\QuestTemplates.h:2276` |
| `GS-3972` | SR_GameServer quest | `wrong` | The TQ four-general OnUpdate keeps its all-dead flag in _MobKillTime | `SilkroadOnline\Server\SR_GameServer\Quest\QuestTemplates.h:2031` |
| `GS-3974` | SR_GameServer quest | `wrong` | QNO_TQ_BAEKRYEOUNG_14 OnUpdate adds the elapsed time to the next sweep time | `SilkroadOnline\Server\SR_GameServer\Quest\QNO_TQ_BAEKRYOUNG_16.cpp:274`, `SilkroadOnline\Server\SR_GameServer\Quest\QNO_TQ_BAEKRYOUNG_16.cpp:343` (+2) |
| `GS-3975` | SR_GameServer quest | `wrong` | QNO_TQ_BAEKRYEOUNG_14 OnUpdate time-out messages the player once per user | `SilkroadOnline\Server\SR_GameServer\Quest\QNO_TQ_BAEKRYOUNG_16.cpp:276`, `SilkroadOnline\Server\SR_GameServer\Quest\QNO_TQ_BAEKRYOUNG_16.cpp:415` (+2) |
| `GS-3992` | SR_GameServer quest | `wrong` | QNO_TQ_BAEKRYOUNG_17 OnDeadForWhiteSnake counts the dungeon stage and attaches the teleport once per user | `SilkroadOnline\Server\SR_GameServer\Quest\QNO_TQ_BAEKRYOUNG_16.cpp:2295`, `SilkroadOnline\Server\SR_GameServer\Quest\QNO_TQ_BAEKRYOUNG_16.cpp:2366` |
| `GS-3993` | SR_GameServer quest | `wrong` | QNO_TQ_BAEKRYOUNG_17 OnUpdate takes the all-dead flag for a kill and moves the party on | `SilkroadOnline\Server\SR_GameServer\Quest\QNO_TQ_BAEKRYOUNG_16.cpp:2521`, `SilkroadOnline\Server\SR_GameServer\Quest\QNO_TQ_BAEKRYOUNG_16.cpp:2648` |
| `GS-3995` | SR_GameServer quest | `wrong` | The Hwan soldier OnUpdate end check stops at the first user that keeps the instance | `SilkroadOnline\Server\SR_GameServer\Quest\QuestTemplates.h:845`, `SilkroadOnline\Server\SR_GameServer\Quest\QuestTemplates.h:964` |
| `GS-410` | SR_GameServer skill objects | `wrong` | An area buff target in a far region keeps the buff | `SilkroadOnline\Server\SR_GameServer\GSkillObject.cpp:231` |
| `GS-4120` | SR_GameServer siege | `minor` | The forged item insert log passes the 64-bit character ID for one %d | `SilkroadOnline\Server\SR_GameServer\SiegeFortressCommon.cpp:1037` |
| `GS-430` | SR_GameServer items | `minor` | The silk pet rent time of the summoner item drops the seconds | `SilkroadOnline\Server\SR_GameServer\GItemCOSSummoner.cpp:174` |
| `GS-450` | SR_GameServer expendable items | `minor` | The potion recovery queues an HP potion at full HP, an MP potion only below the maximum | `SilkroadOnline\Server\SR_GameServer\GItemExpendable.cpp:414` |
| `GS-471` | SR_GameServer reference data | `wrong` | The value list lookup checks the wrong index (last entry never returned, index 0 throws) | `SilkroadOnline\Server\SR_GameServer\GItemExpendable.cpp:3561` |
| `GS-473` | SR_GameServer expendable items | `wrong` | The BFI1 notice reads a byte past the data stream | `SilkroadOnline\Server\SR_GameServer\GItemExpendable.cpp:3110` |
| `GS-490` | SR_GameServer characters | `wrong` | Slot 316 returns inside the bit 1 block, so the position notice of a player is never sent | `SilkroadOnline\Server\SR_GameServer\GObjChar.cpp:633` |
| `GS-491` | SR_GameServer characters | `wrong` | The turn-based party share stalls on a member that is not on this game server | `SilkroadOnline\Server\SR_GameServer\GObjChar.cpp:1814` |
| `GS-510` | SR_GameServer automatic commands | `minor` | The second handler call of Update tests only kind > 5, so kind 0 would call the request time (latent) | `SilkroadOnline\Server\SR_GameServer\GCharAutoCommandActor.cpp:468` |
| `GS-511` | SR_GameServer automatic commands | `wrong` | A skill range of exactly 10 is not added to the command ranges | `SilkroadOnline\Server\SR_GameServer\GCharAutoCommandActor.cpp:140` |
| `GS-514` | SR_GameServer character messages | `wrong` | The move answer compares the direction with the destination position | `SilkroadOnline\Server\SR_GameServer\GObjChar_2.cpp:200` |
| `GS-515` | SR_GameServer character messages | `wrong` | The alliance chat text is not cut to 128 characters | `SilkroadOnline\Server\SR_GameServer\GObjChar_2.cpp:616` |
| `GS-516` | SR_GameServer character messages | `wrong` | "@ResetQuestData" only calls the GM check; nothing is reset | `SilkroadOnline\Server\SR_GameServer\GObjChar_2.cpp:452` |
| `GS-550` | SR_GameServer storage | `wrong` | FindItemByDBID returns the last item of the range when nothing matches | `SilkroadOnline\Server\SR_GameServer\GStorageOP.cpp:347` |
| `GS-553` | SR_GameServer objects | `minor` | CanBorrow (slot 51) tests the flag bit 0x8 that the reference loader never sets | `SilkroadOnline\Server\SR_GameServer\GameWorldContextEX.cpp:592` |
| `GS-590` | SR_GameServer NPCs | `wrong` | Chat by proxy sends the BYTE arguments (kinds 4 / 5) as kind 3, a WORD | `SilkroadOnline\Server\SR_GameServer\GObjNPC.cpp:336` |
| `GS-592` | SR_GameServer NPCs | `minor` | The gacha log names the win reward's item after a lose | `SilkroadOnline\Server\SR_GameServer\GObjNPCNPC.cpp:463` |
| `GS-611` | SR_GameServer reference data | `minor` | The gacha codes "LOSE" and "WIN" are tested as prefixes | `SilkroadOnline\Server\SR_GameServer\GObjNPCNPC.cpp:1213`, `SilkroadOnline\Server\SR_GameServer\GObjNPCNPC.cpp:1219` |
| `GS-631` | SR_GameServer COS | `wrong` | A pet may give a picked item to a dead or far-away party member | `SilkroadOnline\Server\SR_GameServer\GObjCOS_Pet.cpp:416` |
| `GS-671` | SR_GameServer player | `wrong` | The camp buff list of the world entry counts other slots than its count | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:2893` |
| `GS-674` | SR_GameServer player | `wrong` | Taking off a weapon swaps the base values of the parameters 35 and 36 | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:4579` |
| `GS-675` | SR_GameServer player | `wrong` | An overflowing skill point gain sets the skill points to 0 | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:5138` |
| `GS-691` | SR_GameServer player | `minor` | The level-up loop compares the row offset with 0x1B6, never reached | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:5409` |
| `GS-692` | SR_GameServer player | `minor` | The type filter of the interaction NPC is half uninitialised | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:6210` |
| `GS-693` | SR_GameServer player | `wrong` | The new guild ID of a player is stored without a dirty bit | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:7215` |
| `GS-694` | SR_GameServer player | `wrong` | The failed package item job is read at the update offset of another job | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:6452` |
| `GS-695` | SR_GameServer player | `wrong` | A changed nick name is not added to the name map | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:1145` |
| `GS-696` | SR_GameServer player | `wrong` | The WORD of a package result is compared with two 32-bit codes | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:1357` |
| `GS-697` | SR_GameServer player | `wrong` | The out-of-stock error of a package purchase is cut to a byte | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:1474` |
| `GS-712` | SR_GameServer player | `wrong` | AddItem_EXT for a pet stacks the items in the player's inventory | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:9083` |
| `GS-732` | SR_GameServer tokens | `wrong` | A token search that finds nothing keeps the stacks of the last search | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:10929` |
| `GS-733` | SR_GameServer teleport | `wrong` | The cart distance of a teleport can come from an unset vector | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:11291` |
| `GS-734` | SR_GameServer teleport | `wrong` | A refused instance world is answered with the error code 1 | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:11605` |
| `GS-736` | SR_GameServer teleport | `wrong` | A spawn teleport checks the last link when none starts an instance world | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:11560` |
| `GS-771` | SR_GameServer enchant | `wrong` | The magic stone assimilation always changes magic parameter 0 | `SilkroadOnline\Server\SR_GameServer\Enchant_EnchantAvatarItem.cpp:506` |
| `GS-772` | SR_GameServer enchant | `wrong` | The magic stone assimilation can pick an attribute index past the item's attributes | `SilkroadOnline\Server\SR_GameServer\Enchant_EnchantAvatarItem.cpp:507` |
| `GS-773` | SR_GameServer enchant | `minor` | The shield's PDStr / MDInt are logged without their fraction | `SilkroadOnline\Server\SR_GameServer\Enchant.cpp:331` |
| `GS-774` | SR_GameServer enchant | `wrong` | A magic assimilation is refused on an item whose parameters are full | `SilkroadOnline\Server\SR_GameServer\Enchant.cpp:216` |
| `GS-792` | SR_GameServer enchant | `wrong` | A weapon socket stone fits every item with TypeID4 3 .. 15 | `SilkroadOnline\Server\SR_GameServer\Enchant_SocketMaker.cpp:109` |
| `GS-793` | SR_GameServer enchant | `minor` | The socket stone inserter reseeds the global random generator | `SilkroadOnline\Server\SR_GameServer\Enchant_SocketMaker.cpp:418` |
| `GS-813` | SR_GameServer make-stuff | `wrong` | The equipment resolution request lets avatar items through | `SilkroadOnline\Server\SR_GameServer\MakeStuff_ResolveEquip.cpp:653` |
| `GS-831` | SR_GameServer teleport | `minor` | The relayed teleport also answers 0xB05A {2, 1} after posting 0x7CE6 | `SilkroadOnline\Server\SR_GameServer\Object\GObjPC_MsgHandler.cpp:4348` |
| `GS-832` | SR_GameServer stall | `minor` | A blocked stall visit is answered with 0xB0B1 instead of 0xB0B3 | `SilkroadOnline\Server\SR_GameServer\Object\GObjPC_MsgHandler.cpp:5228` |
| `GS-833` | SR_GameServer party | `minor` | A party invite refused by the party manager is answered with 0xB060 instead of 0xB062 | `SilkroadOnline\Server\SR_GameServer\Object\GObjPC_MsgHandler.cpp:4567` |
| `GS-834` | SR_GameServer guild | `minor` | Guild disband answers its first 3 refusals with the kick answer 0xB0F4 | `SilkroadOnline\Server\SR_GameServer\Object\GObjPC_MsgHandler.cpp:4846` |
| `GS-850` | SR_GameServer training camp | `minor` | Camp request 0xB471 answers the refusals of its check with 0xB470 | `SilkroadOnline\Server\SR_GameServer\Object\GObjPC_MsgHandler.cpp:6014` |
| `GS-851` | SR_GameServer training camp | `minor` | The camp leave refusal 0x6821 is answered with 0xB473 | `SilkroadOnline\Server\SR_GameServer\Object\GObjPC_MsgHandler.cpp:6137` |
| `GS-872` | SR_GameServer event daemon | `minor` | EDA_SpawnGObj writes the field at +0x270 as a BYTE but reads it as a DWORD | `SilkroadOnline\Server\SR_GameServer\EDA_ShowMsg.cpp:82` |
| `GS-873` | SR_GameServer storage | `wrong` | The cart range check of a specialty pick-up measures a zero vector and never fails | `SilkroadOnline\Server\SR_GameServer\GObjPC_StorageManipulator.cpp:1027` |
| `GS-874` | SR_GameServer storage | `wrong` | A dead or other-world party member can stay the receiver of a shared pick-up when last in the rotation | `SilkroadOnline\Server\SR_GameServer\GObjPC_StorageManipulator.cpp:1055` |
| `GS-877` | SR_GameServer storage | `wrong` | A failed 0x20 / 0x21 post rolls back the chest gold instead of the guild chest gold | `SilkroadOnline\Server\SR_GameServer\Object\GObjPC_MsgHandler.cpp:1933`, `SilkroadOnline\Server\SR_GameServer\Object\GObjPC_MsgHandler.cpp:2673` |
| `GS-890` | SR_GameServer combat | `minor` | The player's slot 307 trade-state switch has no case for the open market search | `SilkroadOnline\Server\SR_GameServer\GObjPC_2.cpp:327` |
| `GS-894` | SR_GameServer combat | `minor` | The COS refuses an out-of-sight target without writing the error code | `SilkroadOnline\Server\SR_GameServer\GObjPC_2.cpp:1832` |
| `GS-930` | SR_GameServer regions | `wrong` | CMsgBlock::SendToLayerPCs with layer 0xFFFF stops at the first layer without players | `SilkroadOnline\Server\SR_GameServer\WorldLayerObjContainer.cpp:774` |
| `GS-971` | SR_GameServer AI | `minor` | AI::CTactics::GetWanderDirection uses the Z component of the owner's direction as its angle | `SilkroadOnline\Server\SR_GameServer\AITactics_ExtRoutine.cpp:630` |
| `GS-991` | SR_GameServer AI | `wrong` | AI action 9 tests GetHPGrade() >= 0, always true, so monsters never call for help | `SilkroadOnline\Server\SR_GameServer\AITactics_ExtRoutine.cpp:1755` |
