#include <iostream>
#include <fstream>
#include <cmath>
#include "exceptions.h"

// ── helpers ───────────────────────────────────────────────
void printSeparator(const std::string& title) {
    std::cout << "\n========== " << title << " ==========\n";
}


//  Лінійне рівняння:  b*x + c = 0

double solveLinear(double b, double c) {
    if (b == 0.0) {
        if (c == 0.0) throw InfiniteSolutionsException("solveLinear");
        else          throw NoSolutionException("solveLinear");
    }
    return -c / b;
}


//  Квадратне рівняння:  a*x^2 + b*x + c = 0

void solveQuadratic(double a, double b, double c,
    double& x1, double& x2) {
    if (a == 0.0)
        throw DegenerateEquationException("solveQuadratic");

    double d = b * b - 4.0 * a * c;

    if (d < 0.0)
        throw NegativeDiscriminantException(d, "solveQuadratic");

    x1 = (-b + std::sqrt(d)) / (2.0 * a);
    x2 = (-b - std::sqrt(d)) / (2.0 * a);
}


//  Читання коефіцієнтів з файлу

void readCoefficients(const std::string& filename,
    double& a, double& b, double& c) {
    std::ifstream file(filename);
    if (!file.is_open())
        throw FileNotFoundException(filename, "readCoefficients");

    if (!(file >> a >> b >> c))
        throw FileCorruptedException(filename, 1, "readCoefficients");
}

//  Виділення масиву

double* allocateArray(size_t n) {
    if (n == 0)
        throw AllocationFailedException(0, "allocateArray");

    double* arr = new (std::nothrow) double[n];
    if (!arr)
        throw AllocationFailedException(n * sizeof(double), "allocateArray");
    return arr;
}

double getElement(double* arr, size_t size, size_t idx) {
    if (!arr)
        throw NullPointerException("getElement");
    if (idx >= size)
        throw IndexOutOfBoundsException(idx, size, "getElement");
    return arr[idx];
}


//  MAIN — демонстрація всіх винятків

int main() {
    std::cout << "=== Custom Exception Hierarchy Demo ===\n";

    // ── 1. Квадратне рівняння — від'ємний дискримінант ──
    printSeparator("Quadratic: D < 0");
    try {
        double x1, x2;
        solveQuadratic(1, 0, 4, x1, x2);   // x^2 + 4 = 0
    }
    catch (const NegativeDiscriminantException& e) {
        std::cout << e.fullMessage() << "\n";
        std::cout << "  D = " << e.discriminant() << "\n";
    }

    // ── 2. Квадратне рівняння — a == 0 ──
    printSeparator("Quadratic: a = 0");
    try {
        double x1, x2;
        solveQuadratic(0, 2, -6, x1, x2);
    }
    catch (const DegenerateEquationException& e) {
        std::cout << e.fullMessage() << "\n";
    }

    // ── 3. Лінійне — нескінченно багато рішень ──
    printSeparator("Linear: 0x = 0");
    try {
        solveLinear(0, 0);
    }
    catch (const InfiniteSolutionsException& e) {
        std::cout << e.fullMessage() << "\n";
    }

    // ── 4. Лінійне — жодного рішення ──
    printSeparator("Linear: 0x = 5");
    try {
        solveLinear(0, 5);
    }
    catch (const NoSolutionException& e) {
        std::cout << e.fullMessage() << "\n";
    }

    // ── 5. Квадратне — успішне рішення ──
    printSeparator("Quadratic: success");
    try {
        double x1, x2;
        solveQuadratic(1, -5, 6, x1, x2);   // (x-2)(x-3)=0
        std::cout << "x1 = " << x1 << "  x2 = " << x2 << "\n";
    }
    catch (const MathException& e) {
        std::cout << e.fullMessage() << "\n";
    }

    // ── 6. Файл не знайдено ──
    printSeparator("File: not found");
    try {
        double a, b, c;
        readCoefficients("nonexistent.txt", a, b, c);
    }
    catch (const FileNotFoundException& e) {
        std::cout << e.fullMessage() << "\n";
        std::cout << "  File: " << e.filename() << "\n";
    }

    // ── 7. Пошкоджений файл ──
    printSeparator("File: corrupted");
    try {
        // Створюємо тимчасовий файл з некоректним вмістом
        { std::ofstream f("bad.txt"); f << "abc xyz ???"; }
        double a, b, c;
        readCoefficients("bad.txt", a, b, c);
        std::remove("bad.txt");
    }
    catch (const FileCorruptedException& e) {
        std::cout << e.fullMessage() << "\n";
        std::cout << "  At line: " << e.line() << "\n";
        std::remove("bad.txt");
    }

    // ── 8. Вихід за межі масиву ──
    printSeparator("Memory: index out of bounds");
    try {
        double* arr = allocateArray(5);
        for (size_t i = 0; i < 5; ++i) arr[i] = i * 1.1;

        std::cout << "arr[2] = " << getElement(arr, 5, 2) << "\n";
        std::cout << "arr[10] = " << getElement(arr, 5, 10) << "\n";  // кидає виняток
        delete[] arr;
    }
    catch (const IndexOutOfBoundsException& e) {
        std::cout << e.fullMessage() << "\n";
        std::cout << "  Index=" << e.index()
            << "  Size=" << e.containerSize() << "\n";
    }

    // ── 9. Нульовий вказівник ──
    printSeparator("Memory: null pointer");
    try {
        getElement(nullptr, 5, 0);
    }
    catch (const NullPointerException& e) {
        std::cout << e.fullMessage() << "\n";
    }

    // ── 10. Загальний обробник через базовий клас ──
    printSeparator("Catch via base AppException");
    try {
        double x1, x2;
        solveQuadratic(2, 0, 8, x1, x2);   // D < 0
    }
    catch (const AppException& e) {
        std::cout << "Caught by AppException: " << e.fullMessage() << "\n";
    }

    std::cout << "\n=== Done ===\n";
    return 0;
}