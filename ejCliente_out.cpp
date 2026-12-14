#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

int main() {
    string cuenta, nombres, apellidos;
    double saldo;
    int n;

    ofstream archivo("clientes.txt", ios::app);
    if (!archivo) {
        cout << "Error al abrir el archivo." << endl;
        return 1;
    }

    cout << "REGISTRO DE CUENTAS BANCARIAS" << endl;
    cout << "Numero de clientes: ";
    cin >> n;

    for (int i = 1; i <= n; i++) {
        cout << "\nCliente " << i << endl;
        cout << "Numero de cuenta: ";
        cin >> cuenta;

        cout << "Nombres: ";
        getline(cin >> ws, nombres);

        cout << "Apellidos: ";
        getline(cin, apellidos);

        cout << "Saldo inicial: S/ ";
        cin >> saldo;

        archivo << cuenta << endl;
        archivo << nombres << endl;
        archivo << apellidos << endl;
        archivo << fixed << setprecision(2) << saldo << endl;
    }

    archivo.close();
    cout << "\nRegistros almacenados correctamente." << endl;
    return 0;
}
