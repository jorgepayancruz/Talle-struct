#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

struct Contacto {
    string nombre;
    string telefono;
    string email;

    Contacto(string n = "", string t = "", string e = "")
        : nombre(n), telefono(t), email(e) {}

    void mostrar() const {
        cout << "Nombre: " << nombre
             << " | Teléfono: " << telefono
             << " | Email: " << email << endl;
    }
};

// --- Funciones de la agenda ---

void agregarContacto(vector<Contacto> &agenda) {
    string nombre, telefono, email;
    cout << "\nIngrese nombre: ";
    cin >> ws; getline(cin, nombre);
    cout << "Ingrese teléfono: ";
    getline(cin, telefono);
    cout << "Ingrese email: ";
    getline(cin, email);

    agenda.emplace_back(nombre, telefono, email);
    cout << " Contacto agregado correctamente.\n";
}

void mostrarAgenda(const vector<Contacto> &agenda) {
    cout << "\n=== Agenda de Contactos ===\n";
    if (agenda.empty()) {
        cout << "No hay contactos registrados.\n";
        return;
    }
    for (const auto &c : agenda)
        c.mostrar();
}

void buscarContacto(const vector<Contacto> &agenda) {
    string nombre;
    cout << "\nIngrese el nombre del contacto a buscar: ";
    cin >> ws; getline(cin, nombre);

    bool encontrado = false;
    for (const auto &c : agenda) {
        string n1 = c.nombre, n2 = nombre;
        transform(n1.begin(), n1.end(), n1.begin(), ::tolower);
        transform(n2.begin(), n2.end(), n2.begin(), ::tolower);
        if (n1.find(n2) != string::npos) {  // búsqueda parcial
            c.mostrar();
            encontrado = true;
        }
    }

    if (!encontrado)
        cout << " No se encontró ningún contacto con ese nombre.\n";
}

void editarContacto(vector<Contacto> &agenda) {
    string nombre;
    cout << "\nIngrese el nombre del contacto a editar: ";
    cin >> ws; getline(cin, nombre);

    auto it = find_if(agenda.begin(), agenda.end(),
                      [&](const Contacto &c) {
                          string n1 = c.nombre, n2 = nombre;
                          transform(n1.begin(), n1.end(), n1.begin(), ::tolower);
                          transform(n2.begin(), n2.end(), n2.begin(), ::tolower);
                          return n1 == n2;
                      });

    if (it != agenda.end()) {
        cout << "Contacto encontrado:\n";
        it->mostrar();

        cout << "\n1. Editar teléfono\n2. Editar email\nOpción: ";
        int op;
        cin >> op;
        cin.ignore();
        if (op == 1) {
            cout << "Nuevo teléfono: ";
            getline(cin, it->telefono);
        } else if (op == 2) {
            cout << "Nuevo email: ";
            getline(cin, it->email);
        } else {
            cout << "Opción inválida.\n";
        }
        cout << " Contacto actualizado.\n";
    } else {
        cout << " Contacto no encontrado.\n";
    }
}

void eliminarContacto(vector<Contacto> &agenda) {
    string nombre;
    cout << "\nIngrese el nombre del contacto a eliminar: ";
    cin >> ws; getline(cin, nombre);

    auto nuevoFin = remove_if(agenda.begin(), agenda.end(),
                              [&](const Contacto &c) {
                                  string n1 = c.nombre, n2 = nombre;
                                  transform(n1.begin(), n1.end(), n1.begin(), ::tolower);
                                  transform(n2.begin(), n2.end(), n2.begin(), ::tolower);
                                  return n1 == n2;
                              });

    if (nuevoFin != agenda.end()) {
        agenda.erase(nuevoFin, agenda.end());
        cout << "  Contacto eliminado.\n";
    } else {
        cout << " No se encontró el contacto.\n";
    }
}

// --- Programa principal ---
int main() {
    vector<Contacto> agenda;
    int opcion;

    do {
        cout << "\n=== SISTEMA DE GESTIÓN DE CONTACTOS ===\n";
        cout << "1. Agregar contacto\n";
        cout << "2. Mostrar todos\n";
        cout << "3. Buscar contacto\n";
        cout << "4. Editar contacto\n";
        cout << "5. Eliminar contacto\n";
        cout << "0. Salir\n";
        cout << "Seleccione una opción: ";
        cin >> opcion;

        switch (opcion) {
            case 1: agregarContacto(agenda); break;
            case 2: mostrarAgenda(agenda); break;
            case 3: buscarContacto(agenda); break;
            case 4: editarContacto(agenda); break;
            case 5: eliminarContacto(agenda); break;
            case 0: cout << "Saliendo...\n"; break;
            default: cout << "Opción no válida.\n";
        }

    } while (opcion != 0);

    return 0;
}
