#pragma once

#include <vector>
#include <string>
#include <stdexcept>
#include <algorithm>
#include <cctype>

#include <cstdint>
#include <zlib.h>
#ifdef _WIN32
#include <windows.h>
#include <wincrypt.h>
#pragma comment(lib, "Crypt32.lib")
#endif
#include <iostream>
#include <fstream>

using namespace std;
inline bool SaveHeightMapBMP32_ForTerrain(
    const vector<uint8_t>& heights,
    int width, int height,
    const wstring& filename,
    bool topDown = false,
    uint8_t alpha = 0xFF   // 32bpp의 상위 바이트(알파/예약). 필요 없으면 0으로.
) {
    if (width <= 0 || height <= 0) return false;
    if (heights.size() != static_cast<size_t>(width) * height) return false;

    // 32bpp BI_RGB → 한 행 stride = width * 4 (이미 4바이트 배수 → 별도 패딩 불필요)
    const uint32_t rowStride = static_cast<uint32_t>(width) * 4u;
    const uint32_t imageSize = rowStride * static_cast<uint32_t>(height);
    const uint32_t bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER); // 14 + 40 = 54
    const uint32_t bfSize = bfOffBits + imageSize;

    BITMAPFILEHEADER bfh{};
    bfh.bfType = 0x4D42;         // 'BM'
    bfh.bfSize = bfSize;
    bfh.bfOffBits = bfOffBits;

    BITMAPINFOHEADER bih{};
    bih.biSize = sizeof(BITMAPINFOHEADER);
    bih.biWidth = width;
    bih.biHeight = topDown ? -height : height; // top-down 요청 시 음수
    bih.biPlanes = 1;
    bih.biBitCount = 32;       // 32bpp
    bih.biCompression = BI_RGB;   // 무압축, 추가 마스크/팔레트 없음
    bih.biSizeImage = imageSize;
    bih.biClrUsed = 0;
    bih.biClrImportant = 0;

    ofstream f(filename, ios::binary);
    if (!f) return false;

    // 헤더(54바이트)만 기록. 팔레트/마스크 없음!
    f.write(reinterpret_cast<const char*>(&bfh), sizeof(bfh));
    f.write(reinterpret_cast<const char*>(&bih), sizeof(bih));

    // 한 행 버퍼(B,G,R,A 순서로 기록 — 리틀엔디언 BGRA)
    vector<uint8_t> row(rowStride);

    if (topDown) {
        for (int y = 0; y < height; ++y) {
            const uint8_t* src = &heights[static_cast<size_t>(y) * width];
            for (int x = 0; x < width; ++x) {
                const uint8_t h = src[x];
                // Initialize_Prototype은 (pixel & 0x000000FF)만 사용 → B채널에 h 저장
                row[4 * x + 0] = h;      // B
                row[4 * x + 1] = h;      // G (회색톤으로 보면 편해서 동일값)
                row[4 * x + 2] = h;      // R
                row[4 * x + 3] = alpha;  // A/예약(무시됨)
            }
            f.write(reinterpret_cast<const char*>(row.data()), rowStride);
        }
    }
    else {
        // BMP 기본(bottom-up): 파일의 첫 scanline이 "아래쪽" 행
        for (int y = height - 1; y >= 0; --y) {
            const uint8_t* src = &heights[static_cast<size_t>(y) * width];
            for (int x = 0; x < width; ++x) {
                const uint8_t h = src[x];
                row[4 * x + 0] = h;      // B (Initialize_Prototype이 읽는 채널)
                row[4 * x + 1] = h;      // G
                row[4 * x + 2] = h;      // R
                row[4 * x + 3] = alpha;  // A/예약
            }
            f.write(reinterpret_cast<const char*>(row.data()), rowStride);
        }
    }
    return true;
}

// txt에서 Base64 문자열 읽기 (UTF-8 가정; 인코딩에 따라 조정)
inline string LoadBase64FromFile(const wstring& path) {
    ifstream f(path, ios::binary);
    if (!f) throw runtime_error("cannot open file");

    string s((istreambuf_iterator<char>(f)), {});
    // 1) 필요 없는 문자(공백/개행/따옴표 등) 제거 — 안전
    s.erase(remove_if(s.begin(), s.end(), [](unsigned char c) {
        if (isspace(c)) return true;        // 공백, \r, \n, \t
        if (c == '"' || c == '\'') return true;      // 따옴표
        return false;
        }), s.end());
    return s;
}

// WinCrypt 이용 Base64 디코드
inline vector<uint8_t> Base64Decode_WinCrypt(const string& b64) {
    DWORD outLen = 0;
    if (!CryptStringToBinaryA(
        b64.c_str(),
        static_cast<DWORD>(b64.size()),     // 140K도 충분히 들어갑니다(최대 DWORD)
        CRYPT_STRING_BASE64_ANY,                // 필요 시 CRYPT_STRING_BASE64_ANY/ANY
        nullptr, &outLen, nullptr, nullptr)) {
        DWORD err = GetLastError();
        throw runtime_error("CryptStringToBinaryA length query failed");

    }
    vector<uint8_t> out(outLen);
    if (!CryptStringToBinaryA(
        b64.c_str(),
        static_cast<DWORD>(b64.size()),
        CRYPT_STRING_BASE64_ANY,
        out.data(), &outLen, nullptr, nullptr))
        throw runtime_error("CryptStringToBinaryA decode failed");
    out.resize(outLen);
    return out;
}

// 2) zlib inflate (입력 크기만 알고, 출력은 동적 버퍼로 확장)
inline vector<uint8_t> ZlibInflate(const vector<uint8_t>& in)
{
    z_stream zs{};
    zs.next_in = const_cast<Bytef*>(reinterpret_cast<const Bytef*>(in.data()));
    zs.avail_in = (uInt)in.size();

    if (inflateInit(&zs) != Z_OK)
        throw runtime_error("inflateInit failed");

    vector<uint8_t> out;
    const size_t CHUNK = 64 * 1024;
    int ret = Z_OK;

    do {
        size_t prev = out.size();
        out.resize(prev + CHUNK);
        zs.next_out = reinterpret_cast<Bytef*>(out.data() + prev);
        zs.avail_out = (uInt)CHUNK;

        ret = inflate(&zs, Z_NO_FLUSH);
        if (ret != Z_OK && ret != Z_STREAM_END && ret != Z_BUF_ERROR) {
            inflateEnd(&zs);
            throw runtime_error("inflate failed");
        }
        out.resize(prev + (CHUNK - zs.avail_out));
    } while (ret != Z_STREAM_END);

    inflateEnd(&zs);
    return out;
}

// 3) 12비트 스트림 언팩 (총 N개 값을 꺼냄)
// 비트리더로 12비트씩 연속 추출 → 0..4095 범위의 blockId
inline vector<uint16_t> Unpack12Bits(const vector<uint8_t>& bytes, size_t countN)
{
    const size_t need = (countN * 12 + 7) / 8; // ceil(12*N/8)
    if (bytes.size() < need)
        throw runtime_error("Decompressed bytes shorter than expected for 12-bit stream");

    vector<uint16_t> out;
    out.reserve(countN);

    size_t bitPos = 0; // 전체 비트 스트림 위치
    auto readBits = [&](int n)->uint32_t {
        uint64_t acc = 0;
        int got = 0;
        while (got < n) {
            size_t byteIdx = (bitPos >> 3);
            int bitOff = (int)(bitPos & 7);
            uint8_t b = bytes[byteIdx];
            int take = min(n - got, 8 - bitOff);
            uint8_t mask = (uint8_t)(((1u << take) - 1) << bitOff);
            uint8_t bits = (b & mask) >> bitOff;
            acc |= (uint64_t)bits << got;
            got += take;
            bitPos += take;
        }
        return (uint32_t)acc;
        };

    for (size_t i = 0; i < countN; ++i) {
        uint16_t v = (uint16_t)(readBits(12) & 0x0FFF);
        out.push_back(v);
    }
    return out;
}

// 4) blocks 전체 디코드 → (x,y,z) 순서로 저장 (X-빠름 → Z → Y)
inline vector<uint8_t> DecodeBlocks12_X_Z_Y(const string& b64, int X, int Y, int Z)
{
    auto b64raw = Base64Decode_WinCrypt(b64);
    auto decomp = ZlibInflate(b64raw);

    //const size_t N = (size_t)X * (size_t)Y * (size_t)Z;
    //auto vals = Unpack12Bits(decomp, N);

    //// (선택) 인덱스 매핑 유지: idx = y*(X*Z) + z*X + x
    //// vals가 이미 그 순서라고 가정 → 그대로 반환
    return decomp;
}
inline vector<uint8_t> DecodePlane_XZ_BytePerCell(const string& b64, int X, int Z)
{
    auto b64raw = Base64Decode_WinCrypt(b64);
    auto decomp = ZlibInflate(b64raw);
    const size_t n = (size_t)X * (size_t)Z;
    if (decomp.size() != n)
        throw runtime_error("Unexpected plane size (not 1 byte per cell).");
    return decomp; // 인덱스: idx = z*X + x
}

// (유틸) (x,y,z) → 선형 인덱스
inline size_t idx_xyz_Xfast_Znext_Ylast(int x, int y, int z, int X, int Y, int Z) {
    return (size_t)y * (size_t)(X * Z) + (size_t)z * (size_t)X + (size_t)x;
}
