#pragma once
#ifndef CORE_H
#define CORE_H

#include <iostream>
#include <ctime>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <vector>

#include <FL\Fl_Int_Input.H>

#include "../create_backup_files/create_backup_files.h"

std::tm get_time();
void change_port_apache(std::string path_apache, int port);
void change_port_apachessl(std::string path_apachessl, int port);
void change_port_mysql(std::string path_mysql, int port);
void change_port_phpmyadmin(std::string path_phpmyadmin, int port);

#endif