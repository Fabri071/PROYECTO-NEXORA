#include <QApplication>
#include "ProductoFactory.h"
#include "Inventario.h"
#include "VistaPOS.h"
#include "ControladorPOS.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    Inventario modelo;
    auto arroz = ProductoFactory::crearProducto("UNITARIO", "P001", "Arroz 1kg", 4.5, 12);
    arroz->setStockMinimo(5);
    modelo.agregarProducto(std::move(arroz));
    modelo.agregarProducto(ProductoFactory::crearProducto(
        TipoProducto::PERECIBLE, "P002", "Leche", 5.0, 20, "2026-12-01"));

    VistaPOS vista;
    ControladorPOS controlador(&vista, &modelo);
    vista.show();
    return app.exec();
}