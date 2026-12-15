// Copyright 2026 Maksim

#include <utility>
#include <string>
#include "Parser.h"

double Parser::find(const Vector<std::pair<char, double>>& vars, char letter) {
  for (int i = 0; i < vars.size(); ++i) {
    if (vars[i].first == letter) {
      return vars[i].second;
    }
  }
  throw std::logic_error("not way this perem");
}
double Parser::amountResult(Vector<std::pair<char, double>>& vars,
                            ListNode<Lexem>& list) {
  if (expr.isCalculated && expr.vars == vars) {
    return expr.res;
  }
  Stack<double> amount(expr.query.size());
  Node<Lexem>* node = list.get_head();
  while (node) {
    if (node->data_.type == Lexem::Const) {
      amount.push(node->data_.value);
    } else if (node->data_.type == Lexem::Var) {
      double var = find(vars, node->data_.name[0]);
      amount.push(var);
    } else if (node->data_.type == Lexem::Operator) {
      double val1 = amount.pop();
      double val2 = amount.pop();
      amount.push(node->data_.function(val2, val1));
    } else {
      double val = amount.pop();
      amount.push(node->data_.function(val, EPS));
    }
    node = node->next_;
  }
  double res = amount.pop();
  expr.vars = vars;
  expr.res = res;
  expr.isCalculated = true;
  return res;
}

Parser::MathFunc Parser::amountFunct(const std::string& name,
                                     Lexem::TypeLexem type) {
  if (name == "sin") {
    return mySin;
  }
  if (name == "cos") {
    return myCos;
  }
  if (name == "tg") {
    return myTg;
  }
  if (name == "ctg") {
    return myCtg;
  }
  if (name == "ln") {
    return myLn;
  }
  if (name == "abs") {
    return myAbs;
  }
  if (name == "exp") {
    return myExp;
  }
  if (type == Lexem::UnOperator) {
    return Unar;
  }
  if (name == "+") {
    return Add;
  }
  if (name == "-") {
    return Sub;
  }
  if (name == "*") {
    return Mul;
  }
  if (name == "/") {
    return Dec;
  }
  if (name == "^") {
    return Pow;
  }
  return nullptr;
}

bool Parser::isLetter(char letter) {
  bool isUp = (letter - 'A' >= 0 && letter - 'A' <= 25);
  bool isLow = (letter - 'a' >= 0 && letter - 'a' <= 25);
  return isUp || isLow;
}
bool Parser::isFunct(const std::string& name) {
  static const std::string arr[7] = {"sin", "cos", "tg", "ctg",
                                     "abs", "ln",  "exp"};
  for (int i = 0; i < 7; ++i) {
    if (name == arr[i]) {
      return true;
    }
  }
  return false;
}
bool Parser::isFirst(char name) {
  static const char error_simbol[5] = {')', '+', '*', '/', '^'};
  for (int i = 0; i < 5; ++i) {
    if (name == error_simbol[i]) {
      return false;
    }
  }
  return true;
}
bool Parser::isOperation(char operation) {
  static const char operation_arr[5] = {'+', '*', '/', '^', '-'};
  for (int i = 0; i < 5; ++i) {
    if (operation == operation_arr[i]) {
      return true;
    }
  }
  return false;
}

void Parser::addLexemToExpr(const std::string& name, Lexem::TypeLexem type,
                            double value) {
  int priority = amountPriority(name, type);
  Parser::MathFunc func = amountFunct(name, type);
  Lexem lexem(name, type, value, priority, func);
  expr.query.push_back(lexem);
}
int Parser::amountPriority(const std::string& name, Lexem::TypeLexem type) {
  if (type == Lexem::OpenScoba || type == Lexem::CloseScoba) {
    return 6;
  }
  if (type == Lexem::Funct) {
    return 5;
  }
  if (type == Lexem::Operator && name == "^") {
    return 4;
  }
  if (type == Lexem::UnOperator) {
    return 3;
  }
  if (type == Lexem::Operator && (name == "*" || name == "/")) {
    return 2;
  }
  if (type == Lexem::Operator && (name == "+" || name == "-")) {
    return 1;
  }
  return -1;
}
void Parser::parse(const std::string& str) {
  bool isEmpty = true;
  if (str.empty()) {
    throw MyException("str is empty", {str, 0});
  }
  expr.expression = str;
  Stack<char> skobki(str.length());
  std::string name;
  if (!isFirst(str[0])) {
    throw MyException("start of str uncorrect", {str, 0});
  }
  for (int i = 0; i < str.length(); ++i) {
    name = "";
    if (isLetter(str[i])) {
      int cnt = i;
      name += str[cnt];
      while (cnt < str.length() - 1 && isLetter(str[cnt + 1])) {
        name += str[cnt + 1];
        cnt++;
        continue;
      }
      if (name.length() == 1) {
        addLexemToExpr(name, Lexem::Var);
        isEmpty = false;
        continue;
      }
      if (!isFunct(name)) {
        throw MyException("function unknow", {str, i});
      }
      if (cnt + 1 < str.length() && str[cnt + 1] != '(') {
        throw MyException("there not is skoba after func", {str, cnt});
      }
      addLexemToExpr(name, Lexem::Funct);
      i = cnt;
      continue;
    }
    if (str[i] == '(') {
      if (i + 1 < str.length() && str[i + 1] == ')') {
        throw MyException("empty skobki", {str, i});
      }
      skobki.push(str[i]);
      addLexemToExpr("(", Lexem::OpenScoba);
      continue;
    }
    if (str[i] == ')') {
      if (skobki.is_empty()) {
        throw MyException("excess scoba", {str, i});
      }
      skobki.pop();
      addLexemToExpr(")", Lexem::CloseScoba);
      continue;
    }
    if (std::isdigit(str[i])) {
      int cnt = i;
      name += str[cnt];
      while (cnt < str.length() - 1 && std::isdigit(str[cnt + 1])) {
        name += str[cnt + 1];
        cnt++;
        continue;
      }
      if (cnt != str.length() - 1 && str[cnt + 1] == '.') {
        if (cnt + 2 > str.length() || !std::isdigit(str[cnt + 2])) {
          throw MyException("excess dote", {str, i});
        }
        name += '.';
        cnt++;
        while (cnt < str.length() - 1 && std::isdigit(str[cnt + 1])) {
          name += str[cnt + 1];
          cnt++;
          continue;
        }
      }
      addLexemToExpr(name, Lexem::Const, std::stod(name));
      i = cnt;
      isEmpty = false;
      continue;
    }
    if (isOperation(str[i])) {
      if (i + 1 == str.length()) {
        throw MyException("operator in the end", {str, i});
      }
      if (isOperation(str[i + 1])) {
        throw MyException("two operator near", {str, i});
      }
      name += str[i];
      Lexem::TypeLexem type;
      if (str[i] == '-' && (i == 0 || str[i - 1] == '(')) {
        type = Lexem::UnOperator;
      } else {
        type = Lexem::Operator;
      }
      addLexemToExpr(name, type);
      continue;
    }
    throw MyException("unknow element", {str, i});
  }
  if (!skobki.is_empty()) {
    throw MyException("unclosed scoba", {str, str.length() - 1});
  }
  if (isEmpty) {
    throw MyException("there is not digits and parametrs", {str, str[0]});
  }
}

ListNode<Lexem> Parser::construct_polish_record() {
  ListNode<Lexem> res;
  if (expr.expression.empty()) {
    throw MyException("need parse in the first time", {"", 0});
  }
  Stack<Lexem> lexems(expr.query.size());
  Node<Lexem>* tmp = expr.query.get_head();
  while (tmp) {
    if (tmp->data_.type == Lexem::Const || tmp->data_.type == Lexem::Var) {
      res.push_back(tmp->data_);
    } else if (tmp->data_.type == Lexem::CloseScoba) {
      while (lexems.top().type != Lexem::OpenScoba) {
        res.push_back(lexems.pop());
      }
      lexems.pop();
    } else if (tmp->data_.type == Lexem::OpenScoba) {
      lexems.push(tmp->data_);
    } else {
      while (!lexems.is_empty() && lexems.top().type != Lexem::OpenScoba &&
             (lexems.top().priority > tmp->data_.priority ||
              (lexems.top().priority == tmp->data_.priority &&
               tmp->data_.name != "^"))) {
        res.push_back(lexems.pop());
      }
      lexems.push(tmp->data_);
    }
    tmp = tmp->next_;
  }
  while (!lexems.is_empty()) {
    res.push_back(lexems.pop());
  }
  expr.setPR(std::move(res));
  return expr.get_PR();
}
