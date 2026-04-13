#include "SpecUtils/SpecFile.h"
#include "SpecUtils/EnergyCalibration.h"

#include <iostream>
#include <windows.h>
#include <filesystem>

using namespace SpecUtils;

int main()
{
    std::wstring filename =
        L"C:\\Users\\moroz\\OneDrive\\Desktop\\WT-20_1_1_1_Дента-120_0cm.spe";

    // проверить оригинальный путь
    if (!std::filesystem::exists(filename))
    {
        std::wcout << L"File not found: " << filename << std::endl;
        return 1;
    }

    // получить short path
    wchar_t shortPath[MAX_PATH];

    DWORD len = GetShortPathNameW(
        filename.c_str(),
        shortPath,
        MAX_PATH);

    if (len == 0)
    {
        std::wcout << L"GetShortPathName failed\n";
        return 1;
    }

    // wchar -> ANSI
    char ansiPath[MAX_PATH];

    WideCharToMultiByte(
        CP_ACP,
        0,
        shortPath,
        -1,
        ansiPath,
        MAX_PATH,
        nullptr,
        nullptr);

    // открыть SpecUtils
    SpecFile f;

    bool ok = f.load_file(
        std::string(ansiPath),
        ParserType::Auto,
        std::string());

    if (!ok)
    {
        std::cout << "SpecUtils open failed\n";
        std::cout << "Path: " << ansiPath << std::endl;
        return 1;
    }

    auto measurements = f.measurements();

    if (measurements.empty())
    {
        std::cout << "no measurements\n";
        return 1;
    }

    auto m = measurements[0];

    auto cal = m->energy_calibration();

    if (cal)
    {
        auto type = cal->type();
        std::cout << "type = " << (int)type << std::endl;
    }
    else
    {
        std::cout << "no calibration\n";
    }

    return 0;
}