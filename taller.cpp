#include <iostream>
#include <string>

using namespace std;

class Cliente {
private:
    string nombre;
    string direccion;
    string telefono;

public:
    Cliente(string nom, string dir, string tel)
        : nombre(nom), direccion(dir), telefono(tel) {}

    string getNombre() const { return nombre; }
    string getDireccion() const { return direccion; }
    string getTelefono() const { return telefono; }

    void mostrarCliente() const {
        cout << "Cliente   : " << nombre << endl;
        cout << "Direccion : " << direccion << endl;
        cout << "Telefono  : " << telefono << endl;
    }
};

class Auto {
private:
    string marca;
    string modelo;
    string color;
    string placa;

public:
    Auto(string mar, string mod, string col, string pla)
        : marca(mar), modelo(mod), color(col), placa(pla) {}

    string getMarca() const { return marca; }
    string getModelo() const { return modelo; }
    string getColor() const { return color; }
    string getPlaca() const { return placa; }

    void mostrarAuto() const {
        cout << "Auto      : " << marca << " " << modelo
             << " | Color: " << color
             << " | Placa: " << placa << endl;
    }
};

class OrdenTrabajo {
private:
    int idOrden;
    Cliente cliente;
    Auto vehiculo;
    string diagnostico;

public:
    OrdenTrabajo(int id, const Cliente& cli, const Auto& aut, string diag = "Revision general")
        : idOrden(id), cliente(cli), vehiculo(aut), diagnostico(diag) {}

    int getIdOrden() const { return idOrden; }

    void mostrarOrden() const {
        cout << "==========================================" << endl;
        cout << "ORDEN DE TRABAJO Nro: " << idOrden << endl;
        cout << "==========================================" << endl;
        cliente.mostrarCliente();
        vehiculo.mostrarAuto();
        cout << "Motivo    : " << diagnostico << endl;
        cout << "==========================================" << endl;
    }
};

int main() {
    Cliente cliente1("Carlos Mendoza", "Av. Bolognesi 450, Tacna", "952987654");
    Auto auto1("Toyota", "Corolla", "Plateado", "Z4B-319");

    OrdenTrabajo orden1(1002, cliente1, auto1, "Cambio de pastillas de freno y alineamiento");
    orden1.mostrarOrden();

    return 0;
}