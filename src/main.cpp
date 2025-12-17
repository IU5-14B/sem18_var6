#include "polynomial.h"
#include <iostream>
#include <iomanip>
#include <vector>

int main() {
    std::cout << "=========================================\n";
    std::cout << "   ВЫЧИСЛЕНИЕ ПОЛИНОМОВ: СРАВНЕНИЕ АЛГОРИТМОВ\n";
    std::cout << "=========================================\n\n";
    
    // Пример полинома: p(x) = 3x^4 - x^3 + 2x + 5
    std::vector<double> coefficients = {5, 2, 0, -1, 3}; // от меньшей степени к большей
    double x = -2.0;
    
    std::cout << "Полином: p(x) = ";
    PolynomialEvaluator::printPolynomial(coefficients);
    std::cout << "\n";
    std::cout << "Точка вычисления: x = " << x << "\n\n";
    
    // Алгоритм 1: вычисление от большей степени к меньшей
    auto result1 = PolynomialEvaluator::bruteForceDescending(coefficients, x);
    PolynomialEvaluator::printResults("Алгоритм 1 (от большей степени к меньшей)", 
                                      result1.first, 
                                      result1.second.first, 
                                      result1.second.second);
    
    // Алгоритм 2: вычисление от меньшей степени к большей
    auto result2 = PolynomialEvaluator::bruteForceAscending(coefficients, x);
    PolynomialEvaluator::printResults("Алгоритм 2 (от меньшей степени к большей)", 
                                      result2.first, 
                                      result2.second.first, 
                                      result2.second.second);
    
    // Алгоритм 3: схема Горнера
    auto result3 = PolynomialEvaluator::hornerScheme(coefficients, x);
    PolynomialEvaluator::printResults("Алгоритм 3 (схема Горнера)", 
                                      result3.first, 
                                      result3.second.first, 
                                      result3.second.second);
    
    // Анализ производительности
    std::cout << "=========================================\n";
    std::cout << "   АНАЛИЗ ПРОИЗВОДИТЕЛЬНОСТИ\n";
    std::cout << "=========================================\n\n";
    
    int n = coefficients.size() - 1; // степень полинома
    
    // Теоретические вычисления
    int bruteForceMultiplications = n * (n + 1) / 2 + n + 1;
    int bruteForceAdditions = n + 1;
    int hornerMultiplications = n;
    int hornerAdditions = n;
    
    std::cout << "Теоретический анализ для полинома степени " << n << ":\n";
    std::cout << "Алгоритм грубой силы:\n";
    std::cout << "  Умножений: " << bruteForceMultiplications << "\n";
    std::cout << "  Сложений: " << bruteForceAdditions << "\n";
    std::cout << "  Всего: " << (bruteForceMultiplications + bruteForceAdditions) << "\n\n";
    
    std::cout << "Схема Горнера:\n";
    std::cout << "  Умножений: " << hornerMultiplications << "\n";
    std::cout << "  Сложений: " << hornerAdditions << "\n";
    std::cout << "  Всего: " << (hornerMultiplications + hornerAdditions) << "\n\n";
    
    // Сравнение для разных сценариев
    std::cout << "Сравнение производительности:\n";
    std::cout << "1) Если умножение значительно медленнее сложения:\n";
    std::cout << "   Схема Горнера быстрее в " 
              << std::fixed << std::setprecision(1) 
              << (double)bruteForceMultiplications / hornerMultiplications 
              << " раз (по умножениям)\n\n";
    
    std::cout << "2) Если умножение и сложение выполняются за одинаковое время:\n";
    std::cout << "   Схема Горнера быстрее в " 
              << std::fixed << std::setprecision(1) 
              << (double)(bruteForceMultiplications + bruteForceAdditions) / 
                 (hornerMultiplications + hornerAdditions)
              << " раз\n\n";
    
    // Деление полинома с использованием схемы Горнера
    std::cout << "=========================================\n";
    std::cout << "   ДЕЛЕНИЕ ПОЛИНОМА ПО СХЕМЕ ГОРНЕРА\n";
    std::cout << "=========================================\n\n";
    
    std::cout << "Деление p(x) на (x + 2) [x = -2]:\n";
    auto divisionResult = PolynomialEvaluator::hornerDivision(coefficients, x);
    
    std::cout << "Частное: q(x) = ";
    PolynomialEvaluator::printPolynomial(divisionResult.first);
    std::cout << "\n";
    std::cout << "Остаток: r = " << divisionResult.second << "\n";
    
    // Проверка: p(x) = q(x)*(x+2) + r
    std::cout << "\nПроверка: p(x) = q(x)*(x+2) + r\n";
    std::cout << "p(" << x << ") = " << result3.first << "\n";
    
    // Вычисление q(x)*(x+2) + r
    std::vector<double> q_coeff = divisionResult.first;
    q_coeff.insert(q_coeff.begin(), 0); // Умножение на (x+2)
    
    for (size_t i = q_coeff.size() - 1; i > 0; i--) {
        q_coeff[i] = q_coeff[i-1];
    }
    q_coeff[0] = divisionResult.second;
    
    // Добавление умножения на 2
    for (size_t i = 0; i < divisionResult.first.size(); i++) {
        q_coeff[i] += 2 * divisionResult.first[i];
    }
    
    std::cout << "q(x)*(x+2) + r = ";
    PolynomialEvaluator::printPolynomial(q_coeff);
    std::cout << "\n";
    
    return 0;
}