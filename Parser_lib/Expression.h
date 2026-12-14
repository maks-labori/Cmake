// Copyright 2026 Maksim

#pragma once
#include <cctype>
#include <cfloat>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

#include "../ListNode_lib/ListNode.h"
#include "../StackList_lib/StackList.h"
#include "../Vector_lib/vector.h"

constexpr double PI = 3.14159265358979323846;
constexpr double LN2 = 0.69314718055994530942;
constexpr double EPS = 1e-15;

class MyException : public std::runtime_error {
  private:
  std::pair<std::string, int> place_mistake;
  std::string final;

  public:
  MyException(std::string message, std::pair<std::string, int> place)
      : std::runtime_error(message), place_mistake(place) {
    final = place_mistake.first + '\n';
    for (int i = 0; i < place_mistake.second; ++i) {
      final += ' ';
    }
    final += '^';
    final = message + "\n" + final;
  }
  const char* what() const noexcept override { return final.c_str(); }
};

struct Lexem {
  enum TypeLexem : uint8_t {
    Const,
    Var,
    OpenScoba,
    CloseScoba,
    Funct,
    Operator,
    UnOperator,
    NUL
  };
  std::string name;
  TypeLexem type;
  double value;
  int priority;  // 5 function,4 pow,3 unar minus, 2 mult and dec,1 add and sub
  double (*function)(double, double);
  Lexem() : Lexem("", NUL, DBL_MAX, -1, nullptr) {}
  Lexem(std::string _name, TypeLexem _type, double _value = DBL_MAX,
        int _priority = -1, double (*_function)(double, double) = nullptr)
      : name(_name),
        type(_type),
        value(_value),
        priority(_priority),
        function(_function) {}
};
class Expression {
  private:
  std::string expression;
  ListNode<Lexem> query;
  ListNode<Lexem> polish_record;
  Vector<std::pair<char, double>> vars;
  double res;
  inline void setExpression(std::string expr) noexcept { expression = expr; }
  inline void setVars(const Vector<std::pair<char, double>> vars) noexcept {
    this->vars = vars;
  }
  inline void setRes(double res) noexcept { this->res = res; }

  public:
  // getters for tests
  inline std::string get_expression() const noexcept { return expression; }
  inline const ListNode<Lexem>& getLexems() noexcept { return query; }
  inline const ListNode<Lexem>& get_PR() noexcept { return polish_record; }
  Expression() = default;
  Expression(const Expression& other)
      : expression(other.expression),
        query(other.query),
        vars(other.vars),
        res(other.res),
        polish_record(other.polish_record) {}
  inline void addQuery(const Lexem& lex) { query.push_back(lex); }
  inline void setPR(ListNode<Lexem>&& lexems) {
    polish_record = std::move(lexems);
  }
  friend class Parser;
};
