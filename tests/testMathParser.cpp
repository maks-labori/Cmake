// Copyright 2026 Maksim
#include <string>
#include <utility>

#include "../Parser_lib/Parser.h"
#include "gtest/gtest.h"

TEST(MathParserTest, CorrectPars) {
  Parser parser;
  parser.parse("sin(56.89+10)*(67+cos(56/8))");
  Expression expr = parser.get_expr();
  ListNode<Lexem> list = expr.getLexems();
  Node<Lexem>* tmp = list.get_head();
  std::string elements[17] = {"sin", "(", "56.89", "+", "10",  ")",
                              "*",   "(", "67",    "+", "cos", "(",
                              "56",  "/", "8",     ")", ")"};
  for (int i = 0; i < 17; ++i) {
    EXPECT_EQ(tmp->data_.name, elements[i]);
    tmp = tmp->next_;
  }
}

TEST(MathParserTest, ErrorUnknowStart) {
  Parser parser;
  EXPECT_THROW(
      {
        try {
          parser.parse("*x+5.6");
        } catch (const MyException& e) {
          EXPECT_STREQ(e.what(), "start of str uncorrect\n*x+5.6\n^");
          throw;
        }
      },
      MyException);
}

TEST(MathParserTest, ErrorUnknownFunction) {
  Parser parser;
  EXPECT_THROW(
      {
        try {
          parser.parse("arctg(56)+5");
        } catch (const MyException& e) {
          EXPECT_STREQ(e.what(), "function unknow\narctg(56)+5\n^");
          throw;
        }
      },
      MyException);
}

TEST(MathParserTest, ErrorExcessScoba) {
  Parser parser;
  EXPECT_THROW(
      {
        try {
          parser.parse("(x+5))-6");
        } catch (const MyException& e) {
          EXPECT_STREQ(e.what(), "excess scoba\n(x+5))-6\n     ^");
          throw;
        }
      },
      MyException);
}

TEST(MathParserTest, ErrorExcessDotInNumber) {
  Parser parser;
  EXPECT_THROW(
      {
        try {
          parser.parse("56-89.+x");
        } catch (const MyException& e) {
          EXPECT_STREQ(e.what(), "excess dote\n56-89.+x\n   ^");
          throw;
        }
      },
      MyException);
}

TEST(MathParserTest, ErrorUnknownSymbol) {
  Parser parser;
  EXPECT_THROW(
      {
        try {
          parser.parse("x+67&9");
        } catch (const MyException& e) {
          EXPECT_STREQ(e.what(), "unknow element\nx+67&9\n    ^");
          throw;
        }
      },
      MyException);
}

TEST(MathParserTest, ErrorEmptyExpression) {
  Parser parser;
  EXPECT_THROW(
      {
        try {
          parser.parse("");
        } catch (const MyException& e) {
          EXPECT_STREQ(e.what(), "str is empty\n\n^");
          throw;
        }
      },
      MyException);
}

TEST(MathParserTest, ErrorUnclosedScoba) {
  Parser parser;
  EXPECT_THROW(
      {
        try {
          parser.parse("((67-89*x)");
        } catch (const MyException& e) {
          EXPECT_STREQ(e.what(), "unclosed scoba\n((67-89*x)\n         ^");
          throw;
        }
      },
      MyException);
}

TEST(MathParserTest, ErrorNotScobaAfterFunc) {
  Parser parser;
  EXPECT_THROW(
      {
        try {
          parser.parse("5+sin89-cos(y)");
        } catch (const MyException& e) {
          EXPECT_STREQ(e.what(),
                       "there not is skoba after func\n5+sin89-cos(y)\n    ^");
          throw;
        }
      },
      MyException);
}

TEST(MathParserTest, ErrorEmptyScobi) {
  Parser parser;
  EXPECT_THROW(
      {
        try {
          parser.parse("5+x-()/56");
        } catch (const MyException& e) {
          EXPECT_STREQ(e.what(), "empty skobki\n5+x-()/56\n    ^");
          throw;
        }
      },
      MyException);
}

TEST(MathParserTest, ErrorTwoOperatorsNear) {
  Parser parser;
  EXPECT_THROW(
      {
        try {
          parser.parse("sin(x)-99^^5");
        } catch (const MyException& e) {
          EXPECT_STREQ(e.what(), "two operator near\nsin(x)-99^^5\n         ^");
          throw;
        }
      },
      MyException);
}

TEST(MathParserTest, TestCreatePolishRecord) {
  Parser parser;
  parser.parse("-sin(x+2*y)^2^3-ln(abs(-4))/2");
  ListNode<Lexem> list = parser.construct_polish_record();
  Node<Lexem>* tmp = list.get_head();
  std::string elements[18] = {"x", "2", "y", "*", "+",   "sin", "2", "3", "^",
                              "^", "-", "4", "-", "abs", "ln",  "2", "/", "-"};
  for (int i = 0; i < 18; ++i) {
    EXPECT_EQ(tmp->data_.name, elements[i]);
    tmp = tmp->next_;
  }
}
TEST(MathParserTest, TestAmountResult1) {
  Parser parser;
  parser.parse("x+2-(t*7)");
  ListNode<Lexem> list = parser.construct_polish_record();
  Vector<std::pair<char, double>> vars1;
  vars1.pushBack({'x', 0.0});
  vars1.pushBack({'t', 0.0});
  EXPECT_EQ(parser.amountResult(vars1, list), 2);

  Vector<std::pair<char, double>> vars2;
  vars2.pushBack({'x', 1.0});
  vars2.pushBack({'t', 1.0});
  EXPECT_EQ(parser.amountResult(vars2, list), -4);
}
TEST(MathParserTest, TestAmountResult2) {
  Parser parser;
  parser.parse("(x-y+z)-((24/t)*2)");
  ListNode<Lexem> list = parser.construct_polish_record();

  Vector<std::pair<char, double>> vars1;
  vars1.pushBack({'x', 10.0});
  vars1.pushBack({'y', 3.0});
  vars1.pushBack({'z', 2.0});
  vars1.pushBack({'t', 6.0});
  // (10 - 3 + 2) - ((24 / 6) * 2) = 9 - 8 = 1
  EXPECT_EQ(parser.amountResult(vars1, list), 1.0);

  Vector<std::pair<char, double>> vars2;
  vars2.pushBack({'x', 5.0});
  vars2.pushBack({'y', 5.0});
  vars2.pushBack({'z', 10.0});
  vars2.pushBack({'t', 12.0});
  // (5 - 5 + 10) - ((24 / 12) * 2) = 10 - 4 = 6
  EXPECT_EQ(parser.amountResult(vars2, list), 6.0);
}

TEST(MathParserTest, TestAmountUnarMinusAndPower) {
  Parser parser;
  parser.parse("-x^2+(-y)^3+2^3^z");
  ListNode<Lexem> list = parser.construct_polish_record();

  Vector<std::pair<char, double>> vars1;
  vars1.pushBack({'x', 3.0});
  vars1.pushBack({'y', 2.0});
  vars1.pushBack({'z', 2.0});
  // -(3^2) + (-2)^3 + 2^(3^2) = -9 + (-8) + 512 = 495
  EXPECT_NEAR(parser.amountResult(vars1, list), 495.0, 1e-9);

  Vector<std::pair<char, double>> vars2;
  vars2.pushBack({'x', -4.0});
  vars2.pushBack({'y', -1.0});
  vars2.pushBack({'z', 0.0});
  // -((-4)^2) + (1)^3 + 2^(3^0) = -16 + 1 + 2 = -13
  EXPECT_NEAR(parser.amountResult(vars2, list), -13.0, 1e-9);
}

TEST(MathParserTest, TestAmountTrigonometry) {
  Parser parser;
  parser.parse("sin(x)+cos(x)+tg(y)+ctg(y)");
  ListNode<Lexem> list = parser.construct_polish_record();

  Vector<std::pair<char, double>> vars1;
  vars1.pushBack({'x', 0.0});
  vars1.pushBack({'y', PI / 4.0});
  // sin(0) + cos(0) + tg(pi/4) + ctg(pi/4) = 0 + 1 + 1 + 1 = 3
  EXPECT_NEAR(parser.amountResult(vars1, list), 3.0, 1e-9);

  Vector<std::pair<char, double>> vars2;
  vars2.pushBack({'x', PI});
  vars2.pushBack({'y', -PI / 4.0});
  // sin(pi) + cos(pi) + tg(-pi/4) + ctg(-pi/4) = 0 + (-1) + (-1) + (-1) = -3
  EXPECT_NEAR(parser.amountResult(vars2, list), -3.0, 1e-9);
}

TEST(MathParserTest, TestAmountExpAndLn) {
  Parser parser;
  parser.parse("ln(exp(x))+exp(-y)*abs(z)");
  ListNode<Lexem> list = parser.construct_polish_record();

  Vector<std::pair<char, double>> vars1;
  vars1.pushBack({'x', 5.0});
  vars1.pushBack({'y', 0.0});
  vars1.pushBack({'z', -7.5});
  // ln(e^5) + e^0 * |-7.5| = 5 + 1 * 7.5 = 12.5
  EXPECT_NEAR(parser.amountResult(vars1, list), 12.5, 1e-9);

  Vector<std::pair<char, double>> vars2;
  vars2.pushBack({'x', 15.0});
  vars2.pushBack({'y', 1000.0});
  vars2.pushBack({'z', -42.0});
  // ln(e^15) + 0 * 42 = 15
  EXPECT_NEAR(parser.amountResult(vars2, list), 15.0, 1e-9);
}

TEST(MathParserTest, TestAmountUltimate) {
  Parser parser;
  parser.parse("2.5*cos(sin(x)*0)+ln(abs(-exp(y)))/0.5");
  ListNode<Lexem> list = parser.construct_polish_record();

  Vector<std::pair<char, double>> vars1;
  vars1.pushBack({'x', 12.34});
  vars1.pushBack({'y', 2.0});
  // 2.5 * cos(0) + ln(e^2) / 0.5 = 2.5 * 1 + 2 / 0.5 = 2.5 + 4 = 6.5
  EXPECT_NEAR(parser.amountResult(vars1, list), 6.5, 1e-9);
}

TEST(MathParserTest, TestAmountErrors) {
  Parser parser;
  Vector<std::pair<char, double>> vars;
  vars.pushBack({'x', 0.0});
  vars.pushBack({'y', -4.0});

  // Деление на 0
  parser.parse("10/(x*5)");
  ListNode<Lexem> list1 = parser.construct_polish_record();
  EXPECT_ANY_THROW(parser.amountResult(vars, list1));

  // Логарифм от отрицательного числа и нуля
  parser.parse("ln(y)");
  ListNode<Lexem> list2 = parser.construct_polish_record();
  EXPECT_ANY_THROW(parser.amountResult(vars, list2));

  parser.parse("ln(x)");
  ListNode<Lexem> list3 = parser.construct_polish_record();
  EXPECT_ANY_THROW(parser.amountResult(vars, list3));

  // Корень (дробная степень) из отрицательного числа
  parser.parse("y^0.5");
  ListNode<Lexem> list4 = parser.construct_polish_record();
  EXPECT_ANY_THROW(parser.amountResult(vars, list4));

  // Тангенс в точке разрыва pi/2
  parser.parse("tg(x)");
  vars.pushBack({'z', PI / 2.0});
  parser.parse("tg(z)");
  ListNode<Lexem> list5 = parser.construct_polish_record();
  EXPECT_ANY_THROW(parser.amountResult(vars, list5));
}
