#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main()
{
    string nombreArchivo, linea;
    int contador = 0;
    char caracter;

    cout << "Ingrese el nombre del archivo: ";
    getline(cin, nombreArchivo);

    ifstream archivo(nombreArchivo);

    if (!archivo)
    {
        cout << "Error al abrir el archivo." << endl;
        return 1;
    }

    cout << "\nCONTENIDO DEL ARCHIVO\n";

    while (archivo.get(caracter))

    {
        contador++;
        cout << contador << ": " << caracter << endl;
    }

    archivo.close();

    cout << "\nTotal de caracteres: " << contador << endl;

    return 0;
}
