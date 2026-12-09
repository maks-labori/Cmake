#pragma once
#include <iostream>
#include <string>
#include <utility>
#include "../Vector_lib/vector.h"
#include "../StackList_lib/StackList.h"
#include "../ListNode_lib/ListNode.h"


enum TypeLexem:uint8_t { Const, Var, OpenScoba, CloseScoba, Funct, Operator, UnOperator,NUL };

class MyException : public std::runtime_error {
private:
    std::pair<std::string, int> place_mistake;
    std::string final;
public:
    MyException(std::string message,std::pair<std::string, int> place):
        std::runtime_error(message), place_mistake(place){
        final = place_mistake.first + '\n';
        for (int i = 0;i < place_mistake.second;++i) {
            final += ' ';
        }
        final += '^';
        final = message + "\n" + final;
    }

    const char* what() const noexcept override {
        return final.c_str();
    }
};

struct Lexem {
    std::string name;
    TypeLexem type;
    double value;
    int priority;
    double (*function)(double);
    Lexem():Lexem("",NUL, DBL_MAX, -1, nullptr) {}
    Lexem(std::string _name, TypeLexem _type, double _value = DBL_MAX, int _priority = -1, double(*_function)(double) = nullptr)
        :name(_name),type(_type),value(_value),priority(_priority),function(_function){}
    void set_values(const std::string& name, TypeLexem _type,double value = DBL_MAX) {
        this->name = name;this->type = _type;this->value = value;
    }
    Lexem(const Lexem& other) {
        this->name = other.name;
        this->type = other.type;
        this->value = other.value;
        this->priority = other.priority;
        this->function = other.function;
    }
    Lexem operator=(const Lexem& other) {
        if (this != &other) {
            this->name = other.name;
            this->type = other.type;
            this->value = other.value;
            this->priority = other.priority;
            this->function = other.function;
        }
        return (*this);
    }
};
class Expression {
private:
    std::string expression;
    ListNode<Lexem> query;
    Vector<std::pair<char, double>> vars;
    double res;

public:
    std::string get_expression()const noexcept {
        return expression;
    }
    const ListNode<Lexem>& getLexems() noexcept {
        return query;
    }
    void setExpression(std::string expr) {
        expression = expr;
    }
    Expression() = default;
    Expression(const Expression& other){
        this->expression = other.expression;
        this->query = other.query;
        this->vars = other.vars;
        this->res = other.res;
    }
    Expression operator=(const Expression& other) {
        if (this != &other) {
            this->expression = other.expression;
            this->query = other.query;
            this->vars = other.vars;
            this->res = other.res;
        }
        return (*this);
    }
    void addLexem(Lexem lex) {
        query.push_back(lex);
    }
};
class Parser {
    Expression expr;
public:
    Expression& get_expr() { return expr; }
    void Parser::addLexemToExpr(const std::string& name, TypeLexem type, double value = DBL_MAX);
    void parse(const std::string& str);
};

bool isLetter(char letter) {
    bool isUp = (letter - 'A' >= 0 && letter - 'A' <= 25);
    bool isLow = (letter - 'a' >= 0 && letter - 'a' <= 25);
    return isUp || isLow;
}
bool isFunct(const std::string& name) {
    static const std::string arr[6] = { "sin","cos","tg","ctg","abs","ln"};
    for (int i = 0;i < 6;++i) { if (name == arr[i]) { return true; } }
    return false;
}
bool isFirst(char name) {
    static const char error_simbol[5] = { ')','+','*','/','^' };
    for (int i = 0;i < 5;++i) { if (name == error_simbol[i]) { return false; } }
    return true;
}
bool isOperation(char operation) {
    static const char operation_arr[5] = {'+','*','/','^','-'};
    for (int i = 0;i < 5;++i) { if (operation == operation_arr[i]) { return true; } }
    return false;
}
void Parser::addLexemToExpr(const std::string& name, TypeLexem type, double value) {
    Lexem lexem;
    lexem.set_values(name, type, value);
    expr.addLexem(lexem);
}

void Parser::parse(const std::string& str) {
    if (str.empty()) { throw MyException("str is empty", { str,0 }); }
    expr.setExpression(str);
    Stack<char> skobki(str.length());
    std::string name;
    if (!isFirst(str[0])) { throw MyException("Start of str uncorrect",{str,0}); }
    for (int i = 0;i < str.length();++i) {
        name = "";
        if (isLetter(str[i])) {
            int cnt = i;
            name += str[cnt];
            while (cnt < str.length() - 1 && isLetter(str[cnt + 1])) { name += str[cnt + 1];cnt++;continue; }
            if (name.length() == 1) {
                addLexemToExpr(name, Var);
                continue;
            }
            if (!isFunct(name)) { throw MyException("Function unknow", { str,i }); }
            addLexemToExpr(name, Funct);
            i = cnt;
            continue;
        }
        if (str[i] == '(') { 
            skobki.push(str[i]);
            addLexemToExpr("(", OpenScoba);
            continue;
        }
        if (str[i] == ')') {
            if(skobki.is_empty()){ throw MyException("excess scoba", { str,i }); }
            skobki.pop();
            addLexemToExpr(")", CloseScoba);continue;
        }
        if (std::isdigit(str[i])) {
            int cnt = i;
            name += str[cnt];
            while (cnt < str.length() - 1 && std::isdigit(str[cnt + 1])) { name += str[cnt + 1];cnt++;continue; }
            if (cnt != str.length() - 1 && str[cnt+1] == '.') {
                if(cnt+2 > str.length() || !std::isdigit(str[cnt+2])){ throw MyException("excess dote", { str,i }); }
                name += '.';cnt ++;
                while (cnt < str.length() - 1 && std::isdigit(str[cnt + 1])) { name += str[cnt + 1];cnt++;continue; }
            }
            addLexemToExpr(name, Const,std::stod(name));
            i = cnt;
            continue;
        }
        if (isOperation(str[i])) {
            name += str[i];
            TypeLexem type;
            if (str[i] == '-' && (i == 0 || str[i - 1] == '(')) {
                type = UnOperator;
            }
            else { type = Operator; }
            addLexemToExpr(name, type);
            continue;
        }
        throw MyException("Unknow element", { str,i });;
    }
    if (!skobki.is_empty()) { throw MyException("Unclosed scoba", { str, str.length() - 1 }); }
}