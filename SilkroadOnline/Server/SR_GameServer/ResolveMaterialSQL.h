#pragma once
#include <windows.h>
#include <string>
#include <vector>
#include <strsafe.h>

namespace MaterialSQL
{
    // A slot occurs once. Empty -> new, existing -> changed or removed.
    struct Change
    {
        int slot, ref, before, after;
        __int64 id, serial;
    };
    typedef std::vector<Change> Plan;

    // Equipment Data is durability, not the single inventory unit consumed.
    struct Craft
    {
        int equipment, durability, plus, magic;
        BYTE options[256];
        Craft() : equipment(-1), durability(0), plus(0), magic(0)
        {
            ZeroMemory(options,sizeof(options));
        }
    };

    inline bool Build(DWORD actor, const Plan& plan, std::string& sql, const Craft* craft=NULL)
    {
        if (!actor || plan.empty())
            return false;
        bool seen[256] = { false };
        // EXEC scopes SET options to this batch. No caller transaction may be adopted.
        sql = "IF @@TRANCOUNT<>0 BEGIN RAISERROR('Busy material connection',16,1); RETURN; END; "
              "EXEC(N'SET NOCOUNT ON; SET XACT_ABORT ON; "
              "DECLARE @id bigint,@sn bigint,@rc int,@actor int; "
              "DECLARE @created table(slot int PRIMARY KEY,id bigint NOT NULL,sn bigint NOT NULL); "
              "BEGIN TRY BEGIN TRANSACTION; ";
        char buf[1024];
        if (FAILED(StringCchPrintfA(buf,1024,"SET @actor=%u; ",actor)))
            return false;
        sql += buf;
        for (Plan::const_iterator it=plan.begin(); it!=plan.end(); ++it)
        {
            const Change& c=*it;
            if (c.slot<13 || c.slot>=255 || seen[c.slot] || c.ref<=0 || c.id<0 ||
                c.before<0 || c.after<0 || c.after>65535 || c.before==c.after ||
                ((c.id==0)!=(c.before==0)))
                return false;
            seen[c.slot]=true;
            bool equip=craft && craft->equipment==c.slot;
            if (equip && (!c.id || c.before!=1 || c.after))
                return false;
            if (!c.id)
            {
                if (FAILED(StringCchPrintfA(buf,1024,
                    "IF NOT EXISTS(SELECT 1 FROM dbo._Inventory WITH(UPDLOCK,HOLDLOCK) "
                    "WHERE CharID=@actor AND Slot=%d AND ItemID=0) "
                    "RAISERROR(''Material destination changed'',16,1); ",c.slot)))
                    return false;
            }
            else if (FAILED(StringCchPrintfA(buf,1024,
                "IF NOT EXISTS(SELECT 1 FROM dbo._Inventory v WITH(UPDLOCK,HOLDLOCK) "
                "JOIN dbo._Items i WITH(UPDLOCK,HOLDLOCK) ON i.ID64=v.ItemID "
                "WHERE v.CharID=@actor AND v.Slot=%d AND v.ItemID=%I64d AND i.Serial64=%I64d "
                "AND i.RefItemID=%d AND i.Data=%d) RAISERROR(''Material source changed'',16,1); ",
                c.slot,c.id,c.serial,c.ref,equip ? craft->durability : c.before)))
                return false;
            sql += buf;
            if (equip)
            {
                if (FAILED(StringCchPrintfA(buf,1024,
                    "IF NOT EXISTS(SELECT 1 FROM dbo._Items WHERE ID64=%I64d AND OptLevel=%d "
                    "AND MagParamNum=%d) RAISERROR(''Equipment changed'',16,1); ",
                    c.id,craft->plus,craft->magic)))
                    return false;
                sql+=buf;
            }
        }
        if (craft && craft->equipment!=-1 &&
            (craft->equipment<13 || craft->equipment>=255 || !seen[craft->equipment]))
            return false;
        for (Plan::const_iterator it=plan.begin(); it!=plan.end(); ++it)
        {
            const Change& c=*it;
            HRESULT hr;
            if (!c.id)
            {
                hr=StringCchPrintfA(buf,1024,
                    "SET @id=0; SET @sn=0; EXEC dbo._STRG_ADD_EXPENDABLE_NoTX "
                    "@id OUTPUT,@sn OUTPUT,14,@actor,%d,%d,%d; "
                    "IF ISNULL(@id,0)<=0 OR @sn IS NULL OR NOT EXISTS("
                    "SELECT 1 FROM dbo._Inventory v JOIN dbo._Items i ON i.ID64=v.ItemID "
                    "WHERE v.CharID=@actor AND v.Slot=%d AND v.ItemID=@id AND i.Serial64=@sn "
                    "AND i.RefItemID=%d AND i.Data=%d) RAISERROR(''Material add failed'',16,1); "
                    "INSERT @created VALUES(%d,@id,@sn); ",
                    c.slot,c.ref,c.after,c.slot,c.ref,c.after,c.slot);
            }
            else if (!c.after)
            {
                hr=StringCchPrintfA(buf,1024,
                    "SET @rc=NULL; EXEC @rc=dbo._STRG_DEL_ITEM_NoTX 1,@actor,%d; "
                    "IF ISNULL(@rc,0)<>1 OR NOT EXISTS(SELECT 1 FROM dbo._Inventory "
                    "WHERE CharID=@actor AND Slot=%d AND ItemID=0) "
                    "RAISERROR(''Material delete failed'',16,1); ",c.slot,c.slot);
            }
            else
            {
                hr=StringCchPrintfA(buf,1024,
                    "UPDATE dbo._Items SET Data=%d WHERE ID64=%I64d AND Data=%d AND "
                    "RefItemID=%d AND Serial64=%I64d; IF @@ROWCOUNT<>1 "
                    "RAISERROR(''Material quantity failed'',16,1); ",
                    c.after,c.id,c.before,c.ref,c.serial);
            }
            if (FAILED(hr))
                return false;
            sql += buf;
            if (!c.id && craft && craft->options[c.slot])
            {
                if (FAILED(StringCchPrintfA(buf,1024,
                    "UPDATE dbo._Items SET OptLevel=%u WHERE ID64=@id AND Serial64=@sn AND RefItemID=%d; "
                    "IF @@ROWCOUNT<>1 RAISERROR(''Material option failed'',16,1); ",
                    (unsigned)craft->options[c.slot],c.ref)))
                    return false;
                sql+=buf;
            }
            sql += "IF @@TRANCOUNT<>1 OR XACT_STATE()<>1 RAISERROR(''Material transaction lost'',16,1); ";
        }
        sql += "COMMIT TRANSACTION; END TRY BEGIN CATCH "
               "IF XACT_STATE()<>0 ROLLBACK TRANSACTION; "
               "SELECT -2 AS MaterialSlot,CAST(0 AS bigint) AS NewID,CAST(0 AS bigint) AS NewSN; RETURN; "
               "END CATCH; SELECT slot AS MaterialSlot,id AS NewID,sn AS NewSN FROM @created "
               "UNION ALL SELECT -1,0,0 ORDER BY MaterialSlot DESC;');";
        return true;
    }
}
