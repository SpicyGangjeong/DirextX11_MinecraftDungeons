#include <iostream>
#include <filesystem>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <string>

namespace fs = std::filesystem;

int MakePillar() {

    const std::string BlocksDir = "./blocks";
    const std::string emptyFile = "./Empty.png";

    std::vector<fs::path> imageFiles;

    // ./Tiles/ 안의 파일 탐색
    for (const auto& entry : fs::directory_iterator(BlocksDir))
    {
        if (entry.is_regular_file())
        {
            const auto& path = entry.path();
            imageFiles.push_back(path);
        }
    }
    // 알파벳 순 정렬
    std::sort(imageFiles.begin(), imageFiles.end());

    for (auto& pathIter : imageFiles) {

        // texassemble 명령어 생성
        std::string command =
            "texassemble cube "
            + pathIter.string() + " "
            + pathIter.string() + " "
            + emptyFile + " "
            + emptyFile + " "
            + pathIter.string() + " "
            + pathIter.string() + " -f B8G8R8A8_UNORM -o "
            + pathIter.filename().replace_extension(".dds").string();

        std::cout << "===================================" << std::endl;
        std::cout << "[실행 명령어]: " << command << std::endl;
        std::cout << "===================================" << std::endl;

        int result = std::system(command.c_str());
        if (result != 0)
        {
            std::cerr << "[오류] texassemble 실행 실패.\n";
            return 1;
        }

        std::cout << "[성공] " << pathIter.filename().replace_extension(".dds") << " 생성 완료.\n";
    }
}
int MakeBlock(const std::string inPath) {

    // texassemble 명령어 생성
    std::string command = "texassemble array -f B8G8R8A8_UNORM -o BlocksArray.dds " + inPath;

    std::cout << "===================================" << std::endl;
    std::cout << "[실행 명령어]: " << command << std::endl;
    std::cout << "===================================" << std::endl;

    int result = std::system(command.c_str());
    if (result != 0)
    {
        std::cerr << "[오류] texassemble 실행 실패.\n";
        return 1;
    }
}
int MakeMipMapTex(const std::string& inputDir, const std::string& outputDir) {
    std::error_code ec;
    fs::create_directories(outputDir, ec);
    if (ec) {
        std::cerr << "[오류] 출력 디렉토리 생성 실패: " << outputDir << "\n";
        return 1;
    }

    int failCount = 0;

    for (const auto& p : fs::directory_iterator(inputDir)) {
        if (!p.is_regular_file()) continue;

        // 확장자 소문자 비교(.png/.jpg 등 확장 가능)
        auto ext = p.path().extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
        if (ext != ".png") continue;

        // 출력 경로 생성 (OS에 맞는 구분자 사용)
        fs::path outPath = fs::path(outputDir) / p.path().stem();
        outPath.replace_extension(".dds");

        // texconv 명령어 구성
        // -m 0: 모든 밉맵 생성
        // -f BC7_UNORM: 권장 압축 포맷(DX11+)
        // -y: 덮어쓰기 허용
        // -o: 출력 디렉토리
        std::string command =
            std::string("texconv -f BC7_UNORM -m 0 -y -o \"") + outputDir + "\" \"" + p.path().string() + "\"";

        //std::cout << "===================================\n";
        //std::cout << "[실행 명령어]: " << command << "\n";
        //std::cout << "===================================\n";

        int result = std::system(command.c_str());
        if (result != 0) {
            std::cerr << "[오류] texconv 실행 실패: " << p.path().string() << "\n";
            ++failCount;
            continue;
        }

        //std::cout << "[성공] " << outPath.filename().string() << " 생성 완료.\n";
    }

    return failCount == 0 ? 0 : 1;
}

int main()
{
    //MakePillar(imageFiles, emptyFile);
    //MakeBlock("blocks/*.png");
    MakeMipMapTex("TargetTexture", "DDSOutput");
    return 0;
}
