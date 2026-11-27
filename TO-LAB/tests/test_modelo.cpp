// Pruebas del Modelo de NEXORA: no usan Qt ni ventanas.
// Compilar y ejecutar: ver README.md (seccion Pruebas).
#include <iostream>
#include <string>
#include "ProductoFactory.h"
#include "Inventario.h"

static int fallos = 0;
#define CHECK(cond) do { if (!(cond)) { ++fallos; \
    std::cout << "FALLO linea " << __LINE__ << ": " #cond << std::endl; } } while (0)

template <typename Ex, typename F>
static bool lanza(F f) {
    try { f(); } catch (const Ex &) { return true; } catch (...) { return false; }
    return false;
}

int main() {
    // Polimorfismo: mismo metodo, distinto resultado
    auto u = ProductoFactory::crearProducto(TipoProducto::UNITARIO, "U1", "Arroz", 10.0, 20);
    auto p = ProductoFactory::crearProducto(TipoProducto::PERECIBLE, "P1", "Leche", 10.0, 20, "2026-12-01");
    CHECK(u->calcularPrecio() == 10.0);
    CHECK(p->calcularPrecio() == 9.0);
    CHECK(p->descripcion().find("[PERECIBLE]") != std::string::npos);

    // Factory: tipos correctos y errores
    CHECK(dynamic_cast<ProductoUnitario*>(u.get()) != nullptr);
    CHECK(dynamic_cast<ProductoPerecible*>(p.get()) != nullptr);
    CHECK(lanza<std::invalid_argument>([]{ ProductoFactory::crearProducto("OTRO", "X", "X", 1.0, 1); }));
    CHECK(lanza<std::invalid_argument>([]{ ProductoFactory::crearProducto(TipoProducto::PERECIBLE, "Y", "Y", 1.0, 1); }));

    // Reglas de stock
    CHECK(lanza<std::invalid_argument>([]{ ProductoFactory::crearProducto("UNITARIO", "N", "N", -1.0, 1); }));
    u->descontarStock(5);
    CHECK(u->getStock() == 15);
    CHECK(lanza<std::runtime_error>([&]{ u->descontarStock(100); }));
    CHECK(lanza<std::invalid_argument>([&]{ u->descontarStock(0); }));
    CHECK(u->getStock() == 15);  // una venta rechazada no cambia el stock

    // Observer: avisa solo al llegar al minimo
    auto q = ProductoFactory::crearProducto("UNITARIO", "Q1", "Azucar", 4.0, 12);
    q->setStockMinimo(5);
    int avisos = 0;
    q->agregarObservador([&](const Producto &) { ++avisos; });
    q->descontarStock(5);   // quedan 7
    CHECK(avisos == 0);
    q->descontarStock(2);   // quedan 5 = minimo
    CHECK(avisos == 1);

    // Inventario: venta, errores y alertas reenviadas
    Inventario inv;
    inv.agregarProducto(ProductoFactory::crearProducto("UNITARIO", "A1", "Arroz", 4.5, 12));
    CHECK(inv.cantidad() == 1);
    CHECK(lanza<std::invalid_argument>([&]{
        inv.agregarProducto(ProductoFactory::crearProducto("UNITARIO", "A1", "Otro", 1.0, 1)); }));
    CHECK(lanza<std::invalid_argument>([&]{ inv.vender("NOEXISTE", 1); }));
    std::string ultima;
    inv.agregarObservador([&](const Producto &x) { ultima = x.getCodigo(); });
    inv.vender("A1", 5);    // quedan 7
    CHECK(ultima.empty());
    inv.vender("A1", 2);    // quedan 5 = minimo por defecto
    CHECK(ultima == "A1");

    if (fallos == 0) std::cout << "Todas las pruebas del Modelo pasaron." << std::endl;
    return fallos == 0 ? 0 : 1;
}
