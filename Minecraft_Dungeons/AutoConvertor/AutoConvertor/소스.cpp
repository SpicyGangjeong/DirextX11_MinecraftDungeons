#define NOMINMAX
#include <DirectXTex.h>
#include <filesystem>
#include <comdef.h>
#include <vector>
#include <string>
#include <iostream>

using namespace DirectX;
using namespace std;
using namespace filesystem;

// 큐브맵 얼굴 순서: +X, -X, +Y, -Y, +Z, -Z
static const wstring kSuffix[6] = { L"_X+", L"_X-", L"_Y+", L"_Y-", L"_Z+", L"_Z-" };

// WIC로 로드 후 원하는 포맷으로 변환 (기본: R8G8B8A8_UNORM 권장)
static bool LoadAs(const wstring& path, DXGI_FORMAT targetFmt, ScratchImage& out)
{
    TexMetadata meta{};
    ScratchImage tmp;

    // NOTE: FORCE_RGB는 알파가 필요 없을 때. 알파가 필요하면 WIC_FLAGS_NONE 권장.
    HRESULT hr = LoadFromWICFile(path.c_str(), WIC_FLAGS_FORCE_RGB, &meta, tmp);
    if (FAILED(hr)) {
        _com_error err(hr);
        wcerr << L"LoadFromWICFile Fail (" << path << L") : " << err.ErrorMessage() << L"\n";
    }
    if (FAILED(hr)) return false;

    if (meta.format != targetFmt)
    {
        ScratchImage converted;
        hr = Convert(tmp.GetImages(), tmp.GetImageCount(), tmp.GetMetadata(),
            targetFmt, TEX_FILTER_DEFAULT, 0.5f, converted);
        if (FAILED(hr)) return false;
        out = std::move(converted);
    }
    else
    {
        out = std::move(tmp);
    }
    return true;
}

int wmain()
{
    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    const wstring B_folder = L"./Cubes/";
    const wstring outputDDS = L"./CubeArray.dds";

    // 출력 포맷: 일반적으로 R8G8B8A8_UNORM 또는 R8G8B8A8_UNORM_SRGB 권장
    const DXGI_FORMAT outFmt = DXGI_FORMAT_R32G32B32A32_FLOAT;

    struct FaceSet {
        vector<ScratchImage> faces; // 6개
        size_t w = 0, h = 0;
        wstring name;
    };

    vector<FaceSet> cubes;

    for (auto& ent : directory_iterator(B_folder))
    {
        if (!ent.is_directory()) continue;
        const auto baseName = ent.path().filename().wstring();

        FaceSet set; set.faces.reserve(6); set.name = baseName;

        bool ok = true;
        size_t w = 0, h = 0;

        for (int f = 0; f < 6; ++f)
        {
            std::wstringstream ss;
            ss << ent.path().c_str() << '/' << baseName << kSuffix[f] << L".png";
            const auto imgPath = ss.str();

            if (!exists(imgPath)) { wcerr << L"[누락] " << imgPath << L"\n"; ok = false; break; }

            ScratchImage face;
            if (!LoadAs(imgPath, outFmt, face)) { wcerr << L"[로드 실패] " << imgPath << L"\n"; ok = false; break; }

            const auto& m = face.GetMetadata();
            if (f == 0) { w = m.width; h = m.height; }
            if (m.width != w || m.height != h) { wcerr << L"[해상도 불일치] " << imgPath << L"\n"; ok = false; break; }

            set.faces.emplace_back(std::move(face));
        }

        if (ok && set.faces.size() == 6)
        {
            set.w = w; set.h = h;
            cubes.emplace_back(std::move(set));
            wcout << L"[OK] " << baseName << L" (" << w << L"x" << h << L")\n";
        }
        else
        {
            wcerr << L"[SKIP] " << baseName << L"\n";
        }
    }

    if (cubes.empty()) {
        wcerr << L"no cubesets.\n";
        return -1;
    }

    // 공통 해상도/포맷으로 큐브맵 배열 이미지 초기화
    const size_t cubeCount = cubes.size();
    const size_t width = cubes[0].w;
    const size_t height = cubes[0].h;
    const size_t arraySize = cubeCount * 6;  // 큐브 수 * 6면
    const size_t mipLevels = 1;

    ScratchImage cubeArray;

    //  TexMetadata로 초기화 (CP_FLAGS_NONE)
    TexMetadata meta{};
    meta.width = width;
    meta.height = height;
    meta.depth = 1;
    meta.arraySize = arraySize;       // faces 총합
    meta.mipLevels = mipLevels;
    meta.format = outFmt;
    meta.dimension = TEX_DIMENSION_TEXTURE2D;
    meta.miscFlags = TEX_MISC_TEXTURECUBE;

    HRESULT hr = cubeArray.Initialize(meta, CP_FLAGS_NONE);
    if (FAILED(hr)) { wcerr << L"Initialize(meta) 실패\n"; return -1; }

    // 각 면 복사 (전체 영역 Rect 지정)
    for (size_t c = 0; c < cubeCount; ++c)
    {
        for (size_t f = 0; f < 6; ++f)
        {
            const Image* src = cubes[c].faces[f].GetImage(0, 0, 0);
            const Image* dst = cubeArray.GetImage(0, c * 6 + f, 0);

            Rect full(0, 0,
                static_cast<long>(src->width),
                static_cast<long>(src->height));

            hr = CopyRectangle(*src, full, *dst, TEX_FILTER_DEFAULT, 0, 0);
            if (FAILED(hr)) {
                wcerr << L"CopyRectangle fail: cube " << c << L", face " << f << L"\n";
                return -1;
            }
        }
    }

     //(선택) 밉맵 생성
     ScratchImage mipchain;
     if (SUCCEEDED(GenerateMipMaps(cubeArray.GetImages(), cubeArray.GetImageCount(),
                                   cubeArray.GetMetadata(), TEX_FILTER_DEFAULT, 0, mipchain))) {
         hr = SaveToDDSFile(mipchain.GetImages(), mipchain.GetImageCount(),
                            mipchain.GetMetadata(), DDS_FLAGS_NONE, outputDDS.c_str());
     } else
    {
        hr = SaveToDDSFile(cubeArray.GetImages(), cubeArray.GetImageCount(),
            cubeArray.GetMetadata(), DDS_FLAGS_NONE, outputDDS.c_str());
    }
    if (FAILED(hr)) { wcerr << L"DDS save fail\n"; return -1; }

    wcout << L"fin: " << outputDDS << L"\n";
    if (SUCCEEDED(hrCo)) CoUninitialize();
    return 0;
}
