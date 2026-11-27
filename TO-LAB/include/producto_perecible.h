#pragma once
#include "producto.h"
#include <sstream>
#include <iomanip>

class ProductoPerecible : public Producto {
private:
    std::string fechaVencimiento;

public:
    ProductoPerecible(std::string codigo, std::string nombre, double precioVenta,
                      int stock, std::string fechaVencimiento)
        : Producto(codigo, nombre, precioVenta, stock),
        fechaVencimiento(fechaVencimiento) {}

    double calcularPrecio() const override { return precioVenta * 0.90; }

    std::string getFechaVencimiento() const { return fechaVencimiento; }

    std::string descripcion() const override {
        std::ostringstream os;
        os << "[PERECIBLE] " << nombre << " (" << codigo << ") - S/ "
           << std::fixed << std::setprecision(2) << calcularPrecio()
           << " - stock: " << stock << " - vence: " << fechaVencimiento;
        return os.str();
    }
};