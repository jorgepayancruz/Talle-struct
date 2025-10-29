#include <iostream>
#include <string>
using namespace std;

struct Producto {
    string nombre;
    double precio;
    int stock;

    
    Producto(string n, double p = 0.0, int s = 0)
        : nombre(n), precio(p), stock(s) {}

    
    void mostrar() const {
        cout << "Producto: " << nombre
             << " | Precio: $" << precio
             << " | Stock: " << stock << endl;
    }
};

int main() {
    
    Producto p1("Manzanas");
    Producto p2("Bananas", 2.50);
    Producto p3("Peras", 3.75, 20);

    
    p1.mostrar();
    p2.mostrar();
    p3.mostrar();

    return 0;
}
