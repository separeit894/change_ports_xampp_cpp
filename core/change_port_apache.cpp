#include "core.h"


void change_port_apache(std::string path_apache, int port) 
{
    create_backup_file_Apache(path_apache);

    std::vector<std::string> read_file;
    std::string line;
    std::ostringstream Line_Listen, Line_ServerName;

    int number_line_Listen = 0, number_line_ServerName = 0, number_lines = 0;
    bool find_line_Listen = false, find_line_ServerName = false;

    std::ifstream read_file_httpd;
    read_file_httpd.open(path_apache);
    
    int pos, pos2;
    while(std::getline(read_file_httpd, line)) {
        read_file.push_back(line);
        pos = line.find("Listen"), pos2 = line.find("ServerName");
        if(pos != std::string::npos && line[0] != '#') {
            number_line_Listen = number_lines;
            find_line_Listen = true;

            int pos_in_line = line.find(' ') + 1;
            std::string start_line = line.substr(0, pos_in_line);

            Line_Listen << start_line << port;
        } 
        else if(pos2 != std::string::npos && line[0] != '#') {
            number_line_ServerName = number_lines;
            find_line_ServerName = true;

            int pos_in_line = line.find(':') + 1;
            std::string start_line = line.substr(0, pos_in_line);

            Line_ServerName << start_line << port;
        }
        
        number_lines++;
    }
    read_file_httpd.close();

    read_file[number_line_Listen] = Line_Listen.str();
    read_file[number_line_ServerName] = Line_ServerName.str();

    std::ofstream write_in_file;
    write_in_file.open(path_apache);

    for(std::string line : read_file) {
        write_in_file << line << std::endl;
    }

    write_in_file.close();
}