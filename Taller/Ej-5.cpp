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

    void mostrar() const {
        cout << "Producto: " << nombre
             << " | Precio: $" << precio
             << " | Stock: " << stock << endl;
    }

    bool disponible() const { return stock > 0; }
};



void agregarProducto(vector<Producto> &inventario) {
    string nombre;
    double precio;
    int stock;

    cout << "\nIngrese nombre del producto: ";
    cin >> ws; getline(cin, nombre);
    cout << "Ingrese precio: ";
    cin >> precio;
    cout << "Ingrese stock: ";
    cin >> stock;

    inventario.emplace_back(nombre, precio, stock);
    cout << "✅ Producto agregado correctamente.\n";
}

void mostrarInventario(const vector<Producto> &inventario) {
    cout << "\n=== Inventario Actual ===\n";
    if (inventario.empty()) {
        cout << "No hay productos en el inventario.\n";
        return;
    }
    for (const auto &p : inventario)
        p.mostrar();
}

void buscarProducto(const vector<Producto> &inventario) {
    string nombre;
    cout << "\nIngrese el nombre a buscar: ";
    cin >> ws; getline(cin, nombre);

    auto it = find_if(inventario.begin(), inventario.end(),
                      [&](const Producto &p) {
                          string a = p.nombre, b = nombre;
                          transform(a.begin(), a.end(), a.begin(), ::tolower);
                          transform(b.begin(), b.end(), b.begin(), ::tolower);
                          return a == b;
                      });

    if (it != inventario.end())
        it->mostrar();
    else
        cout << "❌ Producto no encontrado.\n";
}

void actualizarProducto(vector<Producto> &inventario) {
    string nombre;
    cout << "\nIngrese el nombre del producto a actualizar: ";
    cin >> ws; getline(cin, nombre);

    auto it = find_if(inventario.begin(), inventario.end(),
                      [&](const Producto &p) {
                          string a = p.nombre, b = nombre;
                          transform(a.begin(), a.end(), a.begin(), ::tolower);
                          transform(b.begin(), b.end(), b.begin(), ::tolower);
                          return a == b;
                      });

    if (it != inventario.end()) {
        cout << "Producto encontrado:\n";
        it->mostrar();

        cout << "\n1. Actualizar precio\n2. Actualizar stock\nOpción: ";
        int opcion;
        cin >> opcion;
        if (opcion == 1) {
            cout << "Nuevo precio: ";
            cin >> it->precio;
        } else if (opcion == 2) {
            cout << "Nuevo stock: ";
            cin >> it->stock;
        } else {
            cout << "Opción no válida.\n";
            return;
        }
        cout << " Actualización exitosa.\n";
    } else {
        cout << " Producto no encontrado.\n";
    }
}

void eliminarSinStock(vector<Producto> &inventario) {
    inventario.erase(
        remove_if(inventario.begin(), inventario.end(),
                  [](const Producto &p) { return p.stock <= 0; }),
        inventario.end());
    cout << "  Productos sin stock eliminados.\n";
}

int main() {
    vector<Producto> inventario;
    int opcion;

    do {
        cout << "\n=== SISTEMA DE INVENTARIO ===\n";
        cout << "1. Agregar producto\n";
        cout << "2. Mostrar inventario\n";
        cout << "3. Buscar producto\n";
        cout << "4. Actualizar producto\n";
        cout << "5. Eliminar productos sin stock\n";
        cout << "0. Salir\n";
        cout << "Seleccione una opción: ";
        cin >> opcion;

        switch (opcion) {
            case 1: agregarProducto(inventario); break;
            case 2: mostrarInventario(inventario); break;
            case 3: buscarProducto(inventario); break;
            case 4: actualizarProducto(inventario); break;
            case 5: eliminarSinStock(inventario); break;
            case 0: cout << "Saliendo...\n"; break;
            default: cout << "Opción no válida.\n";
        }
    } while (opcion != 0);

    return 0;
}
