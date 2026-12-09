/*
 * ООП, лабораторна робота №6 (варіант 1).
 * Абстрактний клас Shape з віртуальною функцією area().
 * Кулинич Дмитро Андрійович, КН-2528Б.
 */
#include <cmath>
#include <iomanip>
#include <iostream>

constexpr double PI = 3.14159265358979323846;

class Shape {
public:
    virtual double area() const = 0;
    virtual const char* name() const = 0;
    virtual ~Shape() { std::cout << "  ~Shape\n"; }
};

class Rectangle : public Shape {
    double w, h;
public:
    Rectangle(double width, double height) : w(width), h(height) {}
    double area() const override { return w * h; }
    const char* name() const override { return "Прямокутник"; }
};

class Circle : public Shape {
    double r;
public:
    explicit Circle(double radius) : r(radius) {}
    double area() const override { return PI * r * r; }
    const char* name() const override { return "Коло"; }
};

class RightTriangle : public Shape {
    double a, b;
public:
    RightTriangle(double leg1, double leg2) : a(leg1), b(leg2) {}
    double area() const override { return 0.5 * a * b; }
    const char* name() const override { return "Прямокутний трикутник"; }
};

class Trapezoid : public Shape {
    double a, b, h;
public:
    Trapezoid(double base1, double base2, double height) : a(base1), b(base2), h(height) {}
    double area() const override { return (a + b) * h / 2.0; }
    const char* name() const override { return "Трапеція"; }
};

int main() {
    constexpr int N = 4;
    Shape* shapes[N] = {
        new Rectangle(10.0, 5.0),
        new Circle(7.0),
        new RightTriangle(6.0, 8.0),
        new Trapezoid(4.0, 10.0, 6.0),
    };

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Площа фігур (через масив вказівників на абстрактний клас):\n\n";
    double total = 0.0;
    for (int i = 0; i < N; ++i) {
        double s = shapes[i]->area();
        total += s;
        std::cout << i + 1 << ". " << shapes[i]->name() << ": " << s << "\n";
    }
    std::cout << "\nСумарна площа: " << total << "\n\n";

    std::cout << "Знищення об'єктів:\n";
    for (int i = 0; i < N; ++i) {
        delete shapes[i];
    }
    return 0;
}
