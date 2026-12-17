# Birleştirme ve saklama adayları

[Ana rapor](README.md) · Tek başına bu listeden silme kararı verilmemeli. Önce SQL Agent işleri, dış istemciler, şema çözümlemesi ve izinler karşılaştırılmalı. Kopya bir giriş noktası gerekiyorsa aynı sözleşmeyle ortak uygulamaya yönlendirilmeli.

## Benzer indeks

- [SR_R_Shard1.dbo._RefShopObject](SR_R_Shard1_U.md#o999726664) — `IX__RefShopObject_1 / IX__RefShopObject`. İki tekil indeks de CodeName128 üzerinde. Kısıt sahipliğini ve indeks adıyla verilen ipuçlarını kontrol et.

## Aynı veritabanında eşleşen 17 prosedür grubu

CREATE PROC adı ve yorumlar çıkarıldı. Sabitler korundu. Eşleşme davranış eşdeğerliği garantisi vermez. Farklı veritabanlarındaki sürümler kopya kabul edilmedi.

- SRO_CERTIFICATION — [`dbo._GetContentList`](SRO_CERTIFICATION_P.md#o1317579732), [`dbo._GetDivisionList`](SRO_CERTIFICATION_P.md#o1333579789), [`dbo._GetFarmContentList`](SRO_CERTIFICATION_P.md#o1349579846), [`dbo._GetFarmList`](SRO_CERTIFICATION_P.md#o1365579903), [`dbo._GetModuleList`](SRO_CERTIFICATION_P.md#o1381579960), [`dbo._GetServerBodyList`](SRO_CERTIFICATION_P.md#o1397580017), [`dbo._GetServerCordList`](SRO_CERTIFICATION_P.md#o1413580074), [`dbo._GetServerMachineList`](SRO_CERTIFICATION_P.md#o1429580131), [`dbo._GetShardList`](SRO_CERTIFICATION_P.md#o1445580188)
- SRO_VT_ACCOUNT — [`dbo._GetSilkDataForGameServer`](SRO_VT_ACCOUNT_P.md#o446624634), [`dbo._GetSilkDataForGameServer_bak`](SRO_VT_ACCOUNT_P.md#o1422628111)
- SRO_VT_SHARD — [`dbo._GET_REMAIN_SILK`](SRO_VT_SHARD_P.md#o1417160194), [`dbo._GET_REMAIN_SILK_bak`](SRO_VT_SHARD_P.md#o1657161049)
- SRO_VT_SHARD — [`dbo._QueryStatics_CharLastLogout`](SRO_VT_SHARD_P.md#o942626401), [`dbo._ReportCharLastLogout`](SRO_VT_SHARD_P.md#o1198627313)
- SR_R_Shard1 — [`dbo._QueryStatics_CharLastLogout`](SR_R_Shard1_P.md#o859150106), [`dbo._ReportCharLastLogout`](SR_R_Shard1_P.md#o427148567)
- SILKROAD_R_SHARD — [`dbo._GetCharTrainingCamp`](SILKROAD_R_SHARD_P.md#o32771224), [`dbo._GetCharTrainingCamp_ISROR`](SILKROAD_R_SHARD_P.md#o48771281)
- SILKROAD_R_SHARD — [`dbo._GetSurvivalPVPRecord_LastSurviving_Char`](SILKROAD_R_SHARD_P.md#o832774074), [`dbo._GetSurvivalPVPRecord_PartyMatching_Char`](SILKROAD_R_SHARD_P.md#o896774302)
- SILKROAD_R_SHARD — [`dbo._TRAINING_CAMP_ADDMEMBER_NoTX`](SILKROAD_R_SHARD_P.md#o768109877), [`dbo._TRAINING_CAMP_ADDMEMBER_NoTX_ISROR`](SILKROAD_R_SHARD_P.md#o832110105)
- SILKROAD_R_SHARD — [`dbo._TRAINING_CAMP_CAN_ADD_MEMBER`](SILKROAD_R_SHARD_P.md#o816110048), [`dbo._TRAINING_CAMP_CAN_ADD_MEMBER_ISROR`](SILKROAD_R_SHARD_P.md#o848110162)
- SILKROAD_R_SHARD — [`dbo._TRAINING_CAMP_CLEANUP_MEMBER`](SILKROAD_R_SHARD_P.md#o896110333), [`dbo._TRAINING_CAMP_CLEANUP_MEMBER_ISROR`](SILKROAD_R_SHARD_P.md#o880110276)
- SILKROAD_R_SHARD — [`dbo._TRAINING_CAMP_DELCAMP`](SILKROAD_R_SHARD_P.md#o944110504), [`dbo._TRAINING_CAMP_DELCAMP_ISROR`](SILKROAD_R_SHARD_P.md#o960110561)
- SILKROAD_R_SHARD — [`dbo._TRAINING_CAMP_DELMEMBER`](SILKROAD_R_SHARD_P.md#o928110447), [`dbo._TRAINING_CAMP_DELMEMBER_ISROR`](SILKROAD_R_SHARD_P.md#o1008110732)
- SILKROAD_R_SHARD — [`dbo._TRAINING_CAMP_DELMEMBER_NoTX`](SILKROAD_R_SHARD_P.md#o976110618), [`dbo._TRAINING_CAMP_DELMEMBER_NoTX_ISROR`](SILKROAD_R_SHARD_P.md#o992110675)
- SILKROAD_R_SHARD — [`dbo._TRAINING_CAMP_MEMBER_GRADUATE`](SILKROAD_R_SHARD_P.md#o1024110789), [`dbo._TRAINING_CAMP_MEMBER_GRADUATE_ISROR`](SILKROAD_R_SHARD_P.md#o1072110960)
- SILKROAD_R_SHARD — [`dbo._TRAINING_CAMP_REFRESHMEMBERSTATUS`](SILKROAD_R_SHARD_P.md#o1056110903), [`dbo._TRAINING_CAMP_REFRESHMEMBERSTATUS_ISROR`](SILKROAD_R_SHARD_P.md#o1040110846)
- SILKROAD_R_SHARD — [`dbo._TRAINING_CAMP_UPDATEHONORRANK`](SILKROAD_R_SHARD_P.md#o1136111188), [`dbo._TRAINING_CAMP_UPDATEHONORRANK_ISROR`](SILKROAD_R_SHARD_P.md#o1200111416)
- SILKROAD_R_SHARD — [`dbo._TrainingCampRanking`](SILKROAD_R_SHARD_P.md#o1184111359), [`dbo._TrainingCampRanking_ISROR`](SILKROAD_R_SHARD_P.md#o1168111302)

## Ad veya kullanım sinyali

Test, yedek veya geçici ad taşıyan prosedürler aşağıda. Boş tablolar için Envanter.csv içinde BOŞ, yazma yükü karşılığında okuması görünmeyen indeksler için IX-MALİYET filtresini kullan.

- [`SRO_VT_ACCOUNT.dbo._GetSilkDataForGameServer_bak`](SRO_VT_ACCOUNT_P.md#o1422628111)
- [`SRO_VT_LOG.dbo._LogEventItem_Copy_dwData_To_Gold`](SRO_VT_LOG_P.md#o901578250)
- [`SRO_VT_SHARD.dbo._GET_REMAIN_SILK_bak`](SRO_VT_SHARD_P.md#o1657161049)
- [`SRO_VT_SHARD.nhatnh._InsertRefItem_Nhat_Test`](SRO_VT_SHARD_P.md#o1570469019)
- [`SRO_VT_SHARD.nhatnh._STRG_BUY_CASHITEM_EQUIP_NORMAL_NHAT`](SRO_VT_SHARD_P.md#o588893515)
- [`SRO_VT_SHARD.nhatnh._STRG_BUY_CASHITEM_EXP_NHAT`](SRO_VT_SHARD_P.md#o1538468905)
- [`SRO_VT_SHARD.nhatnh.NHAT_TEST`](SRO_VT_SHARD_P.md#o1554468962)
- [`SRO_VT_SHARD.nhatnh.SP_Test`](SRO_VT_SHARD_P.md#o628561673)
- [`SILKROAD_R_SHARD.dbo._ADD_ITEM_EXTERN_CHEST_FAST_FGT_TEMP`](SILKROAD_R_SHARD_P.md#o759725809)
- [`SILKROAD_R_SHARD.dbo._ADD_ITEM_EXTERN_CHEST_FGT_TEMP`](SILKROAD_R_SHARD_P.md#o807725980)
- [`SILKROAD_R_SHARD.dbo._AddNewUser_FGT_TEMP`](SILKROAD_R_SHARD_P.md#o1127727120)
- [`SILKROAD_R_SHARD.dbo._AddTimedJob_copy`](SILKROAD_R_SHARD_P.md#o164247690)
- [`SILKROAD_R_SHARD.dbo._AddTimedJobForPet_copy`](SILKROAD_R_SHARD_P.md#o180247747)
- [`SILKROAD_R_SHARD.dbo._StatisticsForGacha_Temp`](SILKROAD_R_SHARD_P.md#o201819831)
- [`SILKROAD_R_SHARD.dbo._STRG_ADD_ITEMS_FROM_WEB_ITEM_DATA_test`](SILKROAD_R_SHARD_P.md#o409820572)
- [`SILKROAD_R_SHARD.dbo._TEST_WHAT_THE`](SILKROAD_R_SHARD_P.md#o720109706)
- [`SILKROAD_R_SHARD.dbo._TRAINING_CAMP_STARTUP_HONOR_UPDATE_NEEDED_copy`](SILKROAD_R_SHARD_P.md#o1104111074)
- [`SILKROAD_R_SHARD.dbo.S_SetShuffleCharList_Shuffle_Exploiters_backup`](SILKROAD_R_SHARD_P.md#o524633012)
