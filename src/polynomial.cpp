#include "polynomial.h"
#include <iostream>
#include <cmath>
#include <string>

// Алгоритм 1: вычисление от большей степени к меньшей
std::pair<double, std::pair<int, int>> PolynomialEvaluator::bruteForceDescending(
    const std::vector<double>& coefficients, double x) {
    
    int multiplications = 0;
    int additions = 0;
    double result = 0.0;
    int n = coefficients.size() - 1;
    
    for (int i = n; i >= 0; i--) {
        double power = 1.0;
        
        // Вычисление x^i
        for (int j = 1; j <= i; j++) {
            power *= x;
            multiplications++;
        }
        
        result += coefficients[i] * power;
        multiplications++; // умножение coefficients[i] * power
        additions++;       // сложение result + ...
    }
    
    return {result, {multiplications, additions}};
}

// Алгоритм 2: вычисление от меньшей степени к большей
std::pair<double, std::pair<int, int>> PolynomialEvaluator::bruteForceAscending(
    const std::vector<double>& coefficients, double x) {
    
    int multiplications = 0;
    int additions = 0;
    double result = 0.0;
    int n = coefficients.size() - 1;
    
    for (int i = 0; i <= n; i++) {
        double term = coefficients[i];
        
        // Вычисление coefficients[i] * x^i
        for (int j = 0; j < i; j++) {
            term *= x;
            multiplications++;
        }
        
        result += term;
        additions++;
    }
    
    return {result, {multiplications, additions}};
}

// Алгоритм 3: схема Горнера
std::pair<double, std::pair<int, int>> PolynomialEvaluator::hornerScheme(
    const std::vector<double>& coefficients, double x) {
    
    int multiplications = 0;
    int additions = 0;
    int n = coefficients.size() - 1;
    double result = coefficients[n];
    
    for (int i = n - 1; i >= 0; i--) {
        result = result * x + coefficients[i];
        multiplications++;
        additions++;
    }
    
    return {result, {multiplications, additions}};
}

// Деление полинома с использованием схемы Горнера
std::pair<std::vector<double>, double> PolynomialEvaluator::hornerDivision(
    const std::vector<double>& coefficients, double root) {
    
    int n = coefficients.size() - 1;
    std::vector<double> quotient(n);
    double remainder = coefficients[n];
    quotient[n - 1] = remainder;
    
    for (int i = n - 1; i >= 1; i--) {
        remainder = remainder * root + coefficients[i];
        quotient[i - 1] = remainder;
    }
    
    // Последний шаг для получения остатка
    remainder = remainder * root + coefficients[0];
    
    return {quotient, remainder};
}

// Вспомогательные функции
void PolynomialEvaluator::printPolynomial(const std::vector<double>& coefficients) {
    int n = coefficients.size() - 1;
    bool firstTerm = true;
    
    for (int i = n; i >= 0; i--) {
        if (coefficients[i] != 0) {
            if (!firstTerm) {
                std::cout << (coefficients[i] > 0 ? " + " : " - ");
            } else if (coefficients[i] < 0) {
                std::cout << "-";
            }
            
            double absCoeff = std::abs(coefficients[i]);
            
            if (absCoeff != 1 || i == 0) {
                if (!firstTerm || coefficients[i] < 0) {
                    std::cout << absCoeff;
                } else {
                    std::cout << coefficients[i];
                }
            }
            
            if (i > 0) {
                std::cout << "x";
                if (i > 1) {
                    std::cout << "^" << i;
                }
            }
            
            firstTerm = false;
        }
    }
    
    if (firstTerm) {
        std::cout << "0";
    }
}

void PolynomialEvaluator::printResults(const std::string& method, double result, 
                                       int multiplications, int additions) {
    std::cout << method << ":\n";
    std::cout << "  Результат: " << result << "\n";
    std::cout << "  Умножений: " << multiplications << "\n";
    std::cout << "  Сложений: " << additions << "\n";
    std::cout << "  Всего операций: " << (multiplications + additions) << "\n\n";
}