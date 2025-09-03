#include <iostream>
using namespace std;

class Fraction {
private:
    int numerator;
    int denominator;

   
    static int gcd_int(int a, int b) {
        if (a == 0) return b < 0 ? -b : b;
        if (b == 0) return a < 0 ? -a : a;
        if (a < 0) a = -a;
        if (b < 0) b = -b;
        while (b != 0) {
            int t = a % b;
            a = b;
            b = t;
        }
        return a;
    }

    void reduce() {
        int g = gcd_int(numerator, denominator);
        if (g != 0) {
            numerator /= g;
            denominator /= g;
        }

        if (denominator < 0) {
            numerator = -numerator;
            denominator = -denominator;
        }
    }

public:
    Fraction(int num = 0, int den = 1) {
        numerator = num;
        denominator = (den == 0) ? 1 : den; 
        reduce();
    }

    void input() {
        cout << "Введіть чисельник: ";
        cin >> numerator;
        cout << "Введіть знаменник: ";
        cin >> denominator;
        if (denominator == 0) {
            cout << "Знаменник не може бути 0! Змінено на 1.\n";
            denominator = 1;
        }
        reduce();
    }

    void display() const {
        cout << numerator << "/" << denominator;
    }

    Fraction add(const Fraction& other) const {
        int num = numerator * other.denominator + other.numerator * denominator;
        int den = denominator * other.denominator;
        return Fraction(num, den);
    }

    Fraction subtract(const Fraction& other) const {
        int num = numerator * other.denominator - other.numerator * denominator;
        int den = denominator * other.denominator;
        return Fraction(num, den);
    }

    Fraction multiply(const Fraction& other) const {
        int num = numerator * other.numerator;
        int den = denominator * other.denominator;
        return Fraction(num, den);
    }

    Fraction divide(const Fraction& other) const {
        if (other.numerator == 0) {
            cout << "Помилка: ділення на нульовий дріб!\n";
            return Fraction(0, 1);
        }
        int num = numerator * other.denominator;
        int den = denominator * other.numerator;
        return Fraction(num, den);
    }
};

int main() {
    Fraction f1, f2;
    cout << "Введення першого дробу:\n";
    f1.input();
    cout << "Введення другого дробу:\n";
    f2.input();

    cout << "\nПерший дріб: ";
    f1.display();
    cout << "\nДругий дріб: ";
    f2.display();

    cout << "\n\nДодавання: ";
    f1.add(f2).display();

    cout << "\nВіднімання: ";
    f1.subtract(f2).display();

    cout << "\nМноження: ";
    f1.multiply(f2).display();

    cout << "\nДілення: ";
    f1.divide(f2).display();

    cout << endl;
    return 0;
}
