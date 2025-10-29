#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

struct Producto {
    string nombre;
    double precio;
    int stock;

    
    Producto(string n, double p = 0.0, int s = 0)
        : nombre(n), precio(p), stock(s) {}

    
    bool disponible() const {
        return stock > 0;
    }

    bool esValido() const {
        return !nombre.empty() && precio >= 0;
    }

    void mostrar() const {
        cout << "Producto: " << nombre
             << " | Precio: $" << precio
             << " | Stock: " << stock << endl;
    }
};

int main() {
    
    vector<Producto> productos = {
        {"Manzanas", 2.5, 10},
        {"", 1.5, 5},        // nombre vacío → inválido
        {"Peras", -2.0, 8},  // precio negativo → inválido
        {"Uvas", 3.0, 0},    // stock 0 → no disponible
        {"Bananas", 2.0, 15}
    };

    cout << "=== Lista original ===" << endl;
    for (const auto &p : productos) p.mostrar();

    
    productos.erase(
        remove_if(productos.begin(), productos.end(),
            [](const Producto &p) { return !p.esValido() || !p.disponible(); }),
        productos.end()
    );

    cout << "\n=== Productos válidos y disponibles ===" << endl;
    for (const auto &p : productos) p.mostrar();

    return 0;
}
