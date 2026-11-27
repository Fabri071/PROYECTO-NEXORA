#pragma once
#include <string>
#include <stdexcept>
#include <vector>
#include <functional>

class Producto {
protected:
    std::string codigo;
    std::string nombre;
    double precioVenta;
    int stock;
    int stockMinimo;
    std::vector<std::function<void(const Producto&)>> observadores;

    void notificar() const {
        for (const auto &obs : observadores) obs(*this);
    }

public:
    Producto(std::string codigo, std::string nombre, double precioVenta, int stock)
        : codigo(codigo), nombre(nombre), precioVenta(precioVenta), stock(stock), stockMinimo(5) {
        if (precioVenta < 0 || stock < 0)
            throw std::invalid_argument("Precio y stock no pueden ser negativos");
    }

    virtual ~Producto() {}

    virtual double calcularPrecio() const = 0;
    virtual std::string descripcion() const = 0;

    void agregarObservador(std::function<void(const Producto&)> obs) {
        observadores.push_back(obs);
    }

    void setStockMinimo(int minimo) {
        if (minimo < 0) throw std::invalid_argument("Stock minimo invalido");
        stockMinimo = minimo;
    }

    void descontarStock(int cantidad) {
        if (cantidad <= 0) throw std::invalid_argument("Cantidad invalida");
        if (cantidad > stock) throw std::runtime_error("Stock insuficiente");
        stock -= cantidad;
        if (stock <= stockMinimo) notificar();
    }

    std::string getCodigo() const { return codigo; }
    std::string getNombre() const { return nombre; }
    int getStock() const { return stock; }
    int getStockMinimo() const { return stockMinimo; }
};