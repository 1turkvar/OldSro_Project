#pragma once
#include "../../Wheel.h"
#include <stdio.h>
#include <string>

namespace Wheel
{
    struct Snapshot
    {
        unsigned character,slot,stone,stock,ref,stoneRef;
        __int64 id,serial,stoneID,stoneSerial;
        Result old,next;

        // Numeric values only. Both inventory links and the old item version
        // are checked inside the same transaction as the stack decrement.
        std::string Command() const
        {
            char b[1024];
            sprintf_s(b,sizeof(b),
                "SET NOCOUNT ON; SET XACT_ABORT ON; BEGIN TRY BEGIN TRAN; "
                "IF NOT EXISTS(SELECT 1 FROM dbo._Inventory WITH(UPDLOCK,HOLDLOCK) "
                "WHERE CharID=%u AND Slot=%u AND ItemID=%I64d) OR NOT EXISTS("
                "SELECT 1 FROM dbo._Inventory WITH(UPDLOCK,HOLDLOCK) "
                "WHERE CharID=%u AND Slot=%u AND ItemID=%I64d) OR NOT EXISTS("
                "SELECT 1 FROM dbo._Items WITH(UPDLOCK,HOLDLOCK) WHERE ID64=%I64d "
                "AND Serial64=%I64d AND RefItemID=%u AND Data=%u) "
                "BEGIN ROLLBACK; SELECT 0; RETURN; END; UPDATE dbo._Items SET MagParamNum=%u",
                character,slot,id,character,stone,stoneID,stoneID,stoneSerial,stoneRef,stock,next.count);
            std::string sql=b;
            for(int i=0;i<12;++i)
            {
                sprintf_s(b,sizeof(b),",MagParam%d=%I64d",i+1,next.rows[i]);
                sql+=b;
            }
            sprintf_s(b,sizeof(b)," WHERE ID64=%I64d AND Serial64=%I64d AND RefItemID=%u AND MagParamNum=%u",
                      id,serial,ref,old.count);
            sql+=b;
            for(int i=0;i<old.count;++i)
            {
                sprintf_s(b,sizeof(b)," AND MagParam%d=%I64d",i+1,old.rows[i]);
                sql+=b;
            }
            sql+="; IF @@ROWCOUNT<>1 BEGIN ROLLBACK; SELECT 0; RETURN; END; ";
            if(stock==1)
                sprintf_s(b,sizeof(b),"DECLARE @rc int; EXEC @rc=dbo._STRG_DEL_ITEM_NoTX 1,%u,%u; IF ISNULL(@rc,0)<>1 ",character,stone);
            else
                sprintf_s(b,sizeof(b),"UPDATE dbo._Items SET Data=Data-1 WHERE ID64=%I64d AND Data=%u; IF @@ROWCOUNT<>1 ",stoneID,stock);
            return sql+b+"BEGIN ROLLBACK; SELECT 0; RETURN; END; COMMIT; SELECT 1; "
                "END TRY BEGIN CATCH IF XACT_STATE()<>0 ROLLBACK; THROW; END CATCH";
        }
    };
}
