#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

struct Polinomio {
    vector<double> coef;  

    
    Polinomio(int grado = 0) {
        coef.resize(grado + 1, 0.0);
    }

    
    void leer() {
        int grado;
        cout << "Ingrese el grado del polinomio: ";
        cin >> grado;
        coef.resize(grado + 1);

        for (int i = grado; i >= 0; --i) {
            cout << "Coeficiente de x^" << i << ": ";
            cin >> coef[i];
        }
    }

    
    void mostrar() const {
        bool primero = true;
        for (int i = coef.size() - 1; i >= 0; --i) {
            if (coef[i] != 0) {
                if (!primero && coef[i] > 0) cout << " + ";
                if (coef[i] < 0) cout << " - ";

                double valor = abs(coef[i]);
                if (i == 0) cout << valor;
                else if (i == 1) cout << valor << "x";
                else cout << valor << "x^" << i;

                primero = false;
            }
        }
        if (primero) cout << "0"; 
        cout << endl;
    }

    
    double evaluar(double x) const {
        double resultado = 0;
        for (int i = 0; i < coef.size(); ++i)
            resultado += coef[i] * pow(x, i);
        return resultado;
    }

    
    Polinomio operator+(const Polinomio &otro) const {
        int gradoMax = max(coef.size(), otro.coef.size());
        Polinomio suma(gradoMax - 1);
        for (int i = 0; i < gradoMax; ++i) {
            double a = (i < coef.size()) ? coef[i] : 0;
            double b = (i < otro.coef.size()) ? otro.coef[i] : 0;
            suma.coef[i] = a + b;
        }
        return suma;
    }
};

int main() {
    cout << "=== Polinomio 1 ===" << endl;
    Polinomio p1;
    p1.leer();

    cout << "\n=== Polinomio 2 ===" << endl;
    Polinomio p2;
    p2.leer();

    cout << "\nP1(x) = ";
    p1.mostrar();
    cout << "P2(x) = ";
    p2.mostrar();

    
    Polinomio suma = p1 + p2;
    cout << "\nSuma P1(x) + P2(x) = ";
    suma.mostrar();

   
    double x;
    cout << "\nIngrese un valor para x: ";
    cin >> x;
    cout << "P1(" << x << ") = " << p1.evaluar(x) << endl;

    return 0;
}
