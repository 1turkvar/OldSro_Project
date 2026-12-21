USE SRO_VT_SHARD;
SET NOCOUNT ON;
SET XACT_ABORT ON;
BEGIN TRANSACTION;
DECLARE @items TABLE (n int, code varchar(64), title varchar(64), icon varchar(128));
INSERT @items VALUES
(1,'ITEM_ETC_WHEEL_FATE','Wheel of Fate','item\etc\mall_archemy_magicstone_rnd_all_01.ddj'),
(2,'ITEM_ETC_WHEEL_FORTUNE','Wheel of Fortune','item\etc\mall_archemy_magicstone_rnd_all_n_hold.ddj'),
(3,'ITEM_ETC_WHEEL_PEN','Feather Pen of Fortune','item\etc\mall_archemy_magicstone_rnd_all_n_o_hold.ddj');
DECLARE @tpl int, @cols nvarchar(max), @icols nvarchar(max), @sql nvarchar(max);
SELECT @tpl=Link FROM dbo._RefObjCommon WITH(UPDLOCK,HOLDLOCK)
 WHERE ID=6685 AND Service=1 AND CodeName128='ITEM_ETC_ARCHEMY_MAGICSTONE_STR_07'
 AND TypeID1=3 AND TypeID2=3 AND TypeID3=11 AND TypeID4=1;
IF NOT EXISTS(SELECT 1 FROM dbo._RefObjItem WHERE ID=@tpl AND ItemClass=7 AND MaxStack=1000 AND Desc1_128='MATTR_STR')
 THROW 51200,'Invalid D7 template',1;
SELECT @cols=STUFF((SELECT ','+QUOTENAME(name) FROM sys.columns WHERE object_id=OBJECT_ID('dbo._RefObjCommon')
 AND is_identity=0 AND is_computed=0 ORDER BY column_id FOR XML PATH('')),1,1,'');
SELECT @icols=STUFF((SELECT ','+QUOTENAME(name) FROM sys.columns WHERE object_id=OBJECT_ID('dbo._RefObjItem')
 AND is_identity=0 AND is_computed=0 ORDER BY column_id FOR XML PATH('')),1,1,'');
DECLARE @n int=1,@code varchar(64),@name varchar(64),@icon varchar(128);
WHILE @n<=3
BEGIN
 SELECT @code=code,@name=title,@icon=icon FROM @items WHERE n=@n;
 IF NOT EXISTS(SELECT 1 FROM dbo._RefObjCommon WITH(UPDLOCK,HOLDLOCK) WHERE CodeName128=@code)
 BEGIN
  SET @sql=N'INSERT dbo._RefObjItem ('+@icols+') SELECT '+@icols+' FROM dbo._RefObjItem WHERE ID=@tpl;
  DECLARE @link int=CONVERT(int,SCOPE_IDENTITY());
  UPDATE dbo._RefObjItem SET Param4=100 WHERE ID=@link;
  INSERT dbo._RefObjCommon ('+@cols+') SELECT '+REPLACE(REPLACE(REPLACE(REPLACE(REPLACE(REPLACE(@cols,
    '[CodeName128]','@code'),'[ObjName128]','@name'),'[NameStrID128]','''SN_''+@code'),
    '[DescStrID128]','''SN_''+@code+''_TT_DESC'''),'[AssocFileIcon128]','@icon'),'[Link]','@link')+
    ' FROM dbo._RefObjCommon WHERE ID=6685;';
  EXEC sp_executesql @sql,N'@tpl int,@code varchar(64),@name varchar(64),@icon varchar(128)',@tpl,@code,@name,@icon;
 END;
 SET @n+=1;
END;
IF (SELECT COUNT(*) FROM dbo._RefObjCommon c JOIN @items w ON c.CodeName128=w.code)<>3 OR
 (SELECT COUNT(DISTINCT i.ID) FROM dbo._RefObjCommon c JOIN @items w ON c.CodeName128=w.code
 JOIN dbo._RefObjItem i ON i.ID=c.Link WHERE c.Service=1 AND c.TypeID1=3 AND c.TypeID2=3 AND c.TypeID3=11 AND c.TypeID4=1
 AND c.NameStrID128='SN_'+w.code AND c.DescStrID128='SN_'+w.code+'_TT_DESC' AND c.AssocFileIcon128=w.icon
 AND i.Param4=100 AND i.ItemClass=7 AND i.Param1=7 AND i.MaxStack=1000 AND i.Desc1_128='MATTR_STR'
 AND c.ID BETWEEN 40001 AND 45000 AND i.ID<>@tpl)<>3
 THROW 51201,'Unexpected Wheel references',1;
SELECT c.ID,c.CodeName128,c.Link FROM dbo._RefObjCommon c JOIN @items w ON c.CodeName128=w.code ORDER BY w.n;
COMMIT TRANSACTION;
