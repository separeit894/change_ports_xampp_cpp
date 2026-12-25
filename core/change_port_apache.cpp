#include "core.h"


void change_port_apache(std::string path_apache, int port) 
{
    create_backup_file_Apache(path_apache);

    std::vector<std::string> data_read_file;
    read_file(&path_apache, &data_read_file);

    std::ostringstream Line_Listen, Line_ServerName;

    int number_line_Listen = 0, number_line_ServerName = 0;
    bool find_line_Listen = false, find_line_ServerName = false;
    
    int pos, pos2;
    for(int i = 0; i < data_read_file.size(); i++) {
        pos = data_read_file[i].find("Listen"), pos2 = data_read_file[i].find("ServerName");
        if(!find_line_Listen) {
            if(pos != std::string::npos && data_read_file[i][0] != '#') {
                number_line_Listen = i;
                find_line_Listen = true;

                int pos_in_line = data_read_file[i].find(' ') + 1;
                std::string start_line = data_read_file[i].substr(0, pos_in_line);

                Line_Listen << start_line << port;
            }
        } 
        
        if(!find_line_ServerName) {
            if(pos2 != std::string::npos && data_read_file[i][0] != '#') {
                number_line_ServerName = i;
                find_line_ServerName = true;

                int pos_in_line = data_read_file[i].find(':') + 1;
                std::string start_line = data_read_file[i].substr(0, pos_in_line);

                Line_ServerName << start_line << port;
            }
        }
    }

    data_read_file[number_line_Listen] = Line_Listen.str();
    data_read_file[number_line_ServerName] = Line_ServerName.str();
    
    write_in_file(&path_apache, &data_read_file, "Apache port change was successful");
}
