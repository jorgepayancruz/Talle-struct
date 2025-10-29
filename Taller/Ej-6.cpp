#include <iostream>
#include <numeric>  
using namespace std;

struct Fraccion {
    int num; 
    int den;  

    
    Fraccion(int n = 0, int d = 1) {
        if (d == 0) {
            cerr << " Error: denominador no puede ser cero. Se ajusta a 1.\n";
            d = 1;
        }
        num = n;
        den = d;
        simplificar();
    }

    
    void simplificar() {
        int mcd = gcd(num, den);
        num /= mcd;
        den /= mcd;
        if (den < 0) {  
            num = -num;
            den = -den;
        }
    }

    
    void mostrar() const {
        cout << num << "/" << den;
    }

    
    Fraccion operator+(const Fraccion &otra) const {
        Fraccion res(num * otra.den + otra.num * den, den * otra.den);
        res.simplificar();
        return res;
    }

    Fraccion operator-(const Fraccion &otra) const {
        Fraccion res(num * otra.den - otra.num * den, den * otra.den);
        res.simplificar();
        return res;
    }

    Fraccion operator*(const Fraccion &otra) const {
        Fraccion res(num * otra.num, den * otra.den);
        res.simplificar();
        return res;
    }

    Fraccion operator/(const Fraccion &otra) const {
        Fraccion res(num * otra.den, den * otra.num);
        res.simplificar();
        return res;
    }

    
    bool operator==(const Fraccion &otra) const {
        return num == otra.num && den == otra.den;
    }
};

int main() {
    Fraccion f1(2, 3);
    Fraccion f2(3, 4);

    cout << "Fracción 1: "; f1.mostrar(); cout << endl;
    cout << "Fracción 2: "; f2.mostrar(); cout << endl;

    Fraccion suma = f1 + f2;
    Fraccion resta = f1 - f2;
    Fraccion mult = f1 * f2;
    Fraccion div = f1 / f2;

    cout << "\n=== Operaciones ===" << endl;
    cout << "Suma: "; suma.mostrar(); cout << endl;
    cout << "Resta: "; resta.mostrar(); cout << endl;
    cout << "Multiplicación: "; mult.mostrar(); cout << endl;
    cout << "División: "; div.mostrar(); cout << endl;

    cout << "\n¿f1 == f2? " << (f1 == f2 ? "Sí" : "No") << endl;

    return 0;
}
