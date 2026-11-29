#include <iostream>
#include <string>

using namespace std;

class Fecha {
private:
    int dia;
    int mes;
    int anio;

public:
    Fecha(int d, int m, int a) : dia(d), mes(m), anio(a) {}

    int getDia() const { return dia; }
    int getMes() const { return mes; }
    int getAnio() const { return anio; }

    string mostrarFecha() const {
        string dStr = (dia < 10 ? "0" : "") + to_string(dia);
        string mStr = (mes < 10 ? "0" : "") + to_string(mes);
        return dStr + "/" + mStr + "/" + to_string(anio);
    }
};

class Hora {
private:
    int hora;
    int minuto;

public:
    Hora(int h, int m) : hora(h), minuto(m) {}

    int getHora() const { return hora; }
    int getMinuto() const { return minuto; }

    string mostrarHora() const {
        string hStr = (hora < 10 ? "0" : "") + to_string(hora);
        string mStr = (minuto < 10 ? "0" : "") + to_string(minuto);
        return hStr + ":" + mStr;
    }
};

class Examen {
private:
    string asignatura;
    string ciclo;
    Fecha fecha;
    Hora hora;

public:
    Examen(string asig, string cic, Fecha f, Hora h)
        : asignatura(asig), ciclo(cic), fecha(f), hora(h) {}

    string getAsignatura() const { return asignatura; }
    string getCiclo() const { return ciclo; }
    Fecha getFecha() const { return fecha; }
    Hora getHora() const { return hora; }

    void mostrarExamen() const {
        cout << "=== DETALLE DEL EXAMEN ===" << endl;
        cout << "Asignatura : " << asignatura << endl;
        cout << "Ciclo      : " << ciclo << endl;
        cout << "Fecha      : " << fecha.mostrarFecha() << endl;
        cout << "Hora       : " << hora.mostrarHora() << endl;
    }
};

int main() {
    Fecha fechaParcial(15, 11, 2026);
    Hora horaParcial(8, 30);

    Examen examenPA("Programacion Avanzada", "II", fechaParcial, horaParcial);
    examenPA.mostrarExamen();

    return 0;
}