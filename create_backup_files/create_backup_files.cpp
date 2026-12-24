#include "create_backup_files.h"

std::string folder_backup = "backup";

bool create_folder_with_name_backup() {
    
    if(fs::exists(folder_backup) && fs::is_directory(folder_backup)) 
    {
        return true;
    } else {
        fs::create_directory(folder_backup);
        return true;
    }
}


void create_backup_file_Apache(std::string Apache_File_Path) 
{
    if(fs::exists(Apache_File_Path) && fs::is_regular_file(Apache_File_Path)) {
        if(create_folder_with_name_backup()) 
        {
            fs::copy(Apache_File_Path, folder_backup, fs::copy_options(1));
        }
    }
}

void create_backup_file_ApacheSSL(std::string ApacheSSL_File_Path) 
{
    if(fs::exists(ApacheSSL_File_Path) && fs::is_regular_file(ApacheSSL_File_Path)) {
        if(create_folder_with_name_backup()) 
        {
            fs::copy(ApacheSSL_File_Path, folder_backup, fs::copy_options(1));
        }
    }
}

void create_backup_file_MySQL(std::string MySQL_File_Path) 
{
    if(fs::exists(MySQL_File_Path) && fs::is_regular_file(MySQL_File_Path)) {
        if(create_folder_with_name_backup()) 
        {
            fs::copy(MySQL_File_Path, folder_backup, fs::copy_options(1));
        }
    }
}

void create_backup_file_phpMyAdmin(std::string phpMyAdmin_File_Path) 
{
    if(fs::exists(phpMyAdmin_File_Path) && fs::is_regular_file(phpMyAdmin_File_Path)) {
        if(create_folder_with_name_backup()) 
        {
            fs::copy(phpMyAdmin_File_Path, folder_backup, fs::copy_options(1));
        }
    }
}

void create_backup_file_xampp_control_ini(std::string xampp_control_ini_File_Path) 
{
    if(fs::exists(xampp_control_ini_File_Path) && fs::is_regular_file(xampp_control_ini_File_Path)) {
        if(create_folder_with_name_backup()) 
        {
            fs::copy(xampp_control_ini_File_Path, folder_backup, fs::copy_options(1));
        }
    }
}