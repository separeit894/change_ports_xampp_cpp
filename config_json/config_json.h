#pragma once
#ifndef CONFIG_JSON_H
#define CONFIG_JSON_H

#include <iostream>
#include <fstream>
#include <filesystem>
#include <ctime>
#include <sstream>
#include <iomanip>

#include "../include/json.hpp"
#include "../logging/logging.h"
#include "../core/core.h"

using json = nlohmann::json;

bool create_config();
json read_config();

#endif