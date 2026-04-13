#include "SpecUtils/SpecFile.h"
#include "SpecUtils/EnergyCalibration.h"
#include <fstream>
#include <string>
#include <windows.h>

using namespace SpecUtils;

extern "C"
{

    __declspec(dllexport)
        int Test()
    {
        return 123;
    }

    __declspec(dllexport)
        void* Open(const wchar_t* filename, const wchar_t* orig_file_ending)
    {
        try
        {
            wchar_t shortPath[MAX_PATH];
            DWORD len = GetShortPathNameW(filename, shortPath, MAX_PATH);
            if (len == 0) return nullptr;
            int size = WideCharToMultiByte(CP_ACP, 0, shortPath, -1, nullptr, 0, nullptr, nullptr);
            std::string path(size, 0);
            WideCharToMultiByte(CP_ACP, 0,  shortPath, -1, path.data(), size, nullptr, nullptr);
            std::string ending;
            if (orig_file_ending && orig_file_ending[0] != 0)
            {
                int eSize = WideCharToMultiByte(CP_ACP, 0, orig_file_ending, -1, nullptr, 0, nullptr, nullptr);
                ending.resize(eSize);
                WideCharToMultiByte(CP_ACP, 0, orig_file_ending, -1, ending.data(), eSize, nullptr, nullptr);
            }
            auto f = new SpecFile();

            if (!f->load_file(path, ParserType::Auto, ending))
            {
                delete f;
                return nullptr;
            }

            return f;
        }
        catch (...)
        {
            return nullptr;
        }
    }

    __declspec(dllexport)
        void Close(void* ptr)
    {
        delete (SpecFile*)ptr;
    }

    __declspec(dllexport)
        int GetMeasurementsCount(void* ptr)
    {
        auto f = (SpecFile*)ptr;
        auto measurements = f->measurements();

        return (int)measurements.size();
    }

    __declspec(dllexport)
        int GetChannelCount(void* ptr, int m_num)
    {
        auto f = (SpecFile*)ptr;
        auto measurements = f->measurements();
        auto m = measurements[m_num];

        return (int)m->gamma_counts()->size();
    }

    __declspec(dllexport)
        double GetTotalCounts(void* ptr, int m_num)
    {
        auto f = (SpecFile*)ptr;
        auto measurements = f->measurements();
        auto m = measurements[m_num];

        return m->gamma_count_sum();
    }

    __declspec(dllexport)
        const float* GetSpectrum(void* ptr, int m_num, int* size)
    {
        auto f = (SpecFile*)ptr;
        auto measurements = f->measurements();
        auto m = measurements[m_num];
        auto counts = m->gamma_counts();
        if (!counts)
        {
            *size = 0;
            return nullptr;
        }
        *size = (int)counts->size();

        return counts->data();
    }

    __declspec(dllexport)
        double GetLiveTime(void* ptr, int m_num)
    {
        auto f = (SpecFile*)ptr;
        auto measurements = f->measurements();
        auto m = measurements[m_num];

        return m->live_time();
    }

    __declspec(dllexport)
        double GetRealTime(void* ptr, int m_num)
    {
        auto f = (SpecFile*)ptr;
        auto measurements = f->measurements();
        auto m = measurements[m_num];

        return m->real_time();
    }

    __declspec(dllexport)
        int GetEnergyCalType(void* ptr, int m_num)
    {
        auto f = (SpecFile*)ptr;
        auto measurements = f->measurements();
        auto m = measurements[m_num];
        auto cal = m->energy_calibration();
        if (!cal) return -1;

        return (int)cal->type();
    }

    __declspec(dllexport)
        int GetSourceType(void* ptr, int m_num)
    {
        auto f = (SpecFile*)ptr;
        auto measurements = f->measurements();
        auto m = measurements[m_num];

        return (int)m->source_type();
    }

    __declspec(dllexport)
        int64_t GetStartTime(void* ptr, int m_num)
    {
        auto f = (SpecFile*)ptr;
        auto measurements = f->measurements();
        auto m = measurements[m_num];
        auto tp = m->start_time();
        if (tp.time_since_epoch().count() == 0) return 0;
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(tp.time_since_epoch());

        return (int64_t)ms.count();
    }

    __declspec(dllexport)
        const float* GetEnergyCalibrationCoefficients(void* ptr, int m_num, int* size)
    {
        auto f = (SpecFile*)ptr;
        auto measurements = f->measurements();
        auto m = measurements[m_num];
        auto cal = m->energy_calibration();
        if (!cal)
        {
            *size = 0;
            return nullptr;
        }
        const std::vector<float>& coeff = cal->coefficients();
        *size = (int)coeff.size();
        if (coeff.empty()) return nullptr;

        return coeff.data();
    }

    __declspec(dllexport)
        const float* GetEnergyCalibrationChannelEnergies(void* ptr, int m_num, int* size)
    {
        auto f = (SpecFile*)ptr;
        auto measurements = f->measurements();
        auto m = measurements[m_num];
        auto cal = m->energy_calibration();
        if (!cal)
        {
            *size = 0;
            return nullptr;
        }
        auto energies = cal->channel_energies();
        if (!energies)
        {
            *size = 0;
            return nullptr;
        }
        *size = (int)energies->size();
        if (energies->empty()) return nullptr;

        return energies->data();
    }
}