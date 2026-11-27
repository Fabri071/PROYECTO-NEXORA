#include "VistaPOS.h"
#include <QFormLayout>
#include <QVBoxLayout>

VistaPOS::VistaPOS(QWidget *parent) : QWidget(parent) {
    setWindowTitle("NEXORA - Punto de Venta");
    edtCodigo = new QLineEdit(this);
    spnCantidad = new QSpinBox(this);
    spnCantidad->setRange(1, 9999);
    btnVender = new QPushButton("Vender", this);
    lblResultado = new QLabel("(sin ventas aun)", this);
    lstAlertas = new QListWidget(this);

    auto *form = new QFormLayout();
    form->addRow("Codigo:", edtCodigo);
    form->addRow("Cantidad:", spnCantidad);

    auto *layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(btnVender);
    layout->addWidget(lblResultado);
    layout->addWidget(new QLabel("Alertas de stock bajo:", this));
    layout->addWidget(lstAlertas);

    connect(btnVender, &QPushButton::clicked, this, &VistaPOS::solicitarVenta);
}