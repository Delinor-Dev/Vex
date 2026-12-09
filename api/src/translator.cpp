#include "../include/translator.hpp"

Parser::Parser(std::string p_path) : VexPath(p_path)
{
valid["project"] = 2;
valid["ignore"] = 1;
valid["save"] = 2;
valid["savem"] = 3;
valid["open"] = 2;
valid["load"] = 3;
valid["delete"] = 2;
valid["list"] = 0;
valid["info"] = 2;
valid["log"] = 1;
current = nullptr;
}

int Parser::getTokens(std::string line) 
{
    command.clear();
    bool replaced{false};
    if (line.find('(') != std::string::npos || line.find(')') != std::string::npos) {
    std::string buffer;
    int c{0};
    for (auto elem : line){
        if (elem == '(') {
            command.push_back(buffer);
            buffer.clear();
        } else if (elem == ')') {break;}
        else if (elem == '"' && c == 1) {
            command.push_back(buffer);
            buffer.clear();
            c = 0;
        }
        else if (elem == '"' && c != 1) {
            c++; //отсылочка)
            buffer.clear();
        }
        else if (elem == '!' && c == 1) {
            auto x = vars.find(buffer);
            auto xi = ivars.find(buffer);
            if (x == vars.end() && xi == ivars.end()) {
                temp = std::make_unique<std::string>(buffer);
                return 3;
            }
            else {
                if (x == vars.end()) {
                    buffer = std::to_string(xi->second);
                } else {
                    buffer = x->second;
                }
                replaced = true;
            }
            command.push_back(buffer);
            buffer.clear();
            c = 0;
        }
        else if (elem == '!' && c != 1) {
            c++; //отсылочка)
            buffer.clear();
        }
        else {
            buffer += elem;
        }

    }
    return 0;}
    else if (line.find('{') != std::string::npos || line.find('}') != std::string::npos) {
    std::string name;
    std::string val;
    bool isint(false);
    int c = 0;
    int cfact{0};
    for (auto& elem : line) {
        if (c == 0 && elem != '{') {
            name += elem;
        }
        else if (elem == '{') {
            c++; // хеххехехехехе
        }
        else if (c == 1 && elem != '}' && elem != '!') {
            val += elem;
        } 
        else if (elem == '}') {
            c++; // ;)
        }
        else if (elem == '!' && cfact == 1 && !replaced) {
            auto x = vars.find(val);
            auto xi = ivars.find(val);
            if (x == vars.end() && xi == ivars.end()) {
                temp = std::make_unique<std::string>(val);
                return 3;
            }
            else {
                if (x == vars.end()) {
                    val = std::to_string(xi->second);
                } else {
                    val = x->second;
                }
                replaced = true;
            }
        }
        else if (elem == '!' && cfact != 1 && c < 2) {
            cfact++; 
            val.clear();
        }
        else if (c == 2 && elem == '!') {
            isint = !isint;
        }
    }
    if (isint) {
        size_t pos = 0;
        int num = std::stoi(val, &pos);
        if (pos != val.length()) {
            return 2;
        }
        ivars[name] = num;
    }
    else {vars[name] = val;}
    return 0;
    }
    return 1;
}

bool Parser::isValid() 
{
if (command.empty()) return false;
auto ic = valid.find(command[0]);
if (ic == valid.end()) {
    return false;
}
if (command.size()-1 != valid[command[0]]) {
    return false;
}
return true;

}

bool Parser::translate() 
{
    std::ifstream file(VexPath);
    if (!file.is_open()) {std::cout << "Error opening file! Make sure that info.vex is in the current working directory.\n"; return false;}
    std::string line;
    int counter{0};
    while (std::getline(file, line)) {
        counter++;
        int t = getTokens(line);
        if (t == 2) {
            std::cout << "Line: " << counter << "\nValue error! "<< "This var is not int.\n"; return false;
        } else if (t == 3) {
            std::cout << "Line: " << counter << "\nName error! Check that the var '" << *temp << "' exists!\n"; return false;
        }
        if (isValid()){

            if (!_do(counter, line)) {
                file.close();
                std::cout << "\n";
                return false;
            }
        }
        else if (!isValid() && !command.empty()) {file.close(); std::cout << "Line " << counter << ":\nUnknown command: \"" << line << "\".\nPlease check syntax rules at https://github.com/Delinor-Dev/Vex/blob/main/README.md#infovex\n"; return false;}
    }
    file.close();
    return true;
}
 
bool Parser::_do(int counter, std::string& line)
{
std::string current_command = command[0];
if (current_command == "log") {
    std::cout << command[1] << std::endl;
    return true;
}
if (current_command == "project") {
pr = true;
current = std::make_unique<Project>("", "", command[1], command[2]);
} else if (current_command == "ignore" && pr) {
current->ignore(command[1]);
}
else if (current_command == "save" && pr) {
current->change(command[1], command[2]);
if(!current->save()) {
    std::cout << "Line " << counter << ": " << line << "\nSave error! Check that the specified directory exists!";
    return false;
}}
else if (current_command == "savem" && pr) {
current->changec(command[1], command[2], command[3]);
if(!current->savem()) {
    std::cout << "Line " << counter << ": " << line << "\nSave error! Check that the specified directory exists!";
    return false;
}
}
else if (current_command == "open" && pr) {
current->change(command[1], command[2]);
if (!current->load()) {
    std::cout << "Line " << counter << ": " << line << "\nOpen error! Check that the project exists!";
    return false;
}}
else if (current_command == "load" && pr) {
current->change(command[1], command[2], command[3]);
if (!current->loadf()) {
    std::cout << "Line " << counter << ": " << line << "\nOpen error! Check that the file exists!";
    return false;
}
}
else if (current_command == "delete" && pr) {
current->change(command[1], command[2]);
if (!current->_delete()) {
    std::cout << "Line " << counter << ": " << line << "\nDelete error! Check that the file exists!";
    return false;
}}
else if (current_command == "info" && pr) {
current->change(command[1], command[2], "metaVex.txt");
if (current->loadf()) { 
    std::cout << "Info("<<command[1] << ", " <<command[2] << "): ";
    std::string infile;
    std::filesystem::path tometa = current->getfolder() / "metaVex.txt";
    std::fstream file(tometa, std::ios::in);

    std::getline(file, infile);
    file.close();
    std::filesystem::remove(tometa);
    std::cout << infile << std::endl;
} else {
    std::cout << "Line " << counter << ": " << line << "\nRead error! Check if the project was saved with a comment.";
    return false;
}

}
else if (current_command == "list" && pr) {
current->scan();
}
else {
    std::cout << "Line: " << counter << ": " << line << "\nError! Run 'project' command first.\nMore info at https://github.com/Delinor-Dev/Vex/blob/main/README.md#infovex"; 
    return false;
}
return true;
}