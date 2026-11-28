#include <iostream>
#include <string>
#include <vector>
#include <limits>
using namespace std;

class Vehiculo {
protected:
    string identificador;
    string placa;
    string marca;
    bool disponible;

public:
    Vehiculo(string id, string pl, string mar, bool disp = true)
        : identificador(id), placa(pl), marca(mar), disponible(disp) {}

    virtual ~Vehiculo() {}

    string getIdentificador() const { return identificador; }
    string getPlaca() const { return placa; }
    string getMarca() const { return marca; }
    bool isDisponible() const { return disponible; }

    void setIdentificador(string id) { identificador = id; }
    void setPlaca(string pl) { placa = pl; }
    void setMarca(string mar) { marca = mar; }
    void setDisponible(bool disp) { disponible = disp; }

    bool consultarDisponibilidad() const {
        return disponible;
    }

    bool reservar() {
        if (!disponible) {
            return false;
        }
        disponible = false;
        return true;
    }

    bool cancelarReserva() {
        if (disponible) {
            return false;
        }
        disponible = true;
        return true;
    }

    virtual string getTipoCategoria() const = 0;
    virtual void mostrarDetalle() const {
        cout << "[" << identificador << "] Tipo: " << getTipoCategoria()
             << " | Marca: " << marca
             << " | Placa: " << placa
             << " | Estado: " << (disponible ? "Disponible" : "Reservado");
    }
};

class Terrestre : public Vehiculo {
protected:
    int ruedas;

public:
    Terrestre(string id, string pl, string mar, int r, bool disp = true)
        : Vehiculo(id, pl, mar, disp), ruedas(r) {}

    int getRuedas() const { return ruedas; }
    void setRuedas(int r) { ruedas = r; }
};

class Aereo : public Vehiculo {
protected:
    int motores;

public:
    Aereo(string id, string pl, string mar, int m, bool disp = true)
        : Vehiculo(id, pl, mar, disp), motores(m) {}

    int getMotores() const { return motores; }
    void setMotores(int m) { motores = m; }
};

class Maritimo : public Vehiculo {
protected:
    double esloraMetros;

public:
    Maritimo(string id, string pl, string mar, double eslora, bool disp = true)
        : Vehiculo(id, pl, mar, disp), esloraMetros(eslora) {}

    double getEsloraMetros() const { return esloraMetros; }
    void setEsloraMetros(double eslora) { esloraMetros = eslora; }
};

class Carro : public Terrestre {
private:
    int capacidadPasajeros;

public:
    Carro(string id, string pl, string mar, int r, int capPasajeros, bool disp = true)
        : Terrestre(id, pl, mar, r, disp), capacidadPasajeros(capPasajeros) {}

    int getCapacidadPasajeros() const { return capacidadPasajeros; }
    void setCapacidadPasajeros(int cap) { capacidadPasajeros = cap; }

    string getTipoCategoria() const override { return "Carro"; }

    void mostrarDetalle() const override {
        Vehiculo::mostrarDetalle();
        cout << " | Ruedas: " << ruedas << " | Pasajeros: " << capacidadPasajeros << endl;
    }
};

class Helicoptero : public Aereo {
private:
    int altitudMaxMetros;

public:
    Helicoptero(string id, string pl, string mar, int m, int altMax, bool disp = true)
        : Aereo(id, pl, mar, m, disp), altitudMaxMetros(altMax) {}

    int getAltitudMaxMetros() const { return altitudMaxMetros; }
    void setAltitudMaxMetros(int alt) { altitudMaxMetros = alt; }

    string getTipoCategoria() const override { return "Helicoptero"; }

    void mostrarDetalle() const override {
        Vehiculo::mostrarDetalle();
        cout << " | Motores: " << motores << " | Altitud max: " << altitudMaxMetros << " m" << endl;
    }
};

class Lancha : public Maritimo {
private:
    int capacidadTripulantes;

public:
    Lancha(string id, string pl, string mar, double eslora, int capTrip, bool disp = true)
        : Maritimo(id, pl, mar, eslora, disp), capacidadTripulantes(capTrip) {}

    int getCapacidadTripulantes() const { return capacidadTripulantes; }
    void setCapacidadTripulantes(int cap) { capacidadTripulantes = cap; }

    string getTipoCategoria() const override { return "Lancha"; }

    void mostrarDetalle() const override {
        Vehiculo::mostrarDetalle();
        cout << " | Eslora: " << esloraMetros << " m | Tripulantes: " << capacidadTripulantes << endl;
    }
};

class SistemaReservas {
private:
    const int MAX_CARROS = 10;
    const int MAX_HELICOPTEROS = 1;
    const int MAX_LANCHAS = 2;

    vector<Carro> carros;
    vector<Helicoptero> helicopteros;
    vector<Lancha> lanchas;

    Vehiculo* buscarPorId(const string& id) {
        for (auto& c : carros) {
            if (c.getIdentificador() == id) return &c;
        }
        for (auto& h : helicopteros) {
            if (h.getIdentificador() == id) return &h;
        }
        for (auto& l : lanchas) {
            if (l.getIdentificador() == id) return &l;
        }
        return nullptr;
    }

    bool existeId(const string& id) {
        return buscarPorId(id) != nullptr;
    }

    void limpiarBuffer() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

public:
    void registrarVehiculo() {
        int tipo;
        cout << "\nSeleccione tipo de vehiculo a registrar:\n";
        cout << "1. Carro (Max " << MAX_CARROS << ")\n";
        cout << "2. Helicoptero (Max " << MAX_HELICOPTEROS << ")\n";
        cout << "3. Lancha (Max " << MAX_LANCHAS << ")\n";
        cout << "Opcion: ";
        if (!(cin >> tipo)) {
            limpiarBuffer();
            cout << "Entrada invalida.\n";
            return;
        }

        if (tipo == 1 && static_cast<int>(carros.size()) >= MAX_CARROS) {
            cout << "Advertencia: Se alcanzo el limite maximo de " << MAX_CARROS << " carros.\n";
            return;
        }
        if (tipo == 2 && static_cast<int>(helicopteros.size()) >= MAX_HELICOPTEROS) {
            cout << "Advertencia: Se alcanzo el limite maximo de " << MAX_HELICOPTEROS << " helicoptero.\n";
            return;
        }
        if (tipo == 3 && static_cast<int>(lanchas.size()) >= MAX_LANCHAS) {
            cout << "Advertencia: Se alcanzo el limite maximo de " << MAX_LANCHAS << " lanchas.\n";
            return;
        }
        if (tipo < 1 || tipo > 3) {
            cout << "Tipo de vehiculo no valido.\n";
            return;
        }

        string id, placa, marca;
        cout << "Ingrese identificador: ";
        cin >> id;
        if (existeId(id)) {
            cout << "Advertencia: Ya existe un vehiculo con el identificador '" << id << "'.\n";
            return;
        }
        cout << "Ingrese placa: ";
        cin >> placa;
        cout << "Ingrese marca: ";
        cin >> ws;
        getline(cin, marca);

        if (tipo == 1) {
            int ruedas, pasajeros;
            cout << "Ingrese numero de ruedas: ";
            cin >> ruedas;
            cout << "Ingrese capacidad de pasajeros: ";
            cin >> pasajeros;
            carros.emplace_back(id, placa, marca, ruedas, pasajeros, true);
            cout << "Carro registrado exitosamente (" << carros.size() << "/" << MAX_CARROS << ").\n";
        } else if (tipo == 2) {
            int motores, altitud;
            cout << "Ingrese numero de motores: ";
            cin >> motores;
            cout << "Ingrese altitud maxima (m): ";
            cin >> altitud;
            helicopteros.emplace_back(id, placa, marca, motores, altitud, true);
            cout << "Helicoptero registrado exitosamente (" << helicopteros.size() << "/" << MAX_HELICOPTEROS << ").\n";
        } else if (tipo == 3) {
            double eslora;
            int tripulantes;
            cout << "Ingrese eslora (m): ";
            cin >> eslora;
            cout << "Ingrese capacidad de tripulantes: ";
            cin >> tripulantes;
            lanchas.emplace_back(id, placa, marca, eslora, tripulantes, true);
            cout << "Lancha registrada exitosamente (" << lanchas.size() << "/" << MAX_LANCHAS << ").\n";
        }
    }

    void listarDisponibles() const {
        int contador = 0;
        cout << "\n--- VEHICULOS DISPONIBLES ---\n";
        for (const auto& c : carros) {
            if (c.consultarDisponibilidad()) {
                c.mostrarDetalle();
                contador++;
            }
        }
        for (const auto& h : helicopteros) {
            if (h.consultarDisponibilidad()) {
                h.mostrarDetalle();
                contador++;
            }
        }
        for (const auto& l : lanchas) {
            if (l.consultarDisponibilidad()) {
                l.mostrarDetalle();
                contador++;
            }
        }
        if (contador == 0) {
            cout << "No hay vehiculos disponibles en este momento.\n";
        }
    }

    void consultarTerrestres() const {
        int disponibles = 0;
        cout << "\n--- VEHICULOS TERRESTRES DISPONIBLES (CARROS) ---\n";
        for (const auto& c : carros) {
            if (c.consultarDisponibilidad()) {
                c.mostrarDetalle();
                disponibles++;
            }
        }
        if (disponibles == 0) {
            cout << "No hay vehiculos terrestres disponibles (todos estan reservados o no registrados).\n";
        }
    }

    void reservarVehiculo() {
        string id;
        cout << "\nIngrese el identificador del vehiculo a reservar: ";
        cin >> id;

        Vehiculo* v = buscarPorId(id);
        if (v == nullptr) {
            cout << "Advertencia: No existe ningun vehiculo con el identificador '" << id << "'.\n";
            return;
        }
        if (!v->consultarDisponibilidad()) {
            cout << "Advertencia: El vehiculo '" << id << "' ya se encuentra reservado/ocupado.\n";
            return;
        }
        if (v->reservar()) {
            cout << "Reserva confirmada para el vehiculo '" << id << "'.\n";
        }
    }

    void cancelarReservaVehiculo() {
        string id;
        cout << "\nIngrese el identificador del vehiculo para cancelar reserva: ";
        cin >> id;

        Vehiculo* v = buscarPorId(id);
        if (v == nullptr) {
            cout << "Advertencia: No existe ningun vehiculo con el identificador '" << id << "'.\n";
            return;
        }
        if (v->cancelarReserva()) {
            cout << "Reserva cancelada. El vehiculo '" << id << "' ahora esta disponible.\n";
        } else {
            cout << "Aviso: El vehiculo '" << id << "' ya se encontraba disponible.\n";
        }
    }

    void mostrarEstadoFlota() const {
        int cDisp = 0, hDisp = 0, lDisp = 0;
        for (const auto& c : carros) if (c.consultarDisponibilidad()) cDisp++;
        for (const auto& h : helicopteros) if (h.consultarDisponibilidad()) hDisp++;
        for (const auto& l : lanchas) if (l.consultarDisponibilidad()) lDisp++;

        int cRes = static_cast<int>(carros.size()) - cDisp;
        int hRes = static_cast<int>(helicopteros.size()) - hDisp;
        int lRes = static_cast<int>(lanchas.size()) - lDisp;

        cout << "\n--- ESTADO DE LA FLOTA ---\n";
        cout << "Carros      | Registrados: " << carros.size() << "/" << MAX_CARROS
             << " | Disponibles: " << cDisp << " | Reservados: " << cRes << endl;
        cout << "Helicopteros| Registrados: " << helicopteros.size() << "/" << MAX_HELICOPTEROS
             << " | Disponibles: " << hDisp << " | Reservados: " << hRes << endl;
        cout << "Lanchas     | Registrados: " << lanchas.size() << "/" << MAX_LANCHAS
             << " | Disponibles: " << lDisp << " | Reservados: " << lRes << endl;
        cout << "Total registrados: " << (carros.size() + helicopteros.size() + lanchas.size())
             << "/" << (MAX_CARROS + MAX_HELICOPTEROS + MAX_LANCHAS) << endl;
    }
};

int main() {
    SistemaReservas sistema;
    int opcion = 0;

    do {
        cout << "\nTRANSPORTE TURISTICO\n";
        cout << "SISTEMA DE RESERVAS\n";
        cout << "1. Registrar vehiculos\n";
        cout << "2. Listar vehiculos disponibles\n";
        cout << "3. Consultar vehiculos terrestres\n";
        cout << "4. Reservar un vehiculo\n";
        cout << "5. Cancelar una reserva\n";
        cout << "6. Mostrar estado de la flota\n";
        cout << "7. Salir\n";
        cout << "Seleccione una opcion: ";

        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Opcion invalida. Intente nuevamente.\n";
            continue;
        }

        switch (opcion) {
            case 1: sistema.registrarVehiculo(); break;
            case 2: sistema.listarDisponibles(); break;
            case 3: sistema.consultarTerrestres(); break;
            case 4: sistema.reservarVehiculo(); break;
            case 5: sistema.cancelarReservaVehiculo(); break;
            case 6: sistema.mostrarEstadoFlota(); break;
            case 7: cout << "Saliendo del sistema...\n"; break;
            default: cout << "Opcion no reconocida.\n"; break;
        }
    } while (opcion != 7);

    return 0;
}