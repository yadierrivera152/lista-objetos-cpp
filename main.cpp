// Actividad: Lista de objetos en C++
// Caso: laboratorio de informatica del Centro Educativo Los Sabios
// Autor: Yadier Rivera De Oleo

#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

class Computadora {
private:
    string codigo;
    string marca;
    int memoriaRAM;   // en GB
    bool disponible;  // true = libre, false = ocupado
    bool danada;      // true = con danos

public:
    // Todo equipo inicia disponible y sin danos
    Computadora(const string& codigo, const string& marca, int memoriaRAM)
        : codigo(codigo), marca(marca), memoriaRAM(1), disponible(true), danada(false) {
        if (!setMemoriaRAM(memoriaRAM)) {
            cout << "  Aviso: RAM invalida en el constructor, se asigno 1 GB por defecto.\n";
        }
    }

    // ----- Getters -----
    string getCodigo() const { return codigo; }
    string getMarca() const { return marca; }
    int getMemoriaRAM() const { return memoriaRAM; }
    bool isDisponible() const { return disponible; }
    bool isDanada() const { return danada; }

    // ----- Setters -----
    void setCodigo(const string& nuevoCodigo) { codigo = nuevoCodigo; }
    void setMarca(const string& nuevaMarca) { marca = nuevaMarca; }

    bool setMemoriaRAM(int nuevaRAM) {
        if (nuevaRAM <= 0) {
            return false;  // la RAM debe ser mayor que cero
        }
        memoriaRAM = nuevaRAM;
        return true;
    }

    // ----- Operaciones -----
    // Solo se asigna si esta disponible y sin danos
    bool asignar() {
        if (danada) {
            cout << "  No se puede asignar: el equipo " << codigo << " esta danado.\n";
            return false;
        }
        if (!disponible) {
            cout << "  No se puede asignar: el equipo " << codigo << " ya esta ocupado.\n";
            return false;
        }
        disponible = false;
        cout << "  Equipo " << codigo << " asignado correctamente.\n";
        return true;
    }

    // Solo se libera un equipo ocupado
    bool liberar() {
        if (disponible) {
            cout << "  No se puede liberar: el equipo " << codigo << " no esta ocupado.\n";
            return false;
        }
        disponible = true;
        cout << "  Equipo " << codigo << " liberado correctamente.\n";
        return true;
    }

    bool reportarDano() {
        if (danada) {
            cout << "  El equipo " << codigo << " ya estaba reportado como danado.\n";
            return false;
        }
        danada = true;
        cout << "  Dano reportado en el equipo " << codigo << ".\n";
        return true;
    }

    bool reparar() {
        if (!danada) {
            cout << "  No se puede reparar: el equipo " << codigo << " no esta danado.\n";
            return false;
        }
        danada = false;
        cout << "  Equipo " << codigo << " reparado correctamente.\n";
        return true;
    }

    void mostrarInformacion() const {
        cout << "  Codigo: " << codigo
            << " | Marca: " << marca
            << " | RAM: " << memoriaRAM << " GB"
            << " | Ocupacion: " << (disponible ? "Disponible" : "Ocupado")
            << " | Estado: " << (danada ? "Danado" : "Sin danos") << "\n";
    }
};

// ---------- Funciones auxiliares de entrada ----------

int leerEntero(const string& mensaje) {
    int valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return valor;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Entrada invalida. Escriba un numero entero.\n";
    }
}

string leerTexto(const string& mensaje) {
    string texto;
    while (true) {
        cout << mensaje;
        getline(cin, texto);
        if (!texto.empty()) {
            return texto;
        }
        cout << "  El campo no puede estar vacio.\n";
    }
}

bool codigoExiste(const vector<Computadora>& equipos, const string& codigo) {
    for (size_t i = 0; i < equipos.size(); i++) {
        if (equipos[i].getCodigo() == codigo) {
            return true;
        }
    }
    return false;
}

// ---------- Registro y menus ----------

void registrarEquipos(vector<Computadora>& equipos, int cantidad) {
    cout << "=== Registro de equipos (" << cantidad << ") ===\n";
    for (int i = 1; i <= cantidad; i++) {
        cout << "\nEquipo #" << i << "\n";

        string codigo;
        while (true) {
            codigo = leerTexto("  Codigo: ");
            if (!codigoExiste(equipos, codigo)) {
                break;
            }
            cout << "  Ese codigo ya esta registrado. Use otro.\n";
        }

        string marca = leerTexto("  Marca: ");

        int ram = leerEntero("  Memoria RAM (GB): ");
        while (ram <= 0) {
            cout << "  La RAM debe ser mayor que cero.\n";
            ram = leerEntero("  Memoria RAM (GB): ");
        }

        equipos.push_back(Computadora(codigo, marca, ram));
        cout << "  Equipo registrado.\n";
    }
}

void mostrarTodos(const vector<Computadora>& equipos) {
    cout << "\n=== Lista de equipos ===\n";
    for (size_t i = 0; i < equipos.size(); i++) {
        cout << (i + 1) << ")";
        equipos[i].mostrarInformacion();
    }
}

void operarEquipo(Computadora& equipo) {
    int opcion;
    do {
        cout << "\n--- Equipo seleccionado: " << equipo.getCodigo() << " (" << equipo.getMarca() << ") ---\n";
        cout << "1. Asignar\n";
        cout << "2. Liberar\n";
        cout << "3. Reportar dano\n";
        cout << "4. Reparar\n";
        cout << "5. Mostrar informacion\n";
        cout << "6. Volver al menu principal\n";
        opcion = leerEntero("Opcion: ");

        switch (opcion) {
        case 1: equipo.asignar(); break;
        case 2: equipo.liberar(); break;
        case 3: equipo.reportarDano(); break;
        case 4: equipo.reparar(); break;
        case 5: equipo.mostrarInformacion(); break;
        case 6: break;
        default: cout << "  Opcion no valida. Elija entre 1 y 6.\n";
        }
    } while (opcion != 6);
}

int main() {
    vector<Computadora> equipos;

    cout << "=== Laboratorio de Informatica - Centro Educativo Los Sabios ===\n\n";
    registrarEquipos(equipos, 3);

    int opcion;
    do {
        cout << "\n===== MENU PRINCIPAL =====\n";
        cout << "1. Elegir un equipo y operar\n";
        cout << "2. Mostrar todos los equipos\n";
        cout << "3. Salir\n";
        opcion = leerEntero("Opcion: ");

        switch (opcion) {
        case 1: {
            mostrarTodos(equipos);
            int num = leerEntero("Numero del equipo a elegir: ");
            if (num < 1 || num > static_cast<int>(equipos.size())) {
                cout << "  Equipo inexistente. Elija un numero entre 1 y " << equipos.size() << ".\n";
            }
            else {
                operarEquipo(equipos[num - 1]);
            }
            break;
        }
        case 2:
            mostrarTodos(equipos);
            break;
        case 3:
            cout << "\nSaliendo del programa. Hasta luego.\n";
            break;
        default:
            cout << "  Opcion no valida. Elija entre 1 y 3.\n";
        }
    } while (opcion != 3);

    return 0;
}
