#include "core.h"

std::tm get_time() {
    std::time_t now = std::time(nullptr);
    std::tm local_tm = {};
    localtime_s(&local_tm, &now);

    return local_tm;
}