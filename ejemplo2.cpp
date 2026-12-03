#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main()
{
    string nombreArchivo, linea;
    int contador = 0;

    cout << "Ingrese el nombre del archivo: ";
    getline(cin, nombreArchivo);

    ifstream archivo(nombreArchivo);

    if (!archivo)
    {
        cout << "Error al abrir el archivo." << endl;
        return 1;
    }

    cout << "\nCONTENIDO DEL ARCHIVO\n";

    while (archivo >> linea)

    {
        contador++;
        cout << contador << ": " << linea << endl;
    }

    archivo.close();

    cout << "\nTotal de lineas: " << contador << endl;

    return 0;
}
