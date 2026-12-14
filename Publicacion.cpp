#include <iostream>
#include <string>

using namespace std;

const int MAX_PUBLICACIONES = 100;
const int MAX_ARTICULOS_REVISTA = 50;

// Clase abstracta base Publicacion
class Publicacion {
protected:
    string titulo;
    int anio;

public:
    Publicacion(string t = "", int a = 0) : titulo(t), anio(a) {}
    virtual ~Publicacion() {}

    string getTitulo() const { return titulo; }
    int getAnio() const { return anio; }

    virtual void mostrarDatos() const = 0;
    virtual void mostrarAPA() const = 0;
};

// Clase derivada Libro
class Libro : public Publicacion {
private:
    string autor;
    string editorial;
    string isbn;

public:
    Libro(string t = "", int a = 0, string au = "", string ed = "", string is = "")
        : Publicacion(t, a), autor(au), editorial(ed), isbn(is) {}

    void mostrarDatos() const override {
        cout << "[LIBRO]" << endl;
        cout << "Titulo: " << titulo << endl;
        cout << "Anio: " << anio << endl;
        cout << "Autor: " << autor << endl;
        cout << "Editorial: " << editorial << endl;
        cout << "ISBN: " << isbn << endl;
    }

    void mostrarAPA() const override {
        cout << autor << " (" << anio << "). " << titulo << ". " << editorial << "." << endl;
    }
};

// Clase derivada Articulo
class Articulo : public Publicacion {
private:
    string autor;
    int pagInicio;
    int pagFin;
    string doi;
    string nombreRevista;
    string volumenRevista;
    string numeroRevista;

public:
    Articulo(string t = "", int a = 0, string au = "", int pIni = 0, int pFin = 0,
             string d = "", string rev = "", string vol = "", string num = "")
        : Publicacion(t, a), autor(au), pagInicio(pIni), pagFin(pFin), doi(d),
          nombreRevista(rev), volumenRevista(vol), numeroRevista(num) {}

    string getAutor() const { return autor; }
    int getPagInicio() const { return pagInicio; }
    int getPagFin() const { return pagFin; }
    string getDOI() const { return doi; }

    void mostrarDatos() const override {
        cout << "[ARTICULO]" << endl;
        cout << "Titulo: " << titulo << endl;
        cout << "Anio: " << anio << endl;
        cout << "Autor: " << autor << endl;
        cout << "Paginas: " << pagInicio << "-" << pagFin << endl;
        cout << "DOI: " << doi << endl;
        if (!nombreRevista.empty()) {
            cout << "Revista asociada: " << nombreRevista << endl;
        }
    }

    void mostrarAPA() const override {
        cout << autor << " (" << anio << "). " << titulo << ". ";
        if (!nombreRevista.empty()) {
            cout << nombreRevista;
            if (!volumenRevista.empty()) {
                cout << ", " << volumenRevista;
                if (!numeroRevista.empty()) {
                    cout << "(" << numeroRevista << ")";
                }
            }
            if (pagInicio > 0 && pagFin > 0) {
                cout << ", " << pagInicio << "-" << pagFin;
            }
            cout << ".";
        }
        if (!doi.empty()) {
            cout << " https://doi.org/" << doi;
        }
        cout << endl;
    }
};

// Clase derivada Revista con agregacion de Articulos (0..*)
class Revista : public Publicacion {
private:
    string issn;
    string volumen;
    string numero;
    Articulo *articulos[MAX_ARTICULOS_REVISTA];
    int cantidadArticulos;

public:
    Revista(string t = "", int a = 0, string is = "", string vol = "", string num = "")
        : Publicacion(t, a), issn(is), volumen(vol), numero(num), cantidadArticulos(0) {
        for (int i = 0; i < MAX_ARTICULOS_REVISTA; i++) {
            articulos[i] = nullptr;
        }
    }

    string getVolumen() const { return volumen; }
    string getNumero() const { return numero; }
    int getCantidadArticulos() const { return cantidadArticulos; }

    bool agregarArticulo(Articulo *art) {
        if (cantidadArticulos >= MAX_ARTICULOS_REVISTA || art == nullptr) {
            return false;
        }
        articulos[cantidadArticulos++] = art;
        return true;
    }

    void listarArticulos() const {
        cout << "=== Articulos de la revista: " << titulo << " ===" << endl;
        if (cantidadArticulos == 0) {
            cout << "No hay articulos registrados en esta revista." << endl;
            return;
        }
        for (int i = 0; i < cantidadArticulos; i++) {
            cout << (i + 1) << ". ";
            articulos[i]->mostrarDatos();
        }
    }

    void mostrarDatos() const override {
        cout << "[REVISTA]" << endl;
        cout << "Titulo: " << titulo << endl;
        cout << "Anio: " << anio << endl;
        cout << "ISSN: " << issn << endl;
        cout << "Volumen: " << volumen << endl;
        cout << "Numero: " << numero << endl;
        cout << "Articulos asociados: " << cantidadArticulos << endl;
    }

    void mostrarAPA() const override {
        cout << titulo << " (" << anio << "). ";
        if (!volumen.empty()) {
            cout << "Vol. " << volumen;
            if (!numero.empty()) {
                cout << ", Num. " << numero;
            }
            cout << ". ";
        }
        cout << "ISSN: " << issn << "." << endl;
    }
};

void limpiarBuffer() {
    cin.clear();
    cin.ignore(10000, '\n');
}

int main() {
    Publicacion *publicaciones[MAX_PUBLICACIONES];
    Revista *revistas[MAX_PUBLICACIONES];
    int totalPublicaciones = 0;
    int totalRevistas = 0;

    int opcion;
    do {
        cout << "\n==== GESTION DE PUBLICACIONES =========" << endl;
        cout << "1. Registrar libro" << endl;
        cout << "2. Registrar revista" << endl;
        cout << "3. Registrar articulo" << endl;
        cout << "4. Listar todas las publicaciones" << endl;
        cout << "5. Mostrar los datos de una publicacion" << endl;
        cout << "6. Mostrar referencia bibliografica APA" << endl;
        cout << "7. Listar los articulos de una revista" << endl;
        cout << "0. Salir" << endl;
        cout << "Seleccione una opcion: ";

        if (!(cin >> opcion)) {
            limpiarBuffer();
            cout << "Entrada invalida." << endl;
            continue;
        }
        limpiarBuffer();

        switch (opcion) {
            case 1: {
                if (totalPublicaciones >= MAX_PUBLICACIONES) {
                    cout << "Capacidad maxima alcanzada." << endl;
                    break;
                }
                string titulo, autor, editorial, isbn;
                int anio;
                cout << "Titulo: ";
                getline(cin, titulo);
                cout << "Anio de publicacion: ";
                cin >> anio;
                limpiarBuffer();
                cout << "Autor (ej. Joyanes Aguilar, L.): ";
                getline(cin, autor);
                cout << "Editorial: ";
                getline(cin, editorial);
                cout << "ISBN: ";
                getline(cin, isbn);

                Libro *nuevoLibro = new Libro(titulo, anio, autor, editorial, isbn);
                publicaciones[totalPublicaciones++] = nuevoLibro;
                cout << "Libro registrado correctamente." << endl;
                break;
            }
            case 2: {
                if (totalPublicaciones >= MAX_PUBLICACIONES) {
                    cout << "Capacidad maxima alcanzada." << endl;
                    break;
                }
                string titulo, issn, volumen, numero;
                int anio;
                cout << "Titulo de la revista: ";
                getline(cin, titulo);
                cout << "Anio de publicacion: ";
                cin >> anio;
                limpiarBuffer();
                cout << "ISSN: ";
                getline(cin, issn);
                cout << "Volumen: ";
                getline(cin, volumen);
                cout << "Numero: ";
                getline(cin, numero);

                Revista *nuevaRevista = new Revista(titulo, anio, issn, volumen, numero);
                publicaciones[totalPublicaciones++] = nuevaRevista;
                revistas[totalRevistas++] = nuevaRevista;
                cout << "Revista registrada correctamente." << endl;
                break;
            }
            case 3: {
                if (totalPublicaciones >= MAX_PUBLICACIONES) {
                    cout << "Capacidad maxima alcanzada." << endl;
                    break;
                }
                string titulo, autor, doi, nombreRev = "", volRev = "", numRev = "";
                int anio, pagIni, pagFin;

                cout << "Titulo del articulo: ";
                getline(cin, titulo);
                cout << "Anio de publicacion: ";
                cin >> anio;
                limpiarBuffer();
                cout << "Autor (ej. Perez, J.): ";
                getline(cin, autor);
                cout << "Pagina inicial: ";
                cin >> pagIni;
                cout << "Pagina final: ";
                cin >> pagFin;
                limpiarBuffer();
                cout << "DOI: ";
                getline(cin, doi);

                Revista *revistaSeleccionada = nullptr;
                if (totalRevistas > 0) {
                    cout << "\nSeleccione la revista a la que pertenece (0 para ninguna):" << endl;
                    for (int i = 0; i < totalRevistas; i++) {
                        cout << (i + 1) << ". " << revistas[i]->getTitulo()
                             << " (" << revistas[i]->getAnio() << ")" << endl;
                    }
                    int idxRev;
                    cout << "Opcion: ";
                    cin >> idxRev;
                    limpiarBuffer();
                    if (idxRev >= 1 && idxRev <= totalRevistas) {
                        revistaSeleccionada = revistas[idxRev - 1];
                        nombreRev = revistaSeleccionada->getTitulo();
                        volRev = revistaSeleccionada->getVolumen();
                        numRev = revistaSeleccionada->getNumero();
                    }
                } else {
                    cout << "No hay revistas registradas aun; el articulo se registrara sin asociar." << endl;
                }

                Articulo *nuevoArt = new Articulo(titulo, anio, autor, pagIni, pagFin,
                                                  doi, nombreRev, volRev, numRev);
                publicaciones[totalPublicaciones++] = nuevoArt;

                if (revistaSeleccionada != nullptr) {
                    if (revistaSeleccionada->agregarArticulo(nuevoArt)) {
                        cout << "Articulo registrado y asociado a '" << nombreRev << "'." << endl;
                    } else {
                        cout << "Articulo registrado, pero la revista alcanzo su limite de articulos." << endl;
                    }
                } else {
                    cout << "Articulo registrado correctamente." << endl;
                }
                break;
            }
            case 4: {
                if (totalPublicaciones == 0) {
                    cout << "No hay publicaciones registradas." << endl;
                    break;
                }
                for (int i = 0; i < totalPublicaciones; i++) {
                    cout << "\n--- Publicacion #" << (i + 1) << " ---" << endl;
                    publicaciones[i]->mostrarDatos();
                }
                break;
            }
            case 5: {
                if (totalPublicaciones == 0) {
                    cout << "No hay publicaciones registradas." << endl;
                    break;
                }
                for (int i = 0; i < totalPublicaciones; i++) {
                    cout << (i + 1) << ". " << publicaciones[i]->getTitulo() << endl;
                }
                int idx;
                cout << "Seleccione el numero de publicacion: ";
                cin >> idx;
                limpiarBuffer();
                if (idx >= 1 && idx <= totalPublicaciones) {
                    publicaciones[idx - 1]->mostrarDatos();
                } else {
                    cout << "Indice invalido." << endl;
                }
                break;
            }
            case 6: {
                if (totalPublicaciones == 0) {
                    cout << "No hay publicaciones registradas." << endl;
                    break;
                }
                for (int i = 0; i < totalPublicaciones; i++) {
                    cout << (i + 1) << ". " << publicaciones[i]->getTitulo() << endl;
                }
                int idx;
                cout << "Seleccione el numero de publicacion para referencia APA: ";
                cin >> idx;
                limpiarBuffer();
                if (idx >= 1 && idx <= totalPublicaciones) {
                    cout << "\nReferencia APA (7.a ed.):" << endl;
                    publicaciones[idx - 1]->mostrarAPA();
                } else {
                    cout << "Indice invalido." << endl;
                }
                break;
            }
            case 7: {
                if (totalRevistas == 0) {
                    cout << "No hay revistas registradas." << endl;
                    break;
                }
                for (int i = 0; i < totalRevistas; i++) {
                    cout << (i + 1) << ". " << revistas[i]->getTitulo() << endl;
                }
                int idx;
                cout << "Seleccione la revista: ";
                cin >> idx;
                limpiarBuffer();
                if (idx >= 1 && idx <= totalRevistas) {
                    revistas[idx - 1]->listarArticulos();
                } else {
                    cout << "Indice invalido." << endl;
                }
                break;
            }
            case 0:
                cout << "Saliendo del sistema..." << endl;
                break;
            default:
                cout << "Opcion no valida." << endl;
                break;
        }
    } while (opcion != 0);

    for (int i = 0; i < totalPublicaciones; i++) {
        delete publicaciones[i];
    }

    return 0;
}
