#pragma once

#include <windows.h>

#include "BSLib/BSDebug.h"                 // BSAssertDialog
#include "GFXFileManager/JArchiveFm.h"     // CJArchiveFm (ReadValue; its file manager's GetFileName / GetFileSize)

// The objengine loaders' file-header check (name ours). Each objengine file starts with a 12-byte
// signature "JMXV<tag> <version>" followed by its section table; ReadAndValidateResourceHeader
// (0xBCE3B0, ResObject.cpp), ReadAndValidateCompoundHeader (0xC27FD0, CompoundObj.cpp) and
// ReadAndValidateDofHeader (0xC209A0, DungeonObj.cpp) are three copies of the same steps with their
// own header size, tag and version. The loader logs a failed header with its archive path.
struct SJmxvHeaderCheck
{
    DWORD       dwTag;              // bytes 4..7, big-endian
    DWORD       dwVersion;          // bytes 8..11, big-endian
    const char* pszSourceFile;      // the assert's source file
    int         nLineShort;         // the file is shorter than the header
    const char* pszFormatShort;     //   (one %s: the path)
    int         nLineTag;           // the tag differs
    const char* pszFormatTag;       //   (one %s: the path)
    int         nLineVersion;       // the version differs
    const char* pszFormatVersion;   //   (%s the path, %d the expected version, %d the file's)
};

// The 4 signature bytes at pBytes as a big-endian number (the inlined byte swap of the checks).
inline DWORD JmxvBigEndianTag(const char* pBytes)
{
    const BYTE* p = reinterpret_cast<const BYTE*>(pBytes);
    return (DWORD(p[0]) << 24) | (DWORD(p[1]) << 16) | (DWORD(p[2]) << 8) | DWORD(p[3]);
}

// THeader begins with char szSignature[12].
template <class THeader>
BOOL ReadJmxvFileHeader(CJArchiveFm& ar, THeader& header, const SJmxvHeaderCheck& check)
{
    // ResourceMgr reports the original archive key on failure.
    if (ar.m_pFileManager->GetFileSize(ar.m_hFile, NULL) < sizeof(THeader) ||
        !ar.TryReadValue(header))
        return FALSE;
    return JmxvBigEndianTag(header.szSignature + 4) == check.dwTag &&
           JmxvBigEndianTag(header.szSignature + 8) == check.dwVersion;
}
