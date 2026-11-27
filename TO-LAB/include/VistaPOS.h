#pragma once
#include <QWidget>
#include <QLineEdit>
#include <QSpinBox>
#include <QPushButton>
#include <QLabel>
#include <QListWidget>

class VistaPOS : public QWidget {
    Q_OBJECT
public:
    explicit VistaPOS(QWidget *parent = nullptr);
    QString codigoIngresado() const { return edtCodigo->text().trimmed(); }
    int cantidadIngresada() const { return spnCantidad->value(); }
    void mostrarResultado(const QString &t) { lblResultado->setText(t); }
    void mostrarAlerta(const QString &t) { lstAlertas->addItem(t); }
    void limpiarCampos() { edtCodigo->clear(); spnCantidad->setValue(1); }

signals:
    void solicitarVenta();

private:
    QLineEdit *edtCodigo;
    QSpinBox *spnCantidad;
    QPushButton *btnVender;
    QLabel *lblResultado;
    QListWidget *lstAlertas;
};