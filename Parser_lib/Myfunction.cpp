// Copyright 2026 Maksim

#include "Parser.h"

double Parser::mySin(double value, double accuracy) {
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
  long long k = std::llround(x / (PI / 2));
  double ost = x - k * (PI / 2);
  int quadrant = ((k % 4) + 4) % 4;

  if (quadrant == 0) return myCos(ost, accuracy);
  if (quadrant == 1) return -mySin(ost, accuracy);
  if (quadrant == 2) return -myCos(ost, accuracy);
  return mySin(ost, accuracy);
}
double Parser::myTg(double value, double accuracy) {
  double sin = mySin(value, accuracy);
  double cos = myCos(value, accuracy);
  if (myAbs(cos) < accuracy) {
    throw std::logic_error("tgx == 0");
  }
  return sin / cos;
}
double Parser::myCtg(double value, double accuracy) {
  double sin = mySin(value, accuracy);
  double cos = myCos(value, accuracy);
  if (myAbs(sin) < accuracy) {
    throw std::logic_error("tgx == 0");
  }
  return cos / sin;
}
double Parser::myAbs(double value, double empty) {
  return (value > 0) ? value : -value;
}
double Parser::myLn(double value, double accuracy) {
  if (value <= 0) {
    throw std::logic_error("ln for positive value");
  }
  int power = 0;
  double val = value;
  while (val < 0.5) {
    val *= 2;
    power--;
  }
  while (val > 2.0) {
    val *= 0.5;
    power++;
  }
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
  if (value > 709) {
    throw std::logic_error("Big num in value");
  }
  if (value < -709) {
    return 0;
  }
  double val = value;
  bool isNegative = (value < 0) ? true : false;
  if (isNegative) {
    val = -val;
  }
  int power = 0;
  while (val > 1) {
    val *= 0.5;
    power++;
  }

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
double Parser::Add(double value1, double value2) { return value1 + value2; }
double Parser::Sub(double value1, double value2) { return value1 - value2; }
double Parser::Mul(double value1, double value2) { return value1 * value2; }
double Parser::Dec(double value1, double value2) {
  if (value2 == 0) {
    throw std::logic_error("division by zero");
  }
  return value1 / value2;
}
double Parser::Pow(double value1, double value2) {
  if (value2 == 0) {
    return 1;
  }
  if (value1 == 0) {
    if (value2 == 0) {
      throw std::logic_error("0^0");
    }
    return 0;
  }
  if (value1 < 0) {
    long long p = std::llround(value2);
    double res = myExp(value2 * myLn(-value1));
    return (p % 2 != 0) ? -res : res;
  }
  return myExp(value2 * myLn(value1));
}
double Parser::Unar(double value1, double empty) { return -value1; }
