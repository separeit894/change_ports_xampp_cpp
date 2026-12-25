#include "core.h"


void read_file(const std::string* path_apache, std::vector<std::string>* data) 
{
    try {
        std::ifstream read_file_httpd;
        read_file_httpd.open(*path_apache);

        std::string line;

        while(std::getline(read_file_httpd, line)) {
            data->push_back(line);
        }
        read_file_httpd.close();
    } catch (const std::exception& e) {
        fl_alert(e.what());
    }
}

void write_in_file(const std::string* path_apache, const std::vector<std::string>* data, const std::string msg) 
{
    try {
        std::ofstream write_in_file;
        write_in_file.open(*path_apache);

        for(const std::string line : *data) {
            write_in_file << line << std::endl;
        }

        write_in_file.close();

        if(!msg.empty()) fl_message(msg.c_str());
    } catch (const std::exception& e) {
        fl_alert(e.what());
    }
}