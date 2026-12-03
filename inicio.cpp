#include <iostream>
#include <fstream>
#include <string>
using namespace std;
int main(){

ofstream archivo;
archivo.open("ejemplo.txt");
// o ofstream archivo("ejemplo.txt");

if (!archivo.is_open()) {
    cout << "Error al abrir el archivo." << endl;
    return 1;
}

 archivo << "Primera linea." << endl;
 archivo << "Segunda linea." << endl;
 archivo << 25 << endl;
 archivo.close();

/*o if (!archivo) {
    cout << "Error al abrir el archivo." << endl;
    return 1;
}
*/

// para cerrar el archivo
// archivo.close();

// se puede combinar como
// ofstream archivo("datos.txt", ios::out | ios::app);

// para lectura ifstream archivo2("ejemplo.txt");



    return 0;
}
