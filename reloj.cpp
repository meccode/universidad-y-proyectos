#include <iomanip>
#include <iostream>

using namespace std;

class Reloj {
private:
    int horas, minutos, segundos;
    int bateria;

    bool horaValida(int h, int m, int s) const {
        return (h >= 0 && h <= 23) &&
               (m >= 0 && m <= 59) &&
               (s >= 0 && s <= 59);
    }

public:
    Reloj(int h, int m, int s, int b) {
        if (horaValida(h, m, s) && b >= 0 && b <= 100) {
            horas = h;
            minutos = m;
            segundos = s;
            bateria = b;
        } else {
            horas = 0;
            minutos = 0;
            segundos = 0;
            bateria = 0;
        }
    }

    bool ajustarHora(int h, int m, int s) {
        if (!horaValida(h, m, s)) {
            return false;
        }
        horas = h;
        minutos = m;
        segundos = s;
        return true;
    }

    int getHoras() {
        return horas;
    }

    int getMinutos() {
        return minutos;
    }

    int getSegundos() {
        return segundos;
    }

    int getBateria() {
        return bateria;
    }

    void tic_tac() {
        if (bateria <= 0) {
            return;
        }

        segundos++;
        if (segundos >= 60) {
            segundos = 0;
            minutos++;
            if (minutos >= 60) {
                minutos = 0;
                horas = (horas + 1) % 24;
            }
        }
        bateria--;
    }

    void avanza(int h, int m, int s) {
        if (h < 0 || m < 0 || s < 0) {
            return;
        }

        long long totalSegundos = static_cast<long long>(horas) * 3600LL +
                                minutos * 60LL +
                                segundos +
                                static_cast<long long>(h) * 3600LL +
                                static_cast<long long>(m) * 60LL +
                                static_cast<long long>(s);

        const long long SEGUNDOS_DIA = 86400LL;
        totalSegundos %= SEGUNDOS_DIA;

        horas = static_cast<int>(totalSegundos / 3600LL);
        totalSegundos %= 3600LL;
        minutos = static_cast<int>(totalSegundos / 60LL);
        segundos = static_cast<int>(totalSegundos % 60LL);
    }

    void atrasa(int h, int m, int s) {
        if (h < 0 || m < 0 || s < 0) {
            return;
        }

        long long totalSegundos = static_cast<long long>(horas) * 3600LL +
                                minutos * 60LL +
                                segundos -
                                (static_cast<long long>(h) * 3600LL +
                                 static_cast<long long>(m) * 60LL +
                                 static_cast<long long>(s));

        const long long SEGUNDOS_DIA = 86400LL;
        totalSegundos %= SEGUNDOS_DIA;
        if (totalSegundos < 0) {
            totalSegundos += SEGUNDOS_DIA;
        }

        horas = static_cast<int>(totalSegundos / 3600LL);
        totalSegundos %= 3600LL;
        minutos = static_cast<int>(totalSegundos / 60LL);
        segundos = static_cast<int>(totalSegundos % 60LL);
    }

    bool estaParado() {
        return bateria == 0;
    }

    void recargaBateria(int b) {
        if (b <= 0) {
            return;
        }
        if (bateria + b > 100) {
            return;
        }
        bateria += b;
    }

    void horaFormato12h() {
        string periodo = (horas >= 12) ? "PM" : "AM";
        int h12 = horas % 12;
        if (h12 == 0) {
            h12 = 12;
        }

        cout << setfill('0') << setw(2) << h12 << ":"
             << setfill('0') << setw(2) << minutos << ":"
             << setfill('0') << setw(2) << segundos << " "
             << periodo << endl;
    }

    void horaFormato24h() {
        cout << setfill('0') << setw(2) << horas << ":"
             << setfill('0') << setw(2) << minutos << ":"
             << setfill('0') << setw(2) << segundos << endl;
    }
};

int main() {
    int hIni, mIni, sIni, bIni;
    cout << "Ingrese hora inicial (h m s): ";
    cin >> hIni >> mIni >> sIni;
    cout << "Ingrese bateria inicial (0-100): ";
    cin >> bIni;

    Reloj reloj(hIni, mIni, sIni, bIni);

    int opcion;
    do {
        cout << "\n--- MENU RELOJ DIGITAL ---\n";
        cout << "1. Consultar hora (12h o 24h)\n";
        cout << "2. Ajustar hora\n";
        cout << "3. Avanzar un segundo (tic_tac)\n";
        cout << "4. Adelantar o atrasar manualmente la hora\n";
        cout << "5. Recargar bateria\n";
        cout << "6. Consultar nivel de bateria\n";
        cout << "7. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: {
                int formato;
                cout << "Formato (1 = 12 horas, 2 = 24 horas): ";
                cin >> formato;
                if (formato == 1) {
                    reloj.horaFormato12h();
                } else if (formato == 2) {
                    reloj.horaFormato24h();
                } else {
                    cout << "Formato invalido.\n";
                }
                break;
            }
            case 2: {
                int h, m, s;
                cout << "Nueva hora (h m s): ";
                cin >> h >> m >> s;
                if (reloj.ajustarHora(h, m, s)) {
                    cout << "Hora ajustada correctamente.\n";
                } else {
                    cout << "Valores fuera de rango. Hora no modificada.\n";
                }
                break;
            }
            case 3: {
                reloj.tic_tac();
                if (reloj.estaParado()) {
                    cout << "Reloj sin bateria (0%). No avanzo.\n";
                } else {
                    cout << "Avanzo 1 segundo. Bateria actual: " << reloj.getBateria() << "%\n";
                }
                break;
            }
            case 4: {
                int dir, h, m, s;
                cout << "1 = Adelantar, 2 = Atrasar: ";
                cin >> dir;
                cout << "Cantidad a mover (h m s): ";
                cin >> h >> m >> s;
                if (dir == 1) {
                    reloj.avanza(h, m, s);
                    cout << "Hora adelantada.\n";
                } else if (dir == 2) {
                    reloj.atrasa(h, m, s);
                    cout << "Hora atrasada.\n";
                } else {
                    cout << "Direccion invalida.\n";
                }
                break;
            }
            case 5: {
                int recarga;
                cout << "Cantidad a recargar: ";
                cin >> recarga;
                int antes = reloj.getBateria();
                reloj.recargaBateria(recarga);
                if (reloj.getBateria() == antes) {
                    cout << "Recarga rechazada (valor no valido o supera capacidad maxima de 100).\n";
                } else {
                    cout << "Bateria recargada. Nivel actual: " << reloj.getBateria() << "%\n";
                }
                break;
            }
            case 6: {
                cout << "Nivel de bateria: " << reloj.getBateria() << "%";
                if (reloj.estaParado()) {
                    cout << " (Reloj detenido)";
                }
                cout << endl;
                break;
            }
            case 7:
                cout << "Saliendo del programa...\n";
                break;
            default:
                cout << "Opcion no valida.\n";
        }
    } while (opcion != 7);

    return 0;
}