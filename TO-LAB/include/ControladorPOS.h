#pragma once
#include <QObject>
#include <QString>
#include "VistaPOS.h"
#include "Inventario.h"

class ControladorPOS : public QObject {
    Q_OBJECT
public:
    ControladorPOS(VistaPOS *vista, Inventario *modelo, QObject *parent = nullptr)
        : QObject(parent), vista(vista), modelo(modelo) {
        connect(vista, &VistaPOS::solicitarVenta,
                this, &ControladorPOS::onSolicitarVenta);

        modelo->agregarObservador([vista](const Producto &p) {
            vista->mostrarAlerta(QString("Reponer %1 (%2): quedan %3 (minimo %4)")
                                     .arg(QString::fromStdString(p.getNombre()),
                                          QString::fromStdString(p.getCodigo()))
                                     .arg(p.getStock()).arg(p.getStockMinimo()));
        });
    }

private slots:
    void onSolicitarVenta() {
        QString codigo = vista->codigoIngresado();
        if (codigo.isEmpty()) {
            vista->mostrarResultado("Ingrese el codigo del producto.");
            return;
        }
        try {
            const Producto &p = modelo->vender(codigo.toStdString(),
                                               vista->cantidadIngresada());
            vista->mostrarResultado("Venta registrada. " +
                                    QString::fromStdString(p.descripcion()));
            vista->limpiarCampos();
        } catch (const std::exception &e) {
            vista->mostrarResultado(QString("Error: ") + e.what());
        }
    }

private:
    VistaPOS *vista;
    Inventario *modelo;
};