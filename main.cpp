#include <iostream>
#include <fstream>
#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Input.H>


void write_in_file(Fl_Widget *w, void *data) {
    // 1. Приводим void* обратно к Fl_Input*
    Fl_Input *input = static_cast<Fl_Input*>(data);
    if (!input) return;

    std::ofstream out("test.txt");
    if (!out.is_open()) {
        std::cerr << "Ошибка открытия файла для записи\n";
        return;
    }

    // 2. Берём актуальный текст из поля ввода в момент нажатия
    out << input->value() << std::endl;
}


void callback_ApacheButton(Fl_Widget *w, void *data) {
    unsigned short width = 500, height = 250;
    Fl_Window *window_button_apache = new Fl_Window(width,height, "Menu Button Apache");
    Fl_Input *input = new Fl_Input((width/2), (height/10), 100, 50, "Enter new port Apache : ");

    Fl_Button *button_Apply = new Fl_Button((width/3.5), (height/3),150,50, "Apply");
    button_Apply->type(FL_NORMAL_BUTTON);

    button_Apply->callback(write_in_file, input);



    window_button_apache->show();
}
 
int main(int argc, char **argv) {
    unsigned short width = 600, height = 550;

    Fl_Window *window = new Fl_Window(width,height);

    Fl_Button *button_Apache = new Fl_Button((width/3), (height/11),200,100, "Apache");
    button_Apache->type(FL_NORMAL_BUTTON);
    button_Apache->callback(callback_ApacheButton);

    Fl_Button *button_ApacheSSL = new Fl_Button((width/3), (height/3), 200,100, "ApacheSSL");
    button_ApacheSSL->type(FL_NORMAL_BUTTON);

    Fl_Button *button_MySQL = new Fl_Button((width/3), (height/1.8), 200,100, "MySQL");
    button_MySQL->type(FL_NORMAL_BUTTON);

    Fl_Button *button_xampp_control_ini = new Fl_Button((width/3.5), (height/1.3), 250,100, "Edit xampp control.ini\nAdministrator rights are required!");
    button_xampp_control_ini->type(FL_NORMAL_BUTTON);

    window->end();
    window->show(argc, argv);
    return Fl::run();
}