// Copyright 2026 Maksim

#include <utility>
#include "gtest/gtest.h"
#include "../Parser_lib/Parser.h"

TEST(MathParserTest, CorrectPars) {
    Parser parser;
    parser.parse("sin(56.89+10)*(67+cos(56/8))");
    Expression expr = parser.get_expr();
    ListNode<Lexem> list = expr.getLexems();
    Node<Lexem>* tmp = list.get_head();
    std::string elements[17] = {
        "sin","(","56.89","+","10",")","*","(","67","+","cos","(","56","/","8",")",")"
    };
    for (int i = 0;i < 17;++i) {
        EXPECT_EQ(tmp->data_.name, elements[i]);
        tmp = tmp->next_;
    }
}
TEST(MathParserTest, ErrorParse) {
    Parser parser;
    EXPECT_THROW({
    try { parser.parse("*x+5.6"); }
    catch (const MyException& e) {
        EXPECT_STREQ(e.what(), "Start of str uncorrect\n*x+5.6\n^");
        throw e;
    }
        }, MyException);
    EXPECT_THROW({
    try { parser.parse("arctg(56)+5"); }
    catch (const MyException& e) {
        EXPECT_STREQ(e.what(), "Function unknow\narctg(56)+5\n^");
        throw e;
    }
        }, MyException);
    EXPECT_THROW({
    try { parser.parse("(x+5))-6"); }
    catch (const MyException& e) {
        EXPECT_STREQ(e.what(), "excess scoba\n(x+5))-6\n     ^");
        throw e;
    }
        }, MyException);
    EXPECT_THROW({
    try { parser.parse("56-89.+x"); }
    catch (const MyException& e) {
        EXPECT_STREQ(e.what(), "excess dote\n56-89.+x\n   ^");
        throw e;
    }
        }, MyException);
    EXPECT_THROW({
    try { parser.parse("x+67&9"); }
    catch (const MyException& e) {
        EXPECT_STREQ(e.what(), "Unknow element\nx+67&9\n    ^");
        throw e;
    }
        }, MyException);
    EXPECT_THROW({
    try { parser.parse(""); }
    catch (const MyException& e) {
        EXPECT_STREQ(e.what(), "str is empty\n\n^");
        throw e;
    }
        }, MyException);
    EXPECT_THROW({
    try { parser.parse("((67-89*x)"); }
    catch (const MyException& e) {
        EXPECT_STREQ(e.what(), "Unclosed scoba\n((67-89*x)\n         ^");
        throw e;
    }
        }, MyException);
}
