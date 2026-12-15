// Copyright 2026 Maksim Tarasenko

#define EASY_EXAMPLE
#ifdef EASY_EXAMPLE
#include <iostream>
#include <string>
#include <limits>
#include <cctype>
#include "../Parser_lib/Parser.h"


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
    std::cout << "Current Expression:\n";
    if (has_expression) {
      std::cout << raw_expression << "\n\n";
    } else {
      std::cout << "(nothing)\n\n";
    }
    std::cout << "Vars and value:\n";
    if (!has_expression) {
      std::cout << "(there is not vars)\n\n";
    } else if (var_names.size() == 0) {
      std::cout << "(In expression there is not vars)\n\n";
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

    std::cout << "Menu:\n";
    std::cout << "1. Create new Expression\n";
    std::cout << "2. Input vars\n";
    std::cout << "3. Calculate result\n";
    std::cout << "0. Exit\n\n";
    std::cout << "You choice: ";

    int choice = -1;
    if (!(std::cin >> choice)) {
      std::cin.clear();
      std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
      std::cout << "\nChoice menu paragraph\n";
      system("pause");
      continue;
    }
    std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');

    if (choice == 0) {
      break;
    }

    try {
      if (choice == 1) {
        std::cout << "\Enter your Expression ";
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

        std::cout << "Sucess! Expression is create\n";
        system("pause");
      } else if (choice == 2) {
        if (!has_expression) {
          std::cout << "\nExpression empty(topic 1)\n";
          system("pause");
          continue;
        }
        Vector<std::pair<char, double>> new_values;
        std::cout << "\nInput vars value:\n";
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
            std::cout << "Uncorrect num,try again\n";
          }
          new_values.pushBack({var_names[i], val});
        }
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');

        var_values = new_values;
        vars_initialized = true;
        std::cout << "Value is safe!\n";
        system("pause");
      } else if (choice == 3) {
        if (!has_expression) {
          std::cout << "\nIn the first time topic 1\n";
          system("pause");
          continue;
        }
        if (!vars_initialized) {
          std::cout << "\nIn the first time topic 2\n";
          system("pause");
          continue;
        }

        double result = parser.amountResult(var_values, polish_record);
        std::cout << "\nResult: " << result << "\n";
        system("pause");
      } else {
        std::cout << "\nUnknow menu topic\n";
        system("pause");
      }
    } catch (const MyException& ex) {
      std::cout << ex.what() << "\n";
      system("pause");
    } catch (const std::exception& ex) {
      std::cout << "\n:Calculate error " << ex.what() << "\n";
      system("pause");
    }
  }
  return 0;
}
#endif  // EASY_EXAMPLE
