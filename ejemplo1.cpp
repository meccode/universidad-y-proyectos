#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main()
{
    ofstream archivo("a", ios::app);
    string nombre;

    if (!archivo)
    {
        cout << "Error al abrir el archivo." << endl;
        return 1;
    }

    cout << "REGISTRO DE NOMBRES" << endl;

    for (int i = 1; i <= 2; i++)
    {
        cout << "Ingrese el nombre " << i << ": ";
        getline(cin, nombre);

        archivo << nombre << endl;
    }

    archivo.close();

    cout << "Datos almacenados correctamente." << endl;

    return 0;
}
