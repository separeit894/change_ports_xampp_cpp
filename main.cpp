#include <iostream>
#include <fstream>
#include <vector>
#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Input.H>
#include <FL\Fl_Int_Input.H>

void write_in_file(Fl_Widget *w, void *data) {
    // 1. Приводим void* обратно к Fl_Input*
    Fl_Int_Input* input = static_cast<Fl_Int_Input*>(data);
    if (!input) return;

    std::ofstream out("other.txt");
    if (!out.is_open()) {
        std::cerr << "Ошибка открытия файла для записи\n";
        return;
    }

    // 2. Берём актуальный текст из поля ввода в момент нажатия
    out << input->value() << std::endl;

    out.close();
}


void write_in_file_xampp_control_ini(Fl_Widget *w, void *data) {
    // 1. Приводим void* обратно к Fl_Input*
    auto* inputs = static_cast<std::vector<Fl_Int_Input*>*>(data);
    if (!inputs) return;

    std::ofstream out("xampp_control.txt");
    if (!out.is_open()) {
        std::cerr << "Ошибка открытия файла для записи\n";
        return;
    }

    // 2. Берём актуальный текст из поля ввода в момент нажатия
    for(Fl_Int_Input* test : *inputs) {
        if(test != nullptr) {
            out << test->value() << std::endl;
        }
    }

    out.close();
}


void callback_ApacheButton(Fl_Widget *w, void *data) {
    unsigned short width = 500, height = 250;
    Fl_Window *window_button_apache = new Fl_Window(width,height, "Menu Button Apache");
    Fl_Int_Input *input = new Fl_Int_Input((width/2), (height/10), 100, 50, "Enter new port Apache : ");

    Fl_Button *button_Apply = new Fl_Button((width/3.5), (height/3),150,50, "Apply");
    button_Apply->type(FL_NORMAL_BUTTON);

    button_Apply->callback(write_in_file, input);

    window_button_apache->show();
}

void callback_ApacheSSLButton(Fl_Widget *w, void *data) {
    unsigned short width = 500, height = 250;
    Fl_Window *window_button_apachessl = new Fl_Window(width,height, "Menu Button ApacheSSL");
    Fl_Int_Input *input = new Fl_Int_Input((width/2), (height/10), 100, 50, "Enter new port ApacheSSL : ");

    Fl_Button *button_Apply = new Fl_Button((width/3.5), (height/3),150,50, "Apply");
    button_Apply->type(FL_NORMAL_BUTTON);

    button_Apply->callback(write_in_file, input);

    window_button_apachessl->show();
}

void callback_MySQLButton(Fl_Widget *w, void *data) {
    unsigned short width = 500, height = 250;
    Fl_Window *window_button_mysql = new Fl_Window(width,height, "Menu Button MySQL");
    Fl_Int_Input *input = new Fl_Int_Input((width/2), (height/10), 100, 50, "Enter new port MySQL : ");

    Fl_Button *button_Apply = new Fl_Button((width/3.5), (height/3),150,50, "Apply");
    button_Apply->type(FL_NORMAL_BUTTON);

    button_Apply->callback(write_in_file, input);

    window_button_mysql->show();
}

void callback_XamppControlButton(Fl_Widget *w, void *data) {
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
}
 
int main(int argc, char **argv) {
    unsigned short width = 600, height = 550;

    Fl_Window *window = new Fl_Window(width,height);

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