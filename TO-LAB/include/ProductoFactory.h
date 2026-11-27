#pragma once
#include "producto.h"
#include "producto_unitario.h"
#include "producto_perecible.h"
#include <memory>
#include <stdexcept>

enum class TipoProducto { UNITARIO, PERECIBLE };

class ProductoFactory {
public:
    static std::unique_ptr<Producto> crearProducto(
        TipoProducto tipo, std::string codigo, std::string nombre,
        double precioVenta, int stock, std::string extra = "") {
        switch (tipo) {
        case TipoProducto::UNITARIO:
            return std::make_unique<ProductoUnitario>(codigo, nombre, precioVenta, stock);
        case TipoProducto::PERECIBLE:
            if (extra.empty())
                throw std::invalid_argument("El perecible requiere fecha de vencimiento");
            return std::make_unique<ProductoPerecible>(codigo, nombre, precioVenta, stock, extra);
        }
        throw std::invalid_argument("Tipo de Producto no reconocido");
    }

    static std::unique_ptr<Producto> crearProducto(
        const std::string &tipo, std::string codigo, std::string nombre,
        double precioVenta, int stock, std::string extra = "") {
        if (tipo == "UNITARIO")
            return crearProducto(TipoProducto::UNITARIO, codigo, nombre, precioVenta, stock, extra);
        if (tipo == "PERECIBLE")
            return crearProducto(TipoProducto::PERECIBLE, codigo, nombre, precioVenta, stock, extra);
        throw std::invalid_argument("Tipo de Producto no reconocido: " + tipo);
    }
};