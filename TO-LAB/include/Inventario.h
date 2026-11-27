#pragma once
#include "producto.h"
#include <map>
#include <memory>
#include <functional>
#include <vector>
#include <stdexcept>

class Inventario {
private:
    std::map<std::string, std::unique_ptr<Producto>> productos;
    std::vector<std::function<void(const Producto&)>> observadores;

public:
    void agregarObservador(std::function<void(const Producto&)> obs) {
        observadores.push_back(obs);
    }

    void agregarProducto(std::unique_ptr<Producto> p) {
        std::string cod = p->getCodigo();
        if (productos.count(cod))
            throw std::invalid_argument("Codigo duplicado: " + cod);
        p->agregarObservador([this](const Producto &prod) {
            for (auto &o : observadores) o(prod);
        });
        productos[cod] = std::move(p);
    }

    const Producto& vender(const std::string &codigo, int cantidad) {
        auto it = productos.find(codigo);
        if (it == productos.end())
            throw std::invalid_argument("Producto no encontrado: " + codigo);
        it->second->descontarStock(cantidad);
        return *it->second;
    }

    size_t cantidad() const { return productos.size(); }
};