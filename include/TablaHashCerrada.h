// Archivo: TablaHashCerrada.h
// Contiene la declaración de la clase TablaHashCerrada, una tabla hash con direccionamiento
// abierto (sondeo lineal) que guarda pares clave -> valor de texto.

#if !defined(__Proyecto_TablaHashCerrada_h)
#define __Proyecto_TablaHashCerrada_h

#include <string>

// Clase TablaHashCerrada
// Hash CERRADO = DIRECCIONAMIENTO ABIERTO (decisión 37): todos los elementos se guardan dentro
// del propio arreglo. Si la casilla que da la función hash está ocupada (colisión), se prueba la
// siguiente, y la siguiente, dando la vuelta al final (sondeo lineal). Ojo: algunos libros usan
// los nombres al revés; aquí "cerrado" significa que los datos no salen del arreglo.
// En el sistema guarda "AULA#HH:MM" (aula en mayúsculas) -> cédula del profesor, para saber al
// instante si un aula está ocupada en una franja.
// Solo guarda textos y enteros (copias), así que no apunta a objetos de otras estructuras.
// Cuando la carga pasaría de 0.7 crece (rehash) al siguiente primo mayor que el doble.
class TablaHashCerrada
{
public:
   // Crea la tabla con esa cantidad de casillas vacías (11 por defecto, un número primo).
   // Si la capacidad es menor que 1 se usa 11.
   TablaHashCerrada(int capacidadInicial = 11);

   // Libera los tres arreglos (claves, valores y estados).
   ~TablaHashCerrada();

   // Copia bloqueada: una copia compartiría los mismos arreglos y al destruirse
   // ambas tablas harían delete dos veces de la misma memoria.
   TablaHashCerrada(const TablaHashCerrada&) = delete;
   TablaHashCerrada& operator=(const TablaHashCerrada&) = delete;

   // Guarda clave -> valor. Devuelve false (y no guarda) si la clave está vacía o ya existe.
   // Si con el nuevo elemento la carga pasaría de 0.7, primero agranda la tabla (rehash).
   bool insertar(std::string clave, std::string valor);

   // Busca la clave. Si la encuentra devuelve true y deja su valor en valor; si no, devuelve
   // false y no cambia valor. Una casilla borrada no corta la búsqueda; una vacía sí.
   bool buscar(std::string clave, std::string& valor) const;

   // Quita la clave marcando su casilla como BORRADA (no VACIA, para no cortar las búsquedas
   // de las claves que se sondearon después de ella). Devuelve false si no existe.
   bool quitar(std::string clave);

   // Función hash polinómica: recorre la clave y en cada letra hace
   // valor = (valor * 31 + letra) % capacidad. Devuelve la casilla ideal (0 a capacidad - 1).
   int funcionHash(std::string clave) const;

   // Devuelve cuántas casillas se revisaron en la última operación (insertar, buscar o quitar).
   int getSondeos(void) const;

   // Muestra cada casilla ocupada con su clave, su valor y «(en su casilla)» o «(calculada: NN, se movió por
   // colisión)» si el sondeo la movió, y al final la
   // lista de casillas libres (vacías o borradas).
   void mostrar(void) const;

   // Devuelve la cantidad de casillas del arreglo.
   int getCapacidad(void) const;

   // Devuelve cuántas claves hay guardadas.
   int getCantidad(void) const;

   // Devuelve el factor de carga: claves / casillas.
   double factorCarga(void) const;

protected:
private:
   // Estados posibles de una casilla (sin enum, regla 3)
   static const int VACIA = 0;     // nunca se usó: corta la búsqueda
   static const int OCUPADA = 1;   // tiene una clave guardada
   static const int BORRADA = 2;   // tuvo una clave que se quitó: la búsqueda sigue de largo

   std::string* claves;    // arreglo dinámico con la clave de cada casilla (la tabla es su dueña)
   std::string* valores;   // arreglo dinámico con el valor de cada casilla (la tabla es su dueña)
   int* estados;           // arreglo dinámico con el estado de cada casilla (VACIA, OCUPADA o BORRADA)
   int capacidad;          // cantidad de casillas de los tres arreglos
   int cantidad;           // cantidad de casillas OCUPADAS
   mutable int sondeos;    // casillas revisadas en la última operación (mutable: buscar es const y lo actualiza)

   // Agranda la tabla al siguiente primo mayor que el doble de la capacidad y vuelve a insertar
   // solo las claves OCUPADAS (las BORRADAS se descartan). Libera los arreglos viejos.
   void rehash(void);

   // Devuelve el primer número primo mayor que numero.
   int siguientePrimo(int numero) const;

   // Devuelve la casilla donde está guardada la clave, o -1 si no está. Cuenta los sondeos.
   int posicionDe(std::string clave) const;

   // Reserva los tres arreglos con la capacidad actual y deja todas las casillas VACIAS.
   void crearArreglos(void);


};

#endif
