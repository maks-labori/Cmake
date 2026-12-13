#pragma once
#include <iostream>
#include <string>
#include <utility>
#include "../Vector_lib/vector.h"
#include "../StackList_lib/StackList.h"
#include "../ListNode_lib/ListNode.h"
#include <optional>

constexpr double PI = 3.14159265358979323846;
constexpr double LN2 = 0.69314718055994530942;
constexpr double EPS = 1e-15;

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
    int priority; // 5 функции,4 - степень,3-унарный минус, 2-умножение и деление,1-сложение вычитание
    double (*function)(double,double);
    Lexem():Lexem("",NUL, DBL_MAX, -1, nullptr) {}
    Lexem(std::string _name, TypeLexem _type, double _value = DBL_MAX, int _priority = -1, double(*_function)(double,double) = nullptr)
        :name(_name),type(_type),value(_value),priority(_priority),function(_function){}
    void set_values(const std::string& name, TypeLexem _type,double value,int priority, double(*_function)(double,double)) {
        this->name = name;this->type = _type;this->value = value;this->priority = priority;this->function = _function;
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
    void setVars(const Vector<std::pair<char, double>> vars) {
        this->vars = vars;
    }
    void setRes(double res) {
        this->res = res;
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
    static int amountPriority(const std::string& name, TypeLexem type);
    static MathFunc amountFunct(const std::string& name, TypeLexem type);
    Expression& get_expr() { return expr; }
    void Parser::addLexemToExpr(const std::string& name, TypeLexem type, double value = DBL_MAX);
    void parse(const std::string& str);
    ListNode<Lexem> construct_polish_record();
    double amountResult(Vector<std::pair<char, double>>& vars, ListNode<Lexem>& list);
};
std::optional<double> find(const Vector<std::pair<char, double>>& vars,char letter) {
    for (int i = 0;i < vars.size();++i) {
        if (vars[i].first == letter) { return vars[i].second; }
    }
    return std::nullopt;
}
double Parser::amountResult(Vector<std::pair<char, double>>& vars,ListNode<Lexem>& list) {
    Stack<double> amount(expr.get_expression().length());
    Node<Lexem>* node = list.get_head();
    while (node) {
        if (node->data_.type == Const) {
            amount.push(node->data_.value);
        }
        else if (node->data_.type == Var) {
            std::optional<double> var = find(vars, node->data_.name[0]);
            if (!var) { throw std::logic_error("no way such vars"); }
            amount.push(*var);
        }
        else if(node->data_.type == Operator){
            double val1 = amount.pop();
            double val2 = amount.pop();
            amount.push(node->data_.function(val2, val1));
        }
        else {
            double val = amount.pop();
            amount.push(node->data_.function(val,EPS));
        }
        node = node->next_;
    }
    double res = amount.pop();
    expr.setVars(vars);
    expr.setRes(res);
    return res;
}


Parser::MathFunc Parser::amountFunct(const std::string& name, TypeLexem type) {
    if (name == "sin") { return mySin; }
    if (name == "cos") { return myCos; }
    if (name == "tg") { return myTg; }
    if (name == "ctg") { return myCtg; }
    if (name == "ln") { return myLn; }
    if (name == "abs") { return myAbs; }
    if (name == "exp") { return myExp; }
    if (type == UnOperator) { return Unar; }
    if (name == "+") { return Add; }
    if (name == "-") { return Sub; }
    if (name == "*") { return Mul; }
    if (name == "/") { return Dec; }
    if (name == "^") { return Pow; }
    return nullptr;
}

bool Parser::isLetter(char letter) {
    bool isUp = (letter - 'A' >= 0 && letter - 'A' <= 25);
    bool isLow = (letter - 'a' >= 0 && letter - 'a' <= 25);
    return isUp || isLow;
}
bool Parser::isFunct(const std::string& name) {
    static const std::string arr[7] = { "sin","cos","tg","ctg","abs","ln","exp"};
    for (int i = 0;i < 7;++i) { if (name == arr[i]) { return true; } }
    return false;
}
bool Parser::isFirst(char name) {
    static const char error_simbol[5] = { ')','+','*','/','^' };
    for (int i = 0;i < 5;++i) { if (name == error_simbol[i]) { return false; } }
    return true;
}
bool Parser::isOperation(char operation) {
    static const char operation_arr[5] = {'+','*','/','^','-'};
    for (int i = 0;i < 5;++i) { if (operation == operation_arr[i]) { return true; } }
    return false;
}

void Parser::addLexemToExpr(const std::string& name, TypeLexem type, double value) {
    Lexem lexem;
    int priority = amountPriority(name, type);
    Parser::MathFunc func = amountFunct(name, type);
    lexem.set_values(name, type, value,priority,func);
    expr.addLexem(lexem);
}
int Parser::amountPriority(const std::string& name, TypeLexem type) {
    if (type == OpenScoba || type == CloseScoba) { return 6; }
    if (type == Funct) { return 5; }
    if (type == Operator && name == "^") { return 4; }
    if (type == UnOperator) { return 3; }
    if (type == Operator && (name == "*" || name == "/")) { return 2; }
    if (type == Operator && (name == "+" || name == "-")) { return 1; }
    return -1;
}

// 5 функции,4 - степень,3-унарный минус, 2-умножение и деление,1-сложение вычитаниe
void Parser::parse(const std::string& str) {
    bool isEmpty = true;
    if (str.empty()) { throw MyException("str is empty", { str,0 }); }
    expr.setExpression(str);
    Stack<char> skobki(str.length());
    std::string name;
    if (!isFirst(str[0])) { throw MyException("start of str uncorrect",{str,0}); }
    for (int i = 0;i < str.length();++i) {
        name = "";
        if (isLetter(str[i])) {
            int cnt = i;
            name += str[cnt];
            while (cnt < str.length() - 1 && isLetter(str[cnt + 1])) { name += str[cnt + 1];cnt++;continue; }
            if (name.length() == 1) {
                addLexemToExpr(name, Var);isEmpty = false;
                continue;
            }
            if (!isFunct(name)) { throw MyException("function unknow", { str,i }); }
            if(cnt+1 < str.length() && str[cnt+1] != '('){ throw MyException("there not is skoba after func", { str,cnt }); }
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
            i = cnt;isEmpty = false;
            continue;
        }
        if (isOperation(str[i])) {
            if (i + 1 == str.length()) { throw MyException("operator in the end", { str,i }); }
            if (isOperation(str[i + 1])) { throw MyException("two operator near", { str,i }); }
            name += str[i];
            TypeLexem type;
            if (str[i] == '-' && (i == 0 || str[i - 1] == '(')) {
                type = UnOperator;
            }
            else { type = Operator; }
            addLexemToExpr(name, type);
            continue;
        }
        throw MyException("unknow element", { str,i });;
    }
    if (!skobki.is_empty()) { throw MyException("unclosed scoba", { str, str.length() - 1 }); }
    if (isEmpty) { throw MyException("there is not digits and parametrs", { str,str[0]}); }
}

ListNode<Lexem> Parser::construct_polish_record() {
    ListNode<Lexem> res;
    if (expr.get_expression().empty()) { throw MyException("need parse in the first time",{"",' '}); }
    Stack<Lexem> lexems(expr.getLexems().size());
    Node<Lexem>* tmp = expr.getLexems().get_head();
    while (tmp) {
        if (tmp->data_.type == Const || tmp->data_.type == Var) {
            res.push_back(tmp->data_);
        }
        else if (tmp->data_.type == CloseScoba) {
            while (lexems.top().type != OpenScoba) {
                res.push_back(lexems.pop());
            }
            lexems.pop();
        }
        else if (tmp->data_.type == OpenScoba) {
            lexems.push(tmp->data_);
        }
        else{
            while (!lexems.is_empty() && lexems.top().type != OpenScoba &&
                (lexems.top().priority > tmp->data_.priority ||
                    (lexems.top().priority == tmp->data_.priority && tmp->data_.name != "^"))) {
                res.push_back(lexems.pop());
            }
            lexems.push(tmp->data_);
        }
        tmp = tmp->next_;
    }
    while (!lexems.is_empty()) {
        res.push_back(lexems.pop());
    }
    return res;
}

double Parser::mySin(double value,double accuracy) {
    if (abs(value) <= PI / 4.0 + 1e-9) {
        double res = value;
        double tmp = value;
        int n = 1;
        while (abs(tmp) > accuracy) {
            tmp = -1 * tmp * value * value / ((2 * n) * (2 * n + 1));
            res += tmp;
            n++;
        }
        return res;
    }
    double x = std::fmod(value, PI * 2.0);
    long long k = std::llround(x / (PI / 2));
    double ost = x - k * (PI / 2);
    int quadrant = ((k % 4) + 4) % 4;

    if (quadrant == 0) return mySin(ost, accuracy);
    if (quadrant == 1) return myCos(ost, accuracy);
    if (quadrant == 2) return -mySin(ost, accuracy);
    return -myCos(ost, accuracy);
}
double Parser::myCos(double value, double accuracy) {
    if (abs(value) <= PI / 4.0 + 1e-9) {
        double res = 1;
        double tmp = 1;
        int n = 1;
        while (abs(tmp) > accuracy) {
            tmp = -1 * tmp * value * value / ((2 * n) * (2 * n - 1));
            res += tmp;
            n++;
        }
        return res;
    }
    double x = std::fmod(value, PI * 2.0);
    long long k = std::llround(x / (PI / 2)); //сколько четвертей
    double ost = x - k * (PI / 2); //остаток
    int quadrant = ((k % 4) + 4) % 4; //четверть

    if (quadrant == 0) return myCos(ost, accuracy);
    if (quadrant == 1) return -mySin(ost, accuracy);
    if (quadrant == 2) return -myCos(ost, accuracy);
    return mySin(ost, accuracy);
}
double Parser::myTg(double value, double accuracy) {
    double sin = mySin(value, accuracy);
    double cos = myCos(value, accuracy);
    if (myAbs(cos) < accuracy) { throw std::logic_error("tgx == 0"); }
    return sin / cos;
}
double Parser::myCtg(double value, double accuracy) {
    double sin = mySin(value, accuracy);
    double cos = myCos(value, accuracy);
    if (myAbs(sin) < accuracy) { throw std::logic_error("tgx == 0"); }
    return cos / sin;
}
double Parser::myAbs(double value,double empty) {
    return (value > 0) ? value : -value;
}
double Parser::myLn(double value, double accuracy) {
    if (value <= 0) {throw std::logic_error("ln for positive value");}
    int power = 0;
    double val = value;
    while (val < 0.5) { val *= 2;power--; }
    while (val > 2.0) { val *= 0.5;power++; }
    double res = (val - 1) / (val + 1);
    double y = res;
    double tmp = res;
    int n = 1;
    while (abs(tmp) > accuracy) {
        tmp = tmp * y * y;
        res += (tmp / (2 * n + 1.0));
        n++;
    }
    return res * 2 + power * LN2;

}
double Parser::myExp(double value, double accuracy) {
    if (value > 709) { throw std::logic_error("Big num in value"); }
    if (value < -709) { return 0; }
    double val = value;
    bool isNegative = (value < 0) ? true : false;
    if (isNegative) { val = -val; }
    int power = 0;
    while (val > 1) { val *= 0.5;power++; }

    double res = 1;
    double tmp = 1;
    int n = 1;
    while (abs(tmp) > accuracy) {
        tmp = tmp * val / n;
        res += tmp;
        n++;
    }
    while (power > 0) {
        res *= res;
        power--;
    }
    return (isNegative) ? (1.0 / res) : res;
}
double Parser::Add(double value1, double value2) {
    return value1 + value2;
}
double Parser::Sub(double value1, double value2) {
    return value1 - value2;
}
double Parser::Mul(double value1, double value2) {
    return value1 * value2;
}
double Parser::Dec(double value1, double value2) {
    if (value2 == 0) { throw std::logic_error("value / 0"); }
    return value1 / value2;
}
double Parser::Pow(double value1, double value2) {
    if (value2 == 0) { return 1; }
    if (value1 == 0) {
        if (value2 == 0) { throw std::logic_error("0^0"); }
        return 0;
    }
    if (value1 < 0) {
        long long p = std::llround(value2);
        double res = myExp(value2 * myLn(-value1));
        return (p % 2 != 0) ? -res : res;
    }
    return myExp(value2 * myLn(value1));
}
double Parser::Unar(double value1, double empty) {
    return -value1;
}