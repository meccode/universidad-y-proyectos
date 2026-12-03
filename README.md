
/*
MODOS DE APERTURA DE ARCHIVOS EN fstream:

ios::in     → Abre el archivo para lectura.
ios::out    → Abre el archivo para escritura.
ios::app    → Agrega cada escritura al final del archivo.
ios::ate    → Establece la posición inicial al final del archivo.
ios::trunc  → Elimina el contenido anterior del archivo.
ios::binary → Abre el archivo en modo binario.

FUNCIONES DE ESTADO Y CONTROL:

is_open() → Indica si el archivo está abierto.
eof()     → Indica si se ha detectado el final del archivo.
fail()    → Indica si una operación ha fallado, incluso por errores de formato.
bad()     → Indica si ha ocurrido un error grave en el flujo.
good()    → Indica si no hay errores ni se ha alcanzado el final del archivo.
clear()   → Restablece los indicadores de estado del flujo.
close()   → Cierra el archivo asociado al flujo.
*/

PROCEDIMIENTO

PARTE I: Creación y escritura de archivos de texto

Actividades

Compile y ejecute el programa e ingrese dos nombres completos.
Localice el archivo agenda.txt y verifique su contenido.
Ejecute nuevamente el programa e ingrese otros dos nombres. ¿Qué ocurrió con los nombres registrados anteriormente?

*se rescribieron los nombres*


Reemplace ios::out por ios::app.
Ejecute nuevamente el programa e ingrese dos nombres adicionales. Compare el resultado con las ejecuciones anteriores.

*se adicinarion los nombres *
Intente abrir un archivo utilizando una ruta correspondiente a un directorio inexistente. Explique el resultado.

*se crea dicho archivo y se crea escribe en el porque el codigo por defecto lo crea*

PARTE II: Lectura de archivos de texto
Actividades

Ejecute el programa e ingrese el nombre de un archivo inexistente.
Ejecute nuevamente el programa e ingrese agenda.txt.
Reemplace la instrucción:
Ejecute el programa y compare los resultados. ¿El contador representa ahora el número de líneas o el número de palabras?
* el numero de palabras porque el extractor solo lee hasta un espacion o salto de linea y como es un bucle se reinicio y pasa a la siguiente palabra como la siguiente linea *

Modifique el programa para que lea el archivo carácter por carácter mediante get().


Implemente temporalmente la lectura mediante while (!archivo.eof()) y analice su comportamiento cuando el archivo termina con un salto de línea.

* se crea una iteracion de mas porque el !archivo.eof() cuando haya terminado en la ulima palabra seguira marcado true dando una iteracion mas motrando valores que no van "


CONTENIDO DEL ARCHIVO
hola mundo┬í

Total de caracteres: 0

PARTE III: Almacenamiento de registros en archivos de texto

Actividades

Compile y ejecute el programa. Registre tres cuentas bancarias.
Abra el archivo clientes.txt y verifique su estructura.
Ejecute nuevamente el programa e ingrese dos cuentas adicionales.
Explique por qué los nuevos registros no eliminan los anteriores.
Explique por qué se utiliza getline(cin >> ws, nombres).

PARTE IV: Recuperación de registros de archivos de texto
Actividades

Compile y ejecute el programa. Verifique que los datos mostrados coincidan con los registros del archivo.
Explique la finalidad de las funciones setw(), fixed y setprecision().
Modifique el programa para mostrar el número total de cuentas registradas.
Muestre la suma y el promedio de los saldos de todas las cuentas.
Determine el número de cuenta y el nombre del cliente que posee el mayor saldo.
Elimine temporalmente el último campo de un registro del archivo y analice el comportamiento del programa.

PARTE V: Almacenamiento de registros separados por delimitadores
Actividades

Modifique el programa ejCliente_out.cpp para almacenar los registros utilizando el delimitador ; y el nombre de archivo clientes.csv.
Ejecute el programa de lectura y compruebe los resultados.
Compare las ventajas y desventajas de almacenar cada campo en una línea y almacenar cada registro en una sola línea.
¿Qué problemas podrían presentarse si uno de los campos contiene el mismo carácter utilizado como delimitador?


ANÁLISIS DE RESULTADOS
Ejercicio 1. Control de existencias de un almacén (arAlmacen.cpp)

Ejercicio 2. Procesamiento de notas de estudiantes (arNotas.cpp)


INVESTIGACIÓN COMPLEMENTARIA

Ejercicio 1. Resultados de un examen de admisión (adicional1.cpp)

Ejercicio 2. Generación de una planilla de trabajadores (adicional2.cpp)

Ejercicio 3. Procesamiento de una planilla de trabajadores (adicional3.cpp)
