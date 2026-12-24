#include "core.h"

void change_port_mysql(std::string path_mysql, int port)
{
    create_backup_file_MySQL(path_mysql);

    std::vector<std::string> read_file_my_ini;
    std::string line;
    std::ostringstream Line_port;

    int number_line_port = 0, number_lines = 0;
    bool find_line_port = false;

    std::ifstream read_file_mysql_my_ini;
    read_file_mysql_my_ini.open(path_mysql);
    
    int pos;
    while(std::getline(read_file_mysql_my_ini, line)) {
        read_file_my_ini.push_back(line);
        pos = line.find("port");
        if(pos != std::string::npos && line[0] != '#') {
            number_line_port = number_lines, find_line_port = true;

            int pos_in_line = line.find('=') + 2;
            std::string start_line = line.substr(0, pos_in_line);

            Line_port << start_line << port;
            read_file_my_ini[number_line_port] = Line_port.str();

            Line_port.clear();
            Line_port.str("");
        } 
        
        number_lines++;
    }
    read_file_mysql_my_ini.close();

    std::ofstream write_in_file_mysql_my_ini;
    write_in_file_mysql_my_ini.open(path_mysql);

    for(std::string line : read_file_my_ini) {
        write_in_file_mysql_my_ini << line << std::endl;
    }

    write_in_file_mysql_my_ini.close();
}

void change_port_phpmyadmin(std::string path_phpmyadmin, int port) {
    create_backup_file_phpMyAdmin(path_phpmyadmin);

    std::vector<std::string> read_file_config;
    std::string line;
    std::ostringstream Line_port;

    int number_line_port = 0, number_lines = 0;
    bool find_line_port = false;


    std::ifstream read_file_config_phpmyadmin;
    read_file_config_phpmyadmin.open(path_phpmyadmin);
    int pos;

    std::string need_find_str = "$cfg['Servers'][$i]['port']";

    while(std::getline(read_file_config_phpmyadmin, line)) {
        read_file_config.push_back(line);
        pos = line.find(need_find_str);
        if(pos != std::string::npos && line[0] != '#') {
            number_line_port = number_lines; 
            find_line_port = true;

            int pos_in_line = line.find('=') + 2;
            
            std::string start_line = line.substr(0, pos_in_line);

            Line_port << start_line << "'" << port << "';"; 
            read_file_config[number_line_port] = Line_port.str();
        }

        number_lines++;
    }
    read_file_config_phpmyadmin.close();

    if(!find_line_port) {
        Line_port.clear();
        Line_port.str("");

        Line_port << need_find_str << " = '" << port << "';";
        read_file_config.insert(read_file_config.begin() + 21, Line_port.str());
    }

    std::ofstream write_in_file;
    write_in_file.open(path_phpmyadmin);
    for(std::string line: read_file_config) {
        write_in_file << line << std::endl;
    }
    write_in_file.close();
}