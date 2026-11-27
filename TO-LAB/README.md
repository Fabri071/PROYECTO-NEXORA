# NEXORA — Punto de Venta con MVC (C++ / Qt)

Proyecto del curso **Tecnología de Objetos** (UNSA · Ingeniería de Sistemas · 2026).

NEXORA es una aplicación de escritorio para pequeños negocios. Esta versión de laboratorio implementa su
núcleo: **catálogo de productos, venta en el punto de venta y alertas de stock bajo**, organizado con el
patrón **MVC** y los patrones **Factory Method** y **Observer**.

## Docente
**Roxana Evelyn Limache Calatayud**

## Integrantes

| Integrante | CUI | Grupo de Teoría | Grupo de Lab |
|---|---|:---:|:---:|
| Quispe Rupaylla Fabrizio Alonso | 20242337 | B | D |
| Quispe Puma Usiel Suriel | 20243392 | B | B |
| Quispesayhua Hancco Joseph Brayan | 20242336 | B | B |
| Chirinos Rojas Kennedy | 20243387 | B | B |

## Estructura

```
NEXORA/
├── CMakeLists.txt        proyecto de Qt Creator (compila todo)
├── README.md
├── include/              declaraciones (.h)
│   ├── producto.h, producto_unitario.h, producto_perecible.h, ProductoFactory.h, Inventario.h   (Modelo)
│   ├── VistaPOS.h                                                                                (Vista)
│   └── ControladorPOS.h                                                                          (Controlador)
├── src/                  implementaciones (.cpp)
│   ├── main.cpp          arma Modelo, Vista y Controlador
│   └── VistaPOS.cpp
└── tests/
    └── test_modelo.cpp   pruebas del Modelo (sin Qt ni ventanas)
```

## Cómo compilar y ejecutar (Qt Creator)

Requisitos: **Qt 6** (también funciona con Qt 5), un compilador con **C++17** (MinGW o MSVC) y **CMake ≥ 3.16**
(vienen con el instalador de Qt).

1. Abrir Qt Creator → **Archivo → Abrir archivo o proyecto…** y elegir `CMakeLists.txt`.
2. Aceptar el kit sugerido (por ejemplo *Desktop Qt 6.x MinGW 64-bit*) y pulsar **Configurar proyecto**.
3. Pulsar el botón verde **Ejecutar** (Ctrl+R). Se abre la ventana *NEXORA - Punto de Venta*.

Por línea de comandos:

```bash
cmake -S . -B build
cmake --build build
./build/nexora            # en Windows: build\nexora.exe
```

## Cómo probar la aplicación

Hay dos productos de ejemplo cargados en `src/main.cpp`:

| Código | Producto | Tipo | Stock | Stock mínimo |
|---|---|---|---|---|
| P001 | Arroz 1kg | Unitario | 12 | 5 |
| P002 | Leche | Perecible (10 % de descuento) | 20 | 5 |

- Vender 5 de `P001` → *Venta registrada* (stock 7).
- Vender 2 más → stock 5 = mínimo → aparece la alerta **Reponer Arroz 1kg**.
- Vender 50 de `P001` → *Error: Stock insuficiente*.
- Código `YYY` → *Error: Producto no encontrado*. Código vacío → *Ingrese el codigo del producto.*

## Pruebas

Las reglas del Modelo se prueban sin abrir ventanas:

```bash
cmake --build build
ctest --test-dir build --output-on-failure      # o: ./build/test_modelo
```

## Diseño

| Capa | Clases | Responsabilidad |
|---|---|---|
| Modelo | `Producto`, `ProductoUnitario`, `ProductoPerecible`, `ProductoFactory`, `Inventario` | Datos y reglas de negocio. No usa `cout` ni Qt |
| Vista | `VistaPOS` | Solo widgets; emite la señal `solicitarVenta()` |
| Controlador | `ControladorPOS` | Recibe la señal, valida, llama a `Inventario::vender()` y muestra resultados y alertas |

- **Factory Method** (`ProductoFactory`): centraliza qué subclase de `Producto` se crea.
- **Observer** (`Producto::agregarObservador`, `Inventario`): el producto avisa al llegar al stock mínimo sin conocer la interfaz.
- **MVC con señales y slots de Qt**: separa reglas, pantalla y coordinación.

Informe técnico completo: `informe_tecnico.pdf`.
