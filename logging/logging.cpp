#include "logging.h"

void write_to_log_file(std::string text) {
    std::fstream log_file("CPX.log", std::ios::app);
    log_file << text << std::endl;
}