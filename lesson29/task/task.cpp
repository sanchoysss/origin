#include <iostream>
#include <windows.h>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <stdexcept> 
#include <type_traits>

class ini_parser {
private:
    std::unordered_map<std::string, std::unordered_map<std::string, std::string>> data_;

    static std::string trim(const std::string& str) {
        const std::string rubbish = " \t\r\n";
        size_t first_sym = str.find_first_not_of(rubbish);
        if (first_sym == std::string::npos) {
            return "";
        }
        size_t last_sym = str.find_last_not_of(rubbish);

        return str.substr(first_sym, (last_sym - first_sym + 1));
    }

public:
    explicit ini_parser(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Не удалось открыть файл: " + filename);
        }

        std::string line;
        std::string cur_section;
        size_t line_number = 0;

        while (std::getline(file, line)) {
            ++line_number;

            size_t comment_pos = line.find(';');
            if (comment_pos != std::string::npos) {
                line = line.substr(0, comment_pos);
            }
            line = trim(line);
            if (line.empty()) {
                continue;
            }

            if (line.front() == '[') {
                if (line.back() != ']') {
                    throw std::runtime_error("Ошибка в строке " + std::to_string(line_number) + "- отсутствует закрывающая скобка");
                }
                std::string section_name = trim(line.substr(1, line.size() - 2));
                if (section_name.empty()) {
                    throw std::runtime_error("Ошибка в строке " + std::to_string(line_number) + "- пустое имя секции");
                }
                cur_section = section_name;
                data_[cur_section];
            }

            else {
                if (cur_section.empty()) {
                    throw std::runtime_error("Ошибка в строке " + std::to_string(line_number) + "- не указана секция для переменной");
                }
                size_t equal_pos = line.find('=');
                if (equal_pos == std::string::npos) {
                    throw std::runtime_error("Ошибка в строке " + std::to_string(line_number) + "- отсутсвует знак равенства");
                }
                std::string key = trim(line.substr(0, equal_pos));
                std::string val = trim(line.substr(equal_pos + 1));

                if (key.empty()) {
                    throw std::runtime_error("Ошибка в строке " + std::to_string(line_number) + "- пустое имя переменной");
                }
                data_[cur_section][key] = val;
            }
        }
    }

    template <typename T>
    T get_value(const std::string& section_key) const {
        size_t dot_pos = section_key.find('.');
        if (dot_pos == std::string::npos || dot_pos == 0 || dot_pos == section_key.size() - 1) {
            throw std::invalid_argument("Неверный формат, ожидается вид: секция.переменная");
        }
        std::string section = section_key.substr(0, dot_pos);
        std::string key = section_key.substr(dot_pos + 1);

        auto find_section = data_.find(section);
        if (find_section == data_.end()) {
            throw std::runtime_error("Секция '" + section + "' не найдена");
        }
        const auto& vars = find_section->second;
        auto find_key = vars.find(key);

        auto build_hint = [&vars]() -> std::string {
            if (vars.empty()) {
                return " В этой секции нет доступных переменных.";
            }
            std::string hint = " Возможно, вы имели в виду: ";
            bool first = true;
            for (const auto& pair : vars) {
                if (!first) hint += ", ";
                hint += pair.first;
                first = false;
            }
            return hint;
            };

        if (find_key == vars.end()) {
            throw std::runtime_error("Переменная '" + key + "' не найдена в секции '" + section + "'." + build_hint());
        }
        if (find_key->second.empty()) {
            throw std::runtime_error("У переменной '" + key + "' в секции '" + section + "' отсутствует значение." + build_hint());
        }

        const std::string& orig_val = find_key->second;

        if constexpr (std::is_same_v<T, std::string>) {
            return orig_val;
        }
        else {
            std::istringstream stroka(orig_val);
            T result;

            if (!(stroka >> result) || !(stroka >> std::ws).eof()) {
                throw std::runtime_error("Не удалось преобразовать значение '" + orig_val + "' переменной '" + key + "' к нужному типу");
            }
            return result;
        }
    }
};

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    try {
        ini_parser parser("config.ini");

        
        auto val1 = parser.get_value<double>("Section1.var1");
        std::cout << "Section1.var1 = " << val1 << '\n';

        auto val2 = parser.get_value<std::string>("Section1.var2");
        std::cout << "Section1.var2 = " << val2 << '\n';

        auto val3 = parser.get_value<int>("Section2.var1");
        std::cout << "Section2.var1 = " << val3 << '\n';

        auto wrong = parser.get_value<int>("Section1.var99");
        std::cout << wrong << '\n';

    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << '\n';
    }

    return 0;
}