#include "core.h"

void change_port_apachessl(std::string path_apachessl, int port) 
{
    create_backup_file_ApacheSSL(path_apachessl);

    std::vector<std::string> read_file;
    std::string line;
    std::ostringstream Line_Listen, Line_VirtualHost;

    int number_line_Listen = 0, number_line_VirtualHost = 0, number_lines = 0;
    bool find_line_Listen = false, find_line_Line_VirtualHost = false;

    std::ifstream read_file_httpdssl;
    read_file_httpdssl.open(path_apachessl);
    
    int pos, pos2;
    while(std::getline(read_file_httpdssl, line)) {
        read_file.push_back(line);
        pos = line.find("Listen"), pos2 = line.find("<VirtualHost _default_:");
        if(pos != std::string::npos && line[0] != '#') {
            number_line_Listen = number_lines;
            find_line_Listen = true;

            int pos_in_line = line.find(' ') + 1;
            std::string start_line = line.substr(0, pos_in_line);

            Line_Listen << start_line << port;
        } 
        else if(pos2 != std::string::npos && line[0] != '#') {
            number_line_VirtualHost = number_lines;
            find_line_Line_VirtualHost = true;

            int pos_in_line = line.find(':') + 1;
            std::string start_line = line.substr(0, pos_in_line);

            Line_VirtualHost << start_line << port << '>';
        }
        
        number_lines++;
    }
    read_file_httpdssl.close();

    read_file[number_line_Listen] = Line_Listen.str();
    read_file[number_line_VirtualHost] = Line_VirtualHost.str();

    std::ofstream write_in_file;
    write_in_file.open(path_apachessl);

    for(std::string line : read_file) {
        write_in_file << line << std::endl;
    }

    write_in_file.close();
}