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

int main()
{
    // MakePillar(imageFiles, emptyFile);
    MakeBlock("blocks/*.png");

    return 0;
}
