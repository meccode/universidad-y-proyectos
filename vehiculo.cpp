#include <iostream>
#include <string>
using namespace std;

class Vehiculo {
protected:
    string numeroPlaca;
    string color;
    string marca;
    double velocimetro;

public:
    Vehiculo(string placa, string col, string mar, double vel = 0.0)
        : numeroPlaca(placa), color(col), marca(mar), velocimetro(vel) {}

    void mostrarDatos() const {
        cout << "Placa: " << numeroPlaca
             << " | Marca: " << marca
             << " | Color: " << color
             << " | Velocidad: " << velocimetro << " km/h";
    }

    void cambiarVelocidad(double nuevaVelocidad) {
        if (nuevaVelocidad < 0) {
            velocimetro = 0.0;
        } else {
            velocimetro = nuevaVelocidad;
        }
    }
};

class Automovil : public Vehiculo {
private:
    int cantidadPuertas;
    int cantidadPasajeros;

public:
    Automovil(string placa, string col, string mar, double vel, int puertas, int pasajeros)
        : Vehiculo(placa, col, mar, vel), cantidadPuertas(puertas), cantidadPasajeros(pasajeros) {}

    void mostrarAutomovil() const {
        mostrarDatos();
        cout << " | Puertas: " << cantidadPuertas
             << " | Pasajeros: " << cantidadPasajeros << endl;
    }

    void subirPasajeros(int cantidad) {
        if (cantidad > 0) {
            cantidadPasajeros += cantidad;
        }
    }

    void bajarPasajeros(int cantidad) {
        if (cantidad > 0) {
            cantidadPasajeros -= cantidad;
            if (cantidadPasajeros < 0) {
                cantidadPasajeros = 0;
            }
        }
    }
};

class Camion : public Vehiculo {
private:
    double carga; // en toneladas

public:
    Camion(string placa, string col, string mar, double vel, double cargaInicial)
        : Vehiculo(placa, col, mar, vel), carga(cargaInicial) {}

    void mostrarCamion() const {
        mostrarDatos();
        cout << " | Carga: " << carga << " t" << endl;
    }

    void cambiarCarga(double nuevaCarga) {
        if (nuevaCarga < 0) {
            carga = 0.0;
        } else {
            carga = nuevaCarga;
        }
    }
};

int main() {
    Automovil auto1("ABC-123", "Rojo", "Toyota", 60.0, 4, 2);
    Camion camion1("XYZ-789", "Blanco", "Volvo", 50.0, 12.5);

    cout << "=== DATOS INICIALES ===" << endl;
    auto1.mostrarAutomovil();
    camion1.mostrarCamion();

    auto1.cambiarVelocidad(85.0);
    auto1.subirPasajeros(2);
    auto1.bajarPasajeros(1);

    camion1.cambiarVelocidad(65.0);
    camion1.cambiarCarga(15.0);

    cout << "\n=== DATOS ACTUALIZADOS ===" << endl;
    auto1.mostrarAutomovil();
    camion1.mostrarCamion();

    return 0;
}