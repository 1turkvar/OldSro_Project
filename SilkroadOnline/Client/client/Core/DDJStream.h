#pragma once
#include "GFXFileManager/FileManager.h"
#include "SDDJRecord.h"
#include "ClientLog.h"

namespace DDJStream {
inline void Error(IFileManager* fm,HANDLE file,const char* stage,DWORD bytes,HRESULT hr) {
    char path[512]={};
    if(fm && file && file!=INVALID_HANDLE_VALUE) fm->GetFileName(file,path,sizeof(path));
    path[sizeof(path)-1]=0;
    ClientLog_Write(CLOG_ERR,"DDJ","file=%s stage=%s recordBytes=%lu hr=0x%08X",
                    path[0]?path:"<stream>",stage,bytes,(unsigned)hr);
}
inline bool Size(IFileManager* fm,HANDLE file,DWORD& size) {
    DWORD got=0;
    size=0;
    if(!fm || !file || file==INVALID_HANDLE_VALUE) return false;
    if(!fm->Read(file,&size,sizeof(size),&got) || got!=sizeof(size) ||
       size<SDDJRecord::HEADER_SIZE+4u || size>268435456u+SDDJRecord::HEADER_SIZE) {
        Error(fm,file,"size",size,E_INVALIDARG);
        return false;
    }
    // Replacement DDJs may retain the size of the original artwork.
    // Bound the record by its actual end without consuming the next record
    // of an embedded stream. Still require a complete read of this range.
    DWORD length=fm->GetFileSize(file,NULL);
    if(length!=INVALID_FILE_SIZE && size+12u>length) {
        DWORD pos=fm->Seek(file,0,FILE_CURRENT);
        if(pos>length || length-pos<8) {
            Error(fm,file,"extent",size,E_INVALIDARG);
            return false;
        }
        if(size-sizeof(size)>length-pos) size=length-pos+sizeof(size);
    }
    return true;
}
inline SDDJRecord* Read(IFileManager* fm,HANDLE file,DWORD size,BYTE* bytes,size_t capacity) {
    if(!fm || !file || file==INVALID_HANDLE_VALUE) return NULL;
    if(!bytes || size>capacity || size<SDDJRecord::HEADER_SIZE+4u) {
        Error(fm,file,"capacity",size,E_OUTOFMEMORY);
        return NULL;
    }
    SDDJRecord* record=reinterpret_cast<SDDJRecord*>(bytes);
    // Size was consumed separately. Scratch contents belong to a previous record.
    record->nSize=(LONG)size;
    DWORD got=0,body=size-sizeof(record->nSize);
    if(!fm->Read(file,&record->dwResourceType,body,&got) || got!=body) {
        Error(fm,file,"short read",size,E_FAIL);
        return NULL;
    }
    return record;
}
}
