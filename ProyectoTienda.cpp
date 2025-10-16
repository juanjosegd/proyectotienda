
#ifndef CLIENTE_H
#define CLIENTE_H

#include <string>
#include <vector>
    using namespace std;

    class Cliente {
    private:
        string nombre;
        string cedula;
        vector<string> historial;

    public:
        Cliente();
        Cliente(string n, string c);
        ~Cliente();

        string getNombre() const;
        string getCedula() const;

        void agregarCompra(string info);
        void mostrarHistorial() const;
    };

#endif
#include "Cliente.h"
#include <iostream>
    using namespace std;

    Cliente::Cliente() {
        nombre = "";
        cedula = "";
    }

    Cliente::Cliente(string n, string c) {
        nombre = n;
        cedula = c;
    }

    Cliente::~Cliente() {
        // Destructor simple
    }

    string Cliente::getNombre() const { return nombre; }
    string Cliente::getCedula() const { return cedula; }

    void Cliente::agregarCompra(string info) {
        historial.push_back(info);
    }

    void Cliente::mostrarHistorial() const {
        cout << "Historial de compras de " << nombre << ":" << endl;
        for (const string &compra : historial) {
            cout << " - " << compra << endl;
        }
    }
#ifndef VENTA_H
#define VENTA_H

#include "Producto.h"
#include "Cliente.h"
#include <vector>
    using namespace std;

    class Venta {
    private:
        Cliente* cliente;
        vector<Producto*> productos;

    public:
        Venta(Cliente* c);
        ~Venta();

        void agregarProducto(Producto* p, int cantidad);
        void mostrarVenta() const;
        double totalVenta() const;
    };

#endif
#include "Venta.h"
#include <iostream>
    using namespace std;

    Venta::Venta(Cliente* c) {
        cliente = c;
    }

    Venta::~Venta() {
        // No borrar los productos porque no son propiedad de Venta
    }

    void Venta::agregarProducto(Producto* p, int cantidad) {
        if (p->getCantidad() >= cantidad) {
            p->setCantidad(p->getCantidad() - cantidad);
            productos.push_back(p);
            cliente->agregarCompra(p->getNombre() + " x" + to_string(cantidad));
        } else {
            cout << "No hay suficiente stock de " << p->getNombre() << endl;
        }
    }

    void Venta::mostrarVenta() const {
        cout << "Venta realizada a " << cliente->getNombre() << endl;
        for (Producto* p : productos) {
            cout << " - " << p->getNombre() << " ($" << p->getPrecio() << ")" << endl;
        }
        cout << "Total: $" << totalVenta() << endl;
    }

    double Venta::totalVenta() const {
        double total = 0;
        for (Producto* p : productos)
            total += p->getPrecio();
        return total;
    }
#ifndef TIENDA_H
#define TIENDA_H

#include "Producto.h"
#include "Cliente.h"
#include "Venta.h"
#include <vector>
    using namespace std;

    class Tienda {
    private:
        vector<Producto*> productos;
        vector<Cliente*> clientes;

    public:
        Tienda();
        ~Tienda();

        void registrarProducto(string codigo, string nombre, double precio, int cantidad);
        void registrarCliente(string nombre, string cedula);
        void registrarVenta(string cedulaCliente, string codigoProducto, int cantidad);
        void mostrarInventario() const;
        void valorTotalInventario() const;
    };

#endif
#include "Tienda.h"
#include <iostream>
    using namespace std;

    Tienda::Tienda() {}

    Tienda::~Tienda() {
        for (Producto* p : productos) delete p;
        for (Cliente* c : clientes) delete c;
    }

    void Tienda::registrarProducto(string codigo, string nombre, double precio, int cantidad) {
        productos.push_back(new Producto(codigo, nombre, precio, cantidad));
    }

    void Tienda::registrarCliente(string nombre, string cedula) {
        clientes.push_back(new Cliente(nombre, cedula));
    }

    void Tienda::registrarVenta(string cedulaCliente, string codigoProducto, int cantidad) {
        Cliente* c = nullptr;
        Producto* p = nullptr;

        for (Cliente* cli : clientes)
            if (cli->getCedula() == cedulaCliente) c = cli;

        for (Producto* prod : productos)
            if (prod->getCodigo() == codigoProducto) p = prod;

        if (c && p) {
            Venta v(c);
            v.agregarProducto(p, cantidad);
            v.mostrarVenta();
        } else {
            cout << "Cliente o producto no encontrado." << endl;
        }
    }

    void Tienda::mostrarInventario() const {
        cout << "\nInventario actual:\n";
        for (Producto* p : productos)
            p->mostrarInfo();
    }

    void Tienda::valorTotalInventario() const {
        double total = 0;
        for (Producto* p : productos)
            total += p->valorTotal();
        cout << "\nValor total del inventario: $" << total << endl;
    }
#include <iostream>
#include "Tienda.h"
    using namespace std;

    int main() {
        Tienda tienda;
        int opcion;

        do {
            cout << "\n==== TIENDA ECOLOGICA ====\n";
            cout << "1. Registrar producto\n";
            cout << "2. Registrar cliente\n";
            cout << "3. Registrar venta\n";
            cout << "4. Mostrar inventario\n";
            cout << "5. Mostrar valor total del inventario\n";
            cout << "0. Salir\n";
            cout << "Opcion: ";
            cin >> opcion;

            if (opcion == 1) {
                string codigo, nombre;
                double precio;
                int cantidad;
                cout << "Codigo: "; cin >> codigo;
                cout << "Nombre: "; cin >> nombre;
                cout << "Precio: "; cin >> precio;
                cout << "Cantidad: "; cin >> cantidad;
                tienda.registrarProducto(codigo, nombre, precio, cantidad);
            }
            else if (opcion == 2) {
                string nombre, cedula;
                cout << "Nombre: "; cin >> nombre;
                cout << "Cedula: "; cin >> cedula;
                tienda.registrarCliente(nombre, cedula);
            }
            else if (opcion == 3) {
                string cedula, codigo;
                int cantidad;
                cout << "Cedula cliente: "; cin >> cedula;
                cout << "Codigo producto: "; cin >> codigo;
                cout << "Cantidad: "; cin >> cantidad;
                tienda.registrarVenta(cedula, codigo, cantidad);
            }
            else if (opcion == 4) {
                tienda.mostrarInventario();
            }
            else if (opcion == 5) {
                tienda.valorTotalInventario();
            }

        } while (opcion != 0);

        cout << "Saliendo del sistema..." << endl;
        return 0;
    }

#ifndef PRODUCTO_H
    #define PRODUCTO_H

#include <string>
using namespace std;

class Producto {
private:
    string codigo;
    string nombre;
    double precio;
    int cantidad;

public:
    Producto();
    Producto(string c, string n, double p, int cant);
    ~Producto();

    string getCodigo() const;
    string getNombre() const;
    double getPrecio() const;
    int getCantidad() const;

    void setCantidad(int nuevaCantidad);
    double valorTotal() const;
    void mostrarInfo() const;
};

#endif
#include "Producto.h"
#include <iostream>
    using namespace std;

    Producto::Producto() {
        codigo = "";
        nombre = "";
        precio = 0.0;
        cantidad = 0;
    }

    Producto::Producto(string c, string n, double p, int cant) {
        codigo = c;
        nombre = n;
        precio = p;
        cantidad = cant;
    }

    Producto::~Producto() {
        // Destructor simple
    }

    string Producto::getCodigo() const { return codigo; }
    string Producto::getNombre() const { return nombre; }
    double Producto::getPrecio() const { return precio; }
    int Producto::getCantidad() const { return cantidad; }

    void Producto::setCantidad(int nuevaCantidad) { cantidad = nuevaCantidad; }

    double Producto::valorTotal() const {
        return precio * cantidad;
    }
