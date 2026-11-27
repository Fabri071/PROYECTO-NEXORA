#pragma once
#include "producto.h"
#include <sstream>
#include <iomanip>

class ProductoUnitario : public Producto {
public:
    ProductoUnitario(std::string codigo, std::string nombre, double precioVenta, int stock)
        : Producto(codigo, nombre, precioVenta, stock) {}

    double calcularPrecio() const override { return precioVenta; }

    std::string descripcion() const override {
        std::ostringstream os;
        os << "[UNITARIO] " << nombre << " (" << codigo << ") - S/ "
           << std::fixed << std::setprecision(2) << calcularPrecio()
           << " - stock: " << stock;
        return os.str();
    }
};