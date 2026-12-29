#include "core.h"

std::tm get_time() {
    std::time_t now = std::time(nullptr);
    std::tm local_tm = {};
    localtime_s(&local_tm, &now);

    return local_tm;
}

const std::wstring get_exe_path() {
    wchar_t exePath[MAX_PATH];
    DWORD length = GetModuleFileNameW(NULL, exePath, MAX_PATH);

    return std::wstring(exePath, length);
}