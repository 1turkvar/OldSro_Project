#include "gfx/gfxmainframe/Tga.h"

#include "gfx/gfxmainframe/TgaHeader.h"
#include "GFXFileManager/GFXFileManager.h"
#include "GFXFileManager/JArchiveFm.h"

#include <limits.h>
#include <new>
#include <string.h>

// 0xBBA250
CTga::CTga()
{
    m_pData = NULL;
    Release();
}

// 0xBBA270
CTga::~CTga()
{
    Release();
}

// 0xBB9600
void CTga::Release()
{
    if (m_pData)
    {
        delete[] m_pData;
        m_pData = NULL;
    }
    m_nWidth = 0;
    m_nHeight = 0;
    m_nBitCount = 0;
    m_nPitch = 0;
    m_nFormat = 0;
}

// 0xBB9630
BYTE* CTga::Create(int nWidth, int nHeight)
{
    Release();
    m_nWidth = nWidth;
    m_nHeight = nHeight;
    m_nPitch = nWidth * 4;
    m_nBitCount = 32;
    m_pData = (BYTE*)new DWORD[nWidth * nHeight];
    return m_pData;
}

namespace
{
    bool ReadTgaBytes(HANDLE file, CJArchiveFm* archive, void* dst, UINT size)
    {
        if (archive)
            return archive->Read((char*)dst, size) == size;
        DWORD count = 0;
        return ReadFile(file, dst, size, &count, NULL) && count == size;
    }

    BOOL LoadTgaPixels(CTga& image, HANDLE file, CJArchiveFm* archive)
    {
        STgaHeader hdr;
        if (!ReadTgaBytes(file, archive, &hdr, sizeof(hdr)) || hdr.byColorMapType
            || (hdr.byImageType != 10 && hdr.byImageType != 2)
            || (hdr.byBitCount != 24 && hdr.byBitCount != 32) || !hdr.wWidth || !hdr.wHeight)
            return FALSE;
        BYTE id[255];
        if (hdr.byIdLength && !ReadTgaBytes(file, archive, id, hdr.byIdLength))
            return FALSE;

        const int bytes = hdr.byBitCount / 8;
        const int pitch = hdr.wWidth * bytes;
        if (hdr.wHeight > INT_MAX / pitch)
            return FALSE;
        CTga tmp;
        tmp.m_pData = new (std::nothrow) BYTE[pitch * hdr.wHeight];
        if (!tmp.m_pData)
            return FALSE;
        tmp.m_nWidth = hdr.wWidth;
        tmp.m_nHeight = hdr.wHeight;
        tmp.m_nPitch = pitch;
        tmp.m_nBitCount = hdr.byBitCount;

        // Keep the client's existing row order. A raw RLE packet may span rows.
        int remaining = hdr.wWidth * hdr.wHeight;
        int pending = 0;
        bool repeat = false;
        BYTE pixel[4];
        for (int y = 0; y < hdr.wHeight; ++y)
        {
            int row = (hdr.byDescriptor & 0x10) ? y : hdr.wHeight - 1 - y;
            BYTE* dst = tmp.m_pData + pitch * row;
            if (hdr.byImageType == 2)
            {
                if (!ReadTgaBytes(file, archive, dst, pitch))
                    return FALSE;
                continue;
            }
            int left = hdr.wWidth;
            while (left)
            {
                if (!pending)
                {
                    BYTE tag;
                    if (!ReadTgaBytes(file, archive, &tag, 1))
                        return FALSE;
                    pending = (tag & 127) + 1;
                    repeat = (tag & 128) != 0;
                    if (pending > remaining || (repeat && !ReadTgaBytes(file, archive, pixel, bytes)))
                        return FALSE;
                }
                int count = pending < left ? pending : left;
                if (repeat)
                {
                    for (int i = 0; i < count; ++i)
                        memcpy(dst + i * bytes, pixel, bytes);
                }
                else if (!ReadTgaBytes(file, archive, dst, count * bytes))
                    return FALSE;
                dst += count * bytes;
                pending -= count;
                remaining -= count;
                left -= count;
            }
        }
        image.Release();
        image = tmp;
        tmp.m_pData = NULL;
        return TRUE;
    }
}

// 0xBB96B0
BOOL CTga::Load(LPCSTR pszFileName)
{
    HANDLE file = CreateFileA(pszFileName, GENERIC_READ, 0, NULL, OPEN_EXISTING,
                              FILE_ATTRIBUTE_ARCHIVE, NULL);
    if (file == INVALID_HANDLE_VALUE)
        return FALSE;
    BOOL result = LoadTgaPixels(*this, file, NULL);
    CloseHandle(file);
    return result;
}

// 0xBB9AF0. The file is 32 bits: a 24-bit image is widened row by row (opaque), a 16-bit one is
// refused (the original writes every row as 4 * width bytes whatever the bit depth, reading behind
// its rows and the pixels).
BOOL CTga::Save(LPCSTR pszFileName)
{
    if (!m_pData || (m_nBitCount != 32 && m_nBitCount != 24))
        return FALSE;
    HANDLE hFile = CreateFileA(pszFileName, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS,
                               FILE_ATTRIBUTE_ARCHIVE, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return FALSE;

    STgaHeader hdr;
    hdr.wWidth = (WORD)m_nWidth;
    hdr.wHeight = (WORD)m_nHeight;
    DWORD dwWritten;
    WriteFile(hFile, &hdr, sizeof(hdr), &dwWritten, NULL);
    BYTE* pRow = (m_nBitCount == 24) ? new BYTE[4 * m_nWidth] : NULL;
    for (int i = 0; i < m_nHeight; ++i)
    {
        const BYTE* pSource = m_pData + m_nPitch * (m_nHeight - i - 1);
        if (pRow)
        {
            for (int x = 0; x < m_nWidth; ++x)
            {
                pRow[4 * x]     = pSource[3 * x];
                pRow[4 * x + 1] = pSource[3 * x + 1];
                pRow[4 * x + 2] = pSource[3 * x + 2];
                pRow[4 * x + 3] = 0xFF;
            }
            pSource = pRow;
        }
        WriteFile(hFile, pSource, 4 * m_nWidth, &dwWritten, NULL);
    }
    delete[] pRow;
    CloseHandle(hFile);
    return TRUE;
}

// 0xBB9BE0
BOOL CTga::ConvertToA1R5G5B5()
{
    if (m_nBitCount < 24 || !m_pData)
        return FALSE;
    WORD* pNew = new WORD[m_nWidth * m_nHeight];
    if (!pNew)
        return FALSE;

    const BYTE* p = m_pData;
    WORD* q = pNew;
    if (m_nBitCount == 24)
    {
        for (int y = 0; y < m_nHeight; ++y)
        {
            for (int x = 0; x < m_nWidth; ++x, ++q)
            {
                *q = (WORD)((p[0] >> 3) | (((p[1] >> 3) | (((p[2] >> 3) | 0x20) << 5)) << 5));
                p += 3;
            }
        }
    }
    else
    {
        for (int y = 0; y < m_nHeight; ++y)
        {
            for (int x = 0; x < m_nWidth; ++x, ++q)
            {
                WORD w = (WORD)((p[0] >> 3) | (((p[1] >> 3) | ((p[2] >> 3) << 5)) << 5));
                if (p[3])
                    w |= 0x8000;
                p += 4;
                *q = w;
            }
        }
    }
    delete[] m_pData;
    m_pData = (BYTE*)pNew;
    m_nPitch = 2 * m_nWidth;
    m_nBitCount = 16;
    m_nFormat = 2;
    return TRUE;
}

// 0xBB9D80
BOOL CTga::ConvertToR5G6B5()
{
    if (m_nBitCount < 24 || !m_pData)
        return FALSE;
    WORD* pNew = new WORD[m_nWidth * m_nHeight];
    if (!pNew)
        return FALSE;

    const BYTE* p = m_pData;
    WORD* q = pNew;
    if (m_nBitCount == 24)
    {
        for (int y = 0; y < m_nHeight; ++y)
        {
            for (int x = 0; x < m_nWidth; ++x, ++q)
            {
                *q = (WORD)((p[0] >> 3) | (((p[1] >> 2) | ((p[2] >> 3) << 6)) << 5));
                p += 3;
            }
        }
    }
    else
    {
        for (int y = 0; y < m_nHeight; ++y)
        {
            for (int x = 0; x < m_nWidth; ++x, ++q)
            {
                *q = (WORD)((p[0] >> 3) | (((p[1] >> 2) | ((p[2] >> 3) << 6)) << 5));
                p += 4;
            }
        }
    }
    delete[] m_pData;
    m_pData = (BYTE*)pNew;
    m_nPitch = 2 * m_nWidth;
    m_nBitCount = 16;
    m_nFormat = 4;
    return TRUE;
}

// 0xBB9EF0
BOOL CTga::ConvertToA4R4G4B4()
{
    if (m_nBitCount < 24 || !m_pData)
        return FALSE;
    WORD* pNew = new WORD[m_nWidth * m_nHeight];
    if (!pNew)
        return FALSE;

    const BYTE* p = m_pData;
    WORD* q = pNew;
    if (m_nBitCount == 24)
    {
        for (int y = 0; y < m_nHeight; ++y)
        {
            for (int x = 0; x < m_nWidth; ++x, ++q)
            {
                *q = (WORD)((p[0] >> 4) | (((p[1] >> 4) | (((p[2] >> 4) | 0xF0) << 4)) << 4));
                p += 3;
            }
        }
    }
    else
    {
        for (int y = 0; y < m_nHeight; ++y)
        {
            for (int x = 0; x < m_nWidth; ++x)
            {
                *q = (WORD)((p[0] >> 4) | (((p[1] >> 4) | (((p[3] & 0xF0) | (p[2] >> 4)) << 4)) << 4));
                p += 4;
                ++q;
            }
        }
    }
    delete[] m_pData;
    m_nPitch = 2 * m_nWidth;
    m_pData = (BYTE*)pNew;
    m_nBitCount = 16;
    m_nFormat = 1;
    return TRUE;
}

// 0xBBA0D0
void CTga::SetPixel(int x, int y, STgaColor color)
{
    if (x >= 0 && y >= 0 && x < m_nWidth && y < m_nHeight)
    {
        BYTE* p = m_pData + y * m_nPitch + x * (m_nBitCount / 8);
        *p++ = color.byBlue;
        *p++ = color.byGreen;
        *p = color.byRed;
        if (m_nBitCount == 32)
            p[1] = color.byAlpha;
    }
}

// 0xBBA140
BOOL CTga::GetImageSize(LPCSTR pszFileName, int* pnWidth, int* pnHeight)
{
    HANDLE hFile = CreateFileA(pszFileName, GENERIC_READ, 0, NULL, OPEN_EXISTING,
                               FILE_ATTRIBUTE_ARCHIVE, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return FALSE;

    STgaHeader hdr;
    DWORD dwRead;
    ReadFile(hFile, &hdr, sizeof(hdr), &dwRead, NULL);
    CloseHandle(hFile);
    if (hdr.byColorMapType || (hdr.byImageType != 10 && hdr.byImageType != 2))
        return FALSE;
    *pnWidth = hdr.wWidth;
    *pnHeight = hdr.wHeight;
    return TRUE;
}

// 0xBBA280
STgaColor CTga::GetPixel(int x, int y)
{
    STgaColor color;
    if (x >= 0 && y >= 0 && x < m_nWidth && y < m_nHeight)
    {
        int nBitCount = m_nBitCount;
        const BYTE* p = m_pData + y * m_nPitch + x * (nBitCount / 8);
        color.byBlue = p[0];
        color.byGreen = p[1];
        color.byRed = p[2];
        if (nBitCount == 32)
            color.byAlpha = p[3];
        else
            color.byAlpha = 0xFF;
    }
    return color;
}

// 0xBBA310
void CTga::Resize(int nWidth, int nHeight)
{
    if (!m_pData)
        return;

    CTga tmp;
    tmp.Create(nWidth, nHeight);
    int nStepY = (m_nHeight << 16) / nHeight;
    int nStepX = (m_nWidth << 16) / nWidth;
    DWORD dwSrcY = 0;
    for (int y = 0; y < nHeight; ++y)
    {
        DWORD dwSrcX = 0;
        for (int x = 0; x < nWidth; ++x)
        {
            tmp.SetPixel(x, y, GetPixel(dwSrcX >> 16, dwSrcY >> 16));
            dwSrcX += nStepX;
        }
        dwSrcY += nStepY;
    }
    Release();
    *this = tmp;
    tmp.m_pData = NULL;
}

// 0xBBA450
void CTga::CopyChannel(int nSrc, int nDst)
{
    // Channel number -> byte of STgaColor (alpha, red, green, blue).
    int nFrom = 0;
    int nTo = 0;
    switch (nSrc)
    {
    case 0: nFrom = 3; break;
    case 1: nFrom = 0; break;
    case 2: nFrom = 1; break;
    case 3: nFrom = 2; break;
    }
    switch (nDst)
    {
    case 0: nTo = 3; break;
    case 1: nTo = 0; break;
    case 2: nTo = 1; break;
    case 3: nTo = 2; break;
    }
    for (int y = 0; y < m_nHeight; ++y)
    {
        for (int x = 0; x < m_nWidth; ++x)
        {
            STgaColor color = GetPixel(x, y);
            ((BYTE*)&color)[nTo] = ((BYTE*)&color)[nFrom];
            SetPixel(x, y, color);
        }
    }
}

// 0xBBA600
BOOL CTga::ConvertTo32()
{
    if (m_nBitCount < 24 || !m_pData)
        return FALSE;
    if (m_nBitCount != 32)
    {
        CTga tmp;
        tmp.Create(m_nWidth, m_nHeight);
        for (int y = 0; y < m_nHeight; ++y)
        {
            for (int x = 0; x < m_nWidth; ++x)
                tmp.SetPixel(x, y, GetPixel(x, y));
        }
        Release();
        *this = tmp;
        tmp.m_pData = NULL;
    }
    return TRUE;
}

// 0xBBA720
BOOL CTga::LoadFromArchive(const char* pszName, IFileManager* pFileManager)
{
    pFileManager->CheckVersion(GFXDLL_INTERFACE_VERSION);
    CJArchiveFm ar;
    if (!pFileManager->OpenArchive(&ar, pszName, GENERIC_READ, 0))
        return FALSE;

    return LoadTgaPixels(*this, NULL, &ar);
}
