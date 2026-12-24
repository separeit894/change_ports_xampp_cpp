#include "config_json.h"


const std::string FILENAME = "config.json";

json default_paths = {
        {"Auto-Load", "n"},
        {"Apache Path", "apache/conf/httpd.conf"},
        {"ApacheSSL Path", "apache/conf/extra/httpd-ssl.conf"},
        {"MySQL Path", "mysql/bin/my.ini"},
        {"PhpMyAdmin Config", "phpMyAdmin/config.inc.php"},
        {"Xampp Control INI", "xampp-control.ini"}
};

bool create_config() {
    const std::string text = default_paths.dump(4) + '\n';
    std::ofstream file(FILENAME);

    std::tm now = get_time();
    std::ostringstream oss;
    if(!file.is_open())
    {
        oss.str("");
        oss.clear();

        oss << std::put_time(&now, "%H:%M:%S") << " : " << "Cannot create config.json" << "\n";

        write_to_log_file(oss.str());

        return false;
    } else {

        file << text;
        file.close();

        return true;
    }
};

json read_config() {
    std::ifstream file(FILENAME);

    std::tm now = get_time();

    std::ostringstream oss;
    oss << std::put_time(&now, "%H:%M:%S");
    try {
        if(std::filesystem::exists(FILENAME) && std::filesystem::is_regular_file(FILENAME)) {
            oss << " : " << "Succesfully reading file " << FILENAME;
            
            write_to_log_file(oss.str());

            return json::parse(file);
        } else {
            oss << " : " << "Cannot open file " << FILENAME << " : " << "Return defaults paths files";
            write_to_log_file(oss.str());
            throw std::runtime_error("Cannot open file " + FILENAME);
        }
    } catch (std::exception& e) {
        return default_paths;
    }

}