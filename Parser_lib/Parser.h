// Copyright 2026 Maksim

#pragma once
#include <utility>
#include <string>
#include "Expression.h"

class Parser {
  Expression expr;
  static double mySin(double value, double accuracy = EPS);
  static double myCos(double value, double accuracy = EPS);
  static double myTg(double value, double accuracy = EPS);
  static double myCtg(double value, double accuracy = EPS);
  static double myLn(double value, double accuracy = EPS);
  static double myExp(double value, double accuracy = EPS);
  static double myAbs(double value, double empty = 0);
  static double Add(double value1, double value2);
  static double Sub(double value1, double value2);
  static double Mul(double value1, double value2);
  static double Dec(double value1, double value2);
  static double Pow(double value1, double value2);
  static double Unar(double value1, double empty);

   public:
  using MathFunc = double (*)(double, double);
  static bool isLetter(char letter);
  static bool isFunct(const std::string& name);
  static bool isFirst(char name);
  static bool isOperation(char operation);
  static int amountPriority(const std::string& name, Lexem::TypeLexem type);
  static MathFunc amountFunct(const std::string& name, Lexem::TypeLexem type);
  static double find(const Vector<std::pair<char, double>>& vars, char letter);
  Expression& get_expr() { return expr; }
  void addLexemToExpr(const std::string& name, Lexem::TypeLexem type,
                      double value = DBL_MAX);
  void parse(const std::string& str);
  ListNode<Lexem> construct_polish_record();
  double amountResult(Vector<std::pair<char, double>>& vars,
                      ListNode<Lexem>& list);
};
