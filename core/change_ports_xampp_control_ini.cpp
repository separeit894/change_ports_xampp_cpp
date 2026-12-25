#include "core.h"

void change_ports_xampp_control_ini(std::string path_xampp_control_ini, std::vector<Fl_Int_Input*> inputs) {
    create_backup_file_xampp_control_ini(path_xampp_control_ini);

    int port_Apache = std::atoi(inputs[0]->value()), 
    port_ApacheSSL = std::atoi(inputs[1]->value()), 
    port_MySQL = std::atoi(inputs[2]->value());

    bool in_section = false;
    std::string need_find_line = "[ServicePorts]";
    int number_lines = 0, number_line_Apache = 0, number_line_ApacheSSL = 0, number_line_MySQL = 0;

    std::vector<std::string> read_file_xampp_control_ini;
    read_file(&path_xampp_control_ini, &read_file_xampp_control_ini);
    
    int pos1, pos2, pos3;
    
    for(int i = 0; i < read_file_xampp_control_ini.size(); i++) {

        if(read_file_xampp_control_ini[i].find(need_find_line) != std::string::npos) {
            in_section = true;
            continue;
        }

        if(in_section) {
            pos1 = read_file_xampp_control_ini[i].find("Apache");
            pos2 = read_file_xampp_control_ini[i].find("ApacheSSL");
            pos3 = read_file_xampp_control_ini[i].find("MySQL");
            if(pos1 != std::string::npos) {
                number_line_Apache = i;
                if(port_Apache == 0) {
                    continue;
                } else {
                    int pos_in_line = read_file_xampp_control_ini[i].find('=') + 1;
                    std::string start_line = read_file_xampp_control_ini[i].substr(0, pos_in_line);
                    if(start_line == "Apache=") {
                        std::ostringstream line_apache;
                        line_apache << start_line << port_Apache;
                        
                        read_file_xampp_control_ini[number_line_Apache] = line_apache.str();
                    }
                }
            } 
            
            if(pos2 != std::string::npos) {
                number_line_ApacheSSL = i;
                if(port_ApacheSSL == 0) {
                    continue;
                } else {
                    int pos_in_line = read_file_xampp_control_ini[i].find('=') + 1;
                    std::string start_line = read_file_xampp_control_ini[i].substr(0, pos_in_line);

                    std::ostringstream line_apachessl;
                    line_apachessl << start_line << port_ApacheSSL;
                    read_file_xampp_control_ini[number_line_ApacheSSL] = line_apachessl.str();
                }
            } 
            
            if(pos3 != std::string::npos) {
                number_line_MySQL = i;
                if(port_MySQL == 0) {
                    continue;
                } else {
                    int pos_in_line = read_file_xampp_control_ini[i].find('=') + 1;
                    std::string start_line = read_file_xampp_control_ini[i].substr(0, pos_in_line);

                    std::ostringstream line_mysql;
                    line_mysql << start_line << port_MySQL;
                    read_file_xampp_control_ini[number_line_MySQL] = line_mysql.str();
                }
            }
        }
        
        if(in_section && read_file_xampp_control_ini[i][0] == '[') {
            break;
        }
    }
    
    write_in_file(&path_xampp_control_ini, &read_file_xampp_control_ini, "The port(s) change in xampp-control.ini was successful");
}
