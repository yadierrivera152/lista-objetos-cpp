# Lista de objetos en C++ — Laboratorio de informática

**Asignatura:** Introducción a la programación (Lógica de programación) · **Modalidad:** individual
**Estudiante:** Yadier Rivera De Oleo · Matrícula 2026-0109 · UCE

## Descripción del caso

El laboratorio de informática del Centro Educativo Los Sabios controla sus computadoras en un cuaderno y a veces asigna equipos que están ocupados o dañados. Este programa de consola resuelve ese problema con una clase `Computadora` que permite registrar los equipos y controlar su uso.

## Estructura de la clase `Computadora`

| Elemento | Detalle |
|---|---|
| Atributos privados | `codigo`, `marca`, `memoriaRAM`, `disponible`, `danada` |
| Constructor | Recibe código, marca y RAM. El equipo inicia **disponible** y **sin daños** |
| `get` / `set` | Acceso controlado; `setMemoriaRAM` rechaza valores menores o iguales a cero |
| `asignar()` | Solo si el equipo está disponible y sin daños |
| `liberar()` | Solo si el equipo está ocupado |
| `reportarDano()` | Marca el equipo como dañado |
| `reparar()` | Solo si el equipo está dañado |
| `mostrarInformacion()` | Imprime todos los datos del equipo |

Se cumplen las restricciones: sin herencia ni polimorfismo, sin atributos públicos, sin variables globales y sin `goto`.

## Datos de entrada

- Para **cada uno de los 3 equipos** que se registran al iniciar: código (texto, no repetido), marca (texto) y memoria RAM en GB (entero mayor que cero).
- Durante el uso: opciones numéricas del menú y el número del equipo a elegir.

## Proceso

1. Se crea un `vector<Computadora>` y se agregan los equipos con `push_back()` tras leer sus datos por teclado.
2. El menú principal permite elegir un equipo, mostrar todos o salir.
3. Al elegir un equipo se abre un submenú con las operaciones (asignar, liberar, reportar daño, reparar, mostrar información).
4. Cada operación valida el estado del equipo antes de cambiarlo y, si no se puede realizar, muestra un mensaje claro.

## Salida

- Lista de equipos con código, marca, RAM, ocupación y estado.
- Confirmaciones (`Equipo PC-01 asignado correctamente.`) o mensajes de error (`No se puede asignar: el equipo PC-01 ya esta ocupado.`).

## Cómo compilar y ejecutar

```bash
g++ -std=c++11 -Wall -Wextra -o main main.cpp
./main
```

## Capturas de pantalla

**1. Registro de equipos y lista**

![Registro y lista](capturas/captura1_registro_y_lista.png)

**2. Operaciones y mensajes de error**

![Operaciones y mensajes](capturas/captura2_operaciones_y_mensajes.png)
