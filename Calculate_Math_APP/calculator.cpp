// Copyright 2026 Maksim Tarasenko

#define EASY_EXAMPLE
#ifdef EASY_EXAMPLE
#include "../Parser_lib/Parser.h"

#include <iostream>
#include <string>
#include <limits>
#include <cctype>

std::string RemoveSpaces(const std::string& str) {
  std::string clean;
  clean.reserve(str.size());
  for (char ch : str) {
    if (!std::isspace(static_cast<unsigned char>(ch))) {
      clean += ch;
    }
  }
  return clean;
}

Vector<char> ExtractUniqueVars(Parser& parser) {
  Vector<char> unique_vars;
  Node<Lexem>* curr = parser.get_expr().getLexems().get_head();
  while (curr != nullptr) {
    if (curr->data_.type == Lexem::Var) {
      char var_name = curr->data_.name[0];
      bool exists = false;
      for (int i = 0; i < unique_vars.size(); ++i) {
        if (unique_vars[i] == var_name) {
          exists = true;
          break;
        }
      }
      if (!exists) {
        unique_vars.pushBack(var_name);
      }
    }
    curr = curr->next_;
  }
  return unique_vars;
}

int main() {
  setlocale(LC_ALL, "Russian");

  Parser parser;
  ListNode<Lexem> polish_record;
  std::string raw_expression = "";
  Vector<char> var_names;
  Vector<std::pair<char, double>> var_values;

  bool has_expression = false;
  bool vars_initialized = false;

  while (true) {
    system("cls");
    std::cout << "Текущее выражение:\n";
    if (has_expression) {
      std::cout << raw_expression << "\n\n";
    } else {
      std::cout << "(не задано)\n\n";
    }

    std::cout << "Переменные и значения:\n";
    if (!has_expression) {
      std::cout << "(нет переменных)\n\n";
    } else if (var_names.size() == 0) {
      std::cout << "(в выражении нет переменных)\n\n";
    } else {
      for (int i = 0; i < var_names.size(); ++i) {
        std::cout << var_names[i] << " = ";
        if (vars_initialized) {
          std::cout << var_values[i].second;
        } else {
          std::cout << "?";
        }
        if (i + 1 < var_names.size()) {
          std::cout << ", ";
        }
      }
      std::cout << "\n\n";
    }

    std::cout << "Меню:\n";
    std::cout << "1. Создать новое выражение\n";
    std::cout << "2. Задать переменные\n";
    std::cout << "3. Вычислить значение выражения\n";
    std::cout << "0. Выход\n\n";
    std::cout << "Ваш выбор: ";

    int choice = -1;
    if (!(std::cin >> choice)) {
      std::cin.clear();
      std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
      std::cout << "\n[Ошибка]: введите номер пункта меню!\n";
      system("pause");
      continue;
    }
    std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');

    if (choice == 0) {
      break;
    }

    try {
      if (choice == 1) {
        std::cout << "\nВведите математическое выражение: ";
        std::string input;
        std::getline(std::cin, input);

        std::string clean_str = RemoveSpaces(input);
        Parser temp_parser;
        temp_parser.parse(clean_str);
        ListNode<Lexem> temp_pr = temp_parser.construct_polish_record();

        parser = temp_parser;
        polish_record = temp_pr;
        raw_expression = input;
        var_names = ExtractUniqueVars(parser);
        var_values = Vector<std::pair<char, double>>();
        has_expression = true;
        vars_initialized = (var_names.size() == 0);

        std::cout << "[OK]: Выражение успешно разобрано!\n";
        system("pause");
      } else if (choice == 2) {
        if (!has_expression) {
          std::cout << "\n[Ошибка]: Сначала введите выражение (пункт 1)!\n";
          system("pause");
          continue;
        }
        if (var_names.size() == 0) {
          std::cout << "\n[Инфо]: В текущем выражении нет переменных.\n";
          system("pause");
          continue;
        }

        Vector<std::pair<char, double>> new_values;
        std::cout << "\nВведите значения переменных:\n";
        for (int i = 0; i < var_names.size(); ++i) {
          double val = 0.0;
          while (true) {
            std::cout << var_names[i] << " = ";
            if (std::cin >> val) {
              break;
            }
            std::cin.clear();
            std::cin.ignore((std::numeric_limits<std::streamsize>::max)(),
                            '\n');
            std::cout << "Некорректное число, попробуйте снова.\n";
          }
          new_values.pushBack({var_names[i], val});
        }
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');

        var_values = new_values;
        vars_initialized = true;
        std::cout << "[OK]: Значения переменных сохранены!\n";
        system("pause");
      } else if (choice == 3) {
        if (!has_expression) {
          std::cout << "\n[Ошибка]: Сначала введите выражение (пункт 1)!\n";
          system("pause");
          continue;
        }
        if (!vars_initialized) {
          std::cout << "\n[Ошибка]: Сначала задайте значения для всех "
                       "переменных (пункт 2)!\n";
          system("pause");
          continue;
        }

        double result = parser.amountResult(var_values, polish_record);
        std::cout << "\n>>> Результат: " << result << "\n";
        system("pause");
      } else {
        std::cout << "\n[Ошибка]: Неизвестный пункт меню.\n";
        system("pause");
      }
    } catch (const MyException& ex) {
      std::cout << "\n[Синтаксическая ошибка]:\n" << ex.what() << "\n";
      system("pause");
    } catch (const std::exception& ex) {
      std::cout << "\n[Ошибка вычисления]: " << ex.what() << "\n";
      system("pause");
    }
  }
  return 0;
}
#endif  // EASY_EXAMPLE
