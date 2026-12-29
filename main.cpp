#include <iostream>
#include <vector>
#include <sstream>
#include <iomanip>
#include <ctime>

#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Input.H>
#include <FL\Fl_Int_Input.H>

#include "config_json/config_json.h"
#include "logging/logging.h"
#include "core/core.h"

const std::string VERSION = "0.0.8";
bool no_admin = IsUserAnAdmin() ? true : false;

std::wstring exePath = get_exe_path();

json paths_files = read_config();

void write_in_file_apache(Fl_Widget *w, void *data);
void write_in_file_apachessl(Fl_Widget *w, void *data);
void write_in_file_mysql(Fl_Widget *w, void *data);
void write_in_file_xampp_control_ini(Fl_Widget *w, void *data);

void callback_ApacheButton(Fl_Widget *w, void *data);
void callback_ApacheSSLButton(Fl_Widget *w, void *data);
void callback_MySQLButton(Fl_Widget *w, void *data);
void callback_XamppControlButton(Fl_Widget *w, void *data);
 
int main(int argc, char *argv[]) {
    unsigned short width = 600, height = 550;

    Fl_Window *window = new Fl_Window(width,height);

    std::string name_program = argv[0];
    int number = 25;
    
    
    std::ostringstream LOG_ENTRY;

    std::tm now = {};

    for(int i = 1; i < argc;i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            LOG_ENTRY.str("");
            LOG_ENTRY.clear();

            std::ostringstream DESCRIPTION;

            DESCRIPTION << std::endl << "Description : A simple script for changing Apache, ApacheSSL, MySQL ports in XAMPP" << std::endl
            << "\t-h, --help"<< std::setw(number) << " : Show help program" << std::endl
            << "\t-v, --version" <<std::setw(number) << " : Show version program" << std::endl
            << "\t--create-config" <<std::setw(number) << " : Create config for edit" << std::endl;
            
            now = get_time();

            LOG_ENTRY << std::put_time(&now, "%H:%M:%S") << " : " + name_program + " : --help" + DESCRIPTION.str(); 

            write_to_log_file(LOG_ENTRY.str());
            return 0;
        }
        if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--version") == 0) {
            LOG_ENTRY.str("");
            LOG_ENTRY.clear();

            now = get_time();
            LOG_ENTRY << std::put_time(&now, "%H:%M:%S") << " : " + name_program + " : -- version : " << VERSION;
            
            write_to_log_file(LOG_ENTRY.str());
            return 0;
        }  
        if (strcmp(argv[i], "--create-config") == 0) {
            LOG_ENTRY.str("");
            LOG_ENTRY.clear();
            
            now = get_time();
            LOG_ENTRY << std::put_time(&now, "%H:%M:%S") << " : " << name_program << " : --create-config : ";
            if (create_config()) {
                LOG_ENTRY << "File 'config.json' succesfuly create";
                write_to_log_file(LOG_ENTRY.str());
                return 0;
            }
        }
        if (strcmp(argv[i], "--no-admin") == 0) {
            LOG_ENTRY.str("");
            LOG_ENTRY.clear();
            no_admin = true;

            now = get_time();

            LOG_ENTRY << std::put_time(&now, "%H:%M:%S") << " : " << name_program << " : --no-admin : run succesfully";
            write_to_log_file(LOG_ENTRY.str());
        }
    }

    
    Fl_Button *button_Apache = new Fl_Button((width/3), (height/11),200,100, "Apache");
    button_Apache->type(FL_NORMAL_BUTTON);
    button_Apache->callback(callback_ApacheButton);

    Fl_Button *button_ApacheSSL = new Fl_Button((width/3), (height/3), 200,100, "ApacheSSL");
    button_ApacheSSL->type(FL_NORMAL_BUTTON);
    button_ApacheSSL->callback(callback_ApacheSSLButton);

    Fl_Button *button_MySQL = new Fl_Button((width/3), (height/1.8), 200,100, "MySQL");
    button_MySQL->type(FL_NORMAL_BUTTON);
    button_MySQL->callback(callback_MySQLButton);

    Fl_Button *button_xampp_control_ini = new Fl_Button((width/3.5), (height/1.3), 250,100, "Edit xampp control.ini\nAdministrator rights are required!");
    button_xampp_control_ini->type(FL_NORMAL_BUTTON);
    button_xampp_control_ini->callback(callback_XamppControlButton);

    window->end();
    window->show(argc, argv);
    return Fl::run();
}

void write_in_file_apache(Fl_Widget *w, void *data) {
    Fl_Int_Input* input = static_cast<Fl_Int_Input*>(data);
    if (!input) return;

    change_port_apache(paths_files["Apache Path"], std::atoi(input->value()));
    
}

void write_in_file_apachessl(Fl_Widget *w, void *data) {
    Fl_Int_Input* input = static_cast<Fl_Int_Input*>(data);
    if (!input) return;

    change_port_apachessl(paths_files["ApacheSSL Path"], std::atoi(input->value()));
}

void write_in_file_mysql(Fl_Widget *w, void *data) {
    Fl_Int_Input* input = static_cast<Fl_Int_Input*>(data);
    if (!input) return;

    change_port_mysql(paths_files["MySQL Path"], std::atoi(input->value()));
    change_port_phpmyadmin(paths_files["PhpMyAdmin Config"], std::atoi(input->value()));
}


void write_in_file_xampp_control_ini(Fl_Widget *w, void *data) {
    auto* inputs = static_cast<std::vector<Fl_Int_Input*>*>(data);
    if (!inputs) return;

    change_ports_xampp_control_ini(paths_files["Xampp Control INI"], *inputs);
}


void callback_ApacheButton(Fl_Widget *w, void *data) {
    unsigned short width = 500, height = 250;
    Fl_Window *window_button_apache = new Fl_Window(width,height, "Menu Button Apache");
    Fl_Int_Input *input = new Fl_Int_Input((width/2), (height/10), 100, 50, "Enter new port Apache : ");

    Fl_Button *button_Apply = new Fl_Button((width/3.5), (height/3), 150, 50, "Apply");
    button_Apply->type(FL_NORMAL_BUTTON);

    button_Apply->callback(write_in_file_apache, input);

    window_button_apache->show();
}

void callback_ApacheSSLButton(Fl_Widget *w, void *data) {
    unsigned short width = 500, height = 250;
    Fl_Window *window_button_apachessl = new Fl_Window(width,height, "Menu Button ApacheSSL");
    Fl_Int_Input *input = new Fl_Int_Input((width/2), (height/10), 100, 50, "Enter new port ApacheSSL : ");

    Fl_Button *button_Apply = new Fl_Button((width/3.5), (height/3),150,50, "Apply");
    button_Apply->type(FL_NORMAL_BUTTON);

    button_Apply->callback(write_in_file_apachessl, input);

    window_button_apachessl->show();
}

void callback_MySQLButton(Fl_Widget *w, void *data) {
    unsigned short width = 500, height = 250;
    Fl_Window *window_button_mysql = new Fl_Window(width,height, "Menu Button MySQL");
    Fl_Int_Input *input = new Fl_Int_Input((width/2), (height/10), 100, 50, "Enter new port MySQL : ");

    Fl_Button *button_Apply = new Fl_Button((width/3.5), (height/3),150,50, "Apply");
    button_Apply->type(FL_NORMAL_BUTTON);

    button_Apply->callback(write_in_file_mysql, input);

    window_button_mysql->show();
}

void callback_XamppControlButton(Fl_Widget *w, void *data) {
    std::tm now;
    std::ostringstream LOG_ENTRY;
    if(no_admin) {
        unsigned short width = 500, height = 250;
        Fl_Window *window_button_xamppcontrol = new Fl_Window(width,height, "Menu Button Xampp Control");

        Fl_Int_Input *input = new Fl_Int_Input((width/2), (height/10), 100, 50, "Enter new port Apache : ");
        Fl_Int_Input *input2 = new Fl_Int_Input((width/2), (height/3), 100, 50, "Enter new port ApacheSSL : ");
        Fl_Int_Input *input3 = new Fl_Int_Input((width/2), (height/1.8), 100, 50, "Enter new port MySQL : ");
        Fl_Button *button_Apply = new Fl_Button((width/3.5), (height/1.3),150,50, "Apply");
        button_Apply->type(FL_NORMAL_BUTTON);

        auto* inputs = new std::vector<Fl_Int_Input*> {input, input2, input3};
        button_Apply->callback(write_in_file_xampp_control_ini, inputs);

        window_button_xamppcontrol->end();
        window_button_xamppcontrol->show();
    } else {

        HINSTANCE ret = ShellExecuteW(NULL, L"runas", exePath.c_str(), L"", NULL, 5);
        if((INT_PTR)ret > 32) {
            return;
        } else {
            LOG_ENTRY.clear();
            LOG_ENTRY.str("");

            now = get_time();
            LOG_ENTRY << std::put_time(&now, "%H:%M:%S")  << " : It didn’t work to restart the program with administrator privileges.";

            write_to_log_file(LOG_ENTRY.str());
        }
    }
}