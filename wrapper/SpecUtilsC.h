#pragma once

#ifdef _WIN32
#define API __declspec(dllexport)
#else
#define API
#endif

extern "C"
{

API void* Spec_Open(const char* filename);
API void  Spec_Close(void* ptr);

API int Spec_GetSpectrumCount(void* ptr);
API int Spec_GetChannelCount(void* ptr, int spectrum);

API double Spec_GetCount(void* ptr, int spectrum, int channel);
API double Spec_GetEnergy(void* ptr, int spectrum, int channel);

API double Spec_GetLiveTime(void* ptr, int spectrum);
API double Spec_GetRealTime(void* ptr, int spectrum);

}