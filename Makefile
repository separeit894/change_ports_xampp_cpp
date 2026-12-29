CXX = g++
FLTK_FLAGS = $(shell fltk-config --cxxflags --ldstaticflags) -Iinclude/ -Iconfig_json/ -Icore/ -Icreate_backup_files/
LDFLAGS = -static -lshell32
TARGET = CPX
SRC = main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(SRC) config_json/config_json.cpp logging/logging.cpp core/core.cpp core/change_port_apache.cpp core/change_port_apachessl.cpp core/change_port_mysql.cpp create_backup_files/create_backup_files.cpp core/change_ports_xampp_control_ini.cpp core/read_and_write.cpp $(FLTK_FLAGS) $(LDFLAGS) -o $(TARGET)

clean:
	rm -f $(TARGET)
	rm -f config.json
	rm -f CPX.log

.PHONY: all clean
