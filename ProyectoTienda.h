


#include "ProyectoTienda.h"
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

void Producto::mostrarInfo() const {
    cout << "Codigo: " << codigo
         << " | Nombre: " << nombre
         << " | Precio: $" << precio
         << " | Cantidad: " << cantidad << endl;