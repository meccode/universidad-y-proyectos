#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

int main() {
    ofstream archivo("clientes.txt", ios::app);
    if (!archivo) {
        cout << "Error al abrir el archivo." << endl;
        return 1;
    }

    cout << "REGISTRO DE CUENTAS BANCARIAS" << endl;

    archivo.close();
    return 0;
}
