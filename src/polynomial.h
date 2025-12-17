#ifndef POLYNOMIAL_H
#define POLYNOMIAL_H

#include <vector>
#include <utility>
#include <string>  // Добавлено для std::string

class PolynomialEvaluator {
public:
    // Алгоритм 1: вычисление от большей степени к меньшей
    static std::pair<double, std::pair<int, int>> bruteForceDescending(
        const std::vector<double>& coefficients, double x);
    
    // Алгоритм 2: вычисление от меньшей степени к большей
    static std::pair<double, std::pair<int, int>> bruteForceAscending(
        const std::vector<double>& coefficients, double x);
    
    // Алгоритм 3: схема Горнера
    static std::pair<double, std::pair<int, int>> hornerScheme(
        const std::vector<double>& coefficients, double x);
    
    // Деление полинома с использованием схемы Горнера
    static std::pair<std::vector<double>, double> hornerDivision(
        const std::vector<double>& coefficients, double root);
    
    // Вспомогательные функции
    static void printPolynomial(const std::vector<double>& coefficients);
    static void printResults(const std::string& method, double result, 
                             int multiplications, int additions);
};

#endif // POLYNOMIAL_H