#pragma once
#ifndef CREATE_BACKUP_FILES_H
#define CREATE_BACKUP_FILES_H
#include <iostream>
#include <filesystem>

namespace fs = std::filesystem;

bool create_folder_with_name_backup();
void create_backup_file_Apache(std::string Apache_File_Path);
void create_backup_file_ApacheSSL(std::string ApacheSSL_File_Path);
void create_backup_file_MySQL(std::string MySQL_File_Path);
void create_backup_file_phpMyAdmin(std::string phpMyAdmin_File_Path);
void create_backup_file_xampp_control_ini(std::string xampp_control_ini_File_Path);

#endif