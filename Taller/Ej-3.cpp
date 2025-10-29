#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
using namespace std;

struct Producto {
    string nombre;
    double precio;
    int stock;

    
    Producto(string n, double p = 0.0, int s = 0)
        : nombre(n), precio(p), stock(s) {}

    
    static string toLower(const string &str) {
        string lower = str;
        transform(lower.begin(), lower.end(), lower.begin(),
                  [](unsigned char c){ return tolower(c); });
        return lower;
    }

    
    bool operator==(const Producto &otro) const {
        return toLower(nombre) == toLower(otro.nombre);
    }

    bool operator<(const Producto &otro) const {
        if (precio == otro.precio)
            return toLower(nombre) < toLower(otro.nombre);
        return precio < otro.precio;
    }

    void mostrar() const {
        cout << "Producto: " << nombre
             << " | Precio: $" << precio
             << " | Stock: " << stock << endl;
    }
};

int main() {
    vector<Producto> productos = {
        {"Manzanas", 3.0, 10},
        {"Bananas", 2.5, 15},
        {"Peras", 3.0, 8},
        {"Uvas", 4.0, 5}
    };

    cout << "=== Lista original ===" << endl;
    for (const auto &p : productos) p.mostrar();

   
    sort(productos.begin(), productos.end());

    cout << "\n=== Lista ordenada ===" << endl;
    for (const auto &p : productos) p.mostrar();

    
    Producto buscado("bananas");
    auto it = find(productos.begin(), productos.end(), buscado);

    if (it != productos.end()) {
        cout << "\nProducto encontrado: ";
        it->mostrar();
    } else {
        cout << "\nProducto no encontrado." << endl;
    }

    return 0;
}
