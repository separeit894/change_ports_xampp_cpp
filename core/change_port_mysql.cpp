#include "core.h"

void change_port_mysql(std::string path_mysql, int port)
{
    create_backup_file_MySQL(path_mysql);

    std::vector<std::string> read_file_my_ini;
    read_file(&path_mysql, &read_file_my_ini);

    std::ostringstream Line_port;

    int number_line_port = 0;

    
    int pos;
    for(int i = 0; i < read_file_my_ini.size(); i++) {
        pos = read_file_my_ini[i].find("port");
        if(pos != std::string::npos && read_file_my_ini[i][0] != '#') {
            number_line_port = i;
            int pos_in_line = read_file_my_ini[i].find('=') + 2;
            std::string start_line = read_file_my_ini[i].substr(0, pos_in_line);

            Line_port << start_line << port;
            read_file_my_ini[number_line_port] = Line_port.str();

            Line_port.clear();
            Line_port.str("");
        }
    }

    write_in_file(&path_mysql, &read_file_my_ini, "MySQL port change was successful");
}

void change_port_phpmyadmin(std::string path_phpmyadmin, int port) {
    create_backup_file_phpMyAdmin(path_phpmyadmin);

    std::vector<std::string> read_file_config;
    read_file(&path_phpmyadmin, &read_file_config);

    std::ostringstream Line_port;

    int number_line_port = 0;
    bool find_line_port = false;

    int pos;

    std::string need_find_str = "$cfg['Servers'][$i]['port']";

    for(int i = 0; i < read_file_config.size(); i++) {
        pos = read_file_config[i].find(need_find_str);
        if(pos != std::string::npos && read_file_config[i][0] != '#') {
            number_line_port = i; 
            find_line_port = true;

            int pos_in_line = read_file_config[i].find('=') + 2;
            
            std::string start_line = read_file_config[i].substr(0, pos_in_line);

            Line_port << start_line << "'" << port << "';"; 
            read_file_config[number_line_port] = Line_port.str();
        }
    }

    if(!find_line_port) {
        Line_port.clear();
        Line_port.str("");

        Line_port << need_find_str << " = '" << port << "';";
        read_file_config.insert(read_file_config.begin() + 21, Line_port.str());
    }

    write_in_file(&path_phpmyadmin, &read_file_config, "");
}