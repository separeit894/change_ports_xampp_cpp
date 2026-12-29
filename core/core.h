#pragma once
#ifndef CORE_H
#define CORE_H

#include <iostream>
#include <ctime>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <vector>

#include <windows.h>
#include <shellapi.h>
#include <shlobj.h>

#include <FL\Fl_Int_Input.H>
#include <FL\fl_ask.H>

#include "../create_backup_files/create_backup_files.h"
#include "../logging/logging.h"

std::tm get_time();
const std::wstring get_exe_path();
void change_port_apache(std::string path_apache, int port);
void change_port_apachessl(std::string path_apachessl, int port);
void change_port_mysql(std::string path_mysql, int port);
void change_port_phpmyadmin(std::string path_phpmyadmin, int port);
void change_ports_xampp_control_ini(std::string path_xampp_control_ini, std::vector<Fl_Int_Input*> inputs);

void read_file(const std::string* path_apache, std::vector<std::string>* data);
void write_in_file(const std::string* path_apache, const std::vector<std::string>* data, const std::string msg);

#endif