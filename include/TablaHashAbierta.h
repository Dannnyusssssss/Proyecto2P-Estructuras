// Archivo: TablaHashAbierta.h
// Contiene la clase genérica TablaHashAbierta<T>, una tabla hash con encadenamiento que sirve
// para encontrar elementos por su clave sin recorrer toda la lista.
// Al ser un template, su implementación está en este mismo archivo y no en un .cpp:
// el compilador necesita ver el código completo del template en el momento de usarlo
// con un tipo concreto (por ejemplo, TablaHashAbierta<Asistencia>), y desde un .cpp aparte no lo vería.

#if !defined(__Proyecto_TablaHashAbierta_h)
#define __Proyecto_TablaHashAbierta_h

#include "Nodo.h"
#include <iostream>
#include <iomanip>
#include <string>

// Clase TablaHashAbierta<T>
// Hash ABIERTO = ENCADENAMIENTO (decisión 37): cada casilla (cubeta) del arreglo es el inicio de
// una cadena de nodos. Los elementos cuya clave da la misma posición (colisión) se guardan en la
// misma cadena, así que la tabla nunca se llena. Ojo: algunos libros usan los nombres al revés
// y llaman "hash abierto" al direccionamiento abierto; aquí se sigue el nombre de "hashing abierto"
// porque los elementos quedan fuera del arreglo, en las cadenas.
// Reutiliza el Nodo<T> de la lista doble; en las cadenas solo se usa el enlace siguiente.
// Es un ÍNDICE SIN DUEÑO (decisión 32): libera sus nodos y el arreglo, NUNCA el dato.
// Requisito para T: debe tener getClave() const (implementar IIdentificable).
template<typename T>
class TablaHashAbierta
{
public:
   // Crea la tabla con esa cantidad de cubetas vacías (11 por defecto, un número primo para
   // repartir mejor las claves). Si la capacidad es menor que 1 se usa 11.
   TablaHashAbierta(int capacidadInicial = 11);

   // Libera todas las cadenas (solo los nodos) y el arreglo de cubetas. No libera los datos.
   ~TablaHashAbierta();

   // Copia bloqueada: una copia compartiría las mismas cadenas y al destruirse
   // ambas tablas harían delete dos veces de la misma memoria.
   TablaHashAbierta(const TablaHashAbierta<T>&) = delete;
   TablaHashAbierta<T>& operator=(const TablaHashAbierta<T>&) = delete;

   // Inserta dato al inicio de la cadena de su cubeta. Devuelve false (y no inserta) si dato
   // es nullptr o si ya existe un elemento con esa clave. La tabla NO pasa a ser dueña del dato.
   bool insertar(T* dato);

   // Devuelve el elemento con esa clave, o nullptr si no existe. Solo recorre la cadena de la
   // cubeta que le corresponde a la clave. Quien lo recibe no debe liberarlo.
   T* buscar(std::string clave) const;

   // Quita de la tabla el elemento con esa clave, reenlazando la cadena. Libera solo el nodo,
   // nunca el dato. Devuelve true si lo quitó; false si no existe.
   bool quitar(std::string clave);

   // Función hash polinómica: recorre la clave y en cada letra hace
   // valor = (valor * 31 + letra) % capacidad. Devuelve la cubeta (0 a capacidad - 1).
   int funcionHash(std::string clave) const;

   // Muestra cada cubeta en una línea: "[03] -> clave -> clave", o "[03] ·" si está vacía.
   void mostrar(void) const;

   // Devuelve la cantidad de cubetas.
   int getCapacidad(void) const;

   // Devuelve cuántos elementos tiene la tabla.
   int getCantidad(void) const;

   // Devuelve el factor de carga: elementos / cubetas (promedio de elementos por cadena).
   double factorCarga(void) const;

   // Agregados en el paso 47: dejan ver cada cubeta por dentro sin conocer su cadena, para que quien
   // muestra la tabla arme su propio formato (por ejemplo, una asistencia como "cédula · fecha · hora").

   // Devuelve cuántos elementos tiene la cadena de esa cubeta, o 0 si la posición está fuera de rango.
   int contarEnCubeta(int posicion) const;

   // Devuelve el elemento número k (0 = cabeza) de la cadena de esa cubeta, o nullptr si la posición o
   // k están fuera de rango. Quien lo recibe no debe liberarlo.
   T* obtenerDeCubeta(int posicion, int k) const;

   // Devuelve la cubeta con la cadena más larga (si empatan, la de número menor), o -1 si la tabla
   // no tiene elementos.
   int cubetaMasLlena(void) const;

protected:
private:
   Nodo<T>** cubetas;   // arreglo dinámico de cabezas de cadena, una por cubeta (la tabla es su dueña)
   int capacidad;       // cantidad de cubetas del arreglo
   int cantidad;        // cantidad de elementos guardados en todas las cadenas


};

// ---------------------------------------------------------------------
// Implementación de los métodos (en el .h por ser un template)
// ---------------------------------------------------------------------

// Reserva el arreglo de cubetas y deja todas las cadenas vacías.
template<typename T>
TablaHashAbierta<T>::TablaHashAbierta(int capacidadInicial)
   : cubetas(nullptr), capacidad(capacidadInicial), cantidad(0)
{
   // Una capacidad 0 o negativa no sirve para calcular posiciones (no se puede dividir entre 0)
   if (capacidad < 1)
   {
      capacidad = 11;
   }
   cubetas = new Nodo<T>*[capacidad];
   for (int i = 0; i < capacidad; i++)
   {
      *(cubetas + i) = nullptr;   // aritmética de punteros: cubeta i vacía
   }
}

// Recorre cada cadena liberando sus nodos (no los datos) y al final libera el arreglo.
template<typename T>
TablaHashAbierta<T>::~TablaHashAbierta()
{
   for (int i = 0; i < capacidad; i++)
   {
      Nodo<T>* actual = *(cubetas + i);
      while (actual != nullptr)
      {
         // Se guarda el siguiente ANTES de liberar el nodo, porque después ya no se podría leer
         Nodo<T>* siguiente = actual->getSiguiente();
         delete actual;   // Nodo no libera su dato, así que el elemento sigue vivo en su lista
         actual = siguiente;
      }
   }
   delete[] cubetas;
   cubetas = nullptr;
}

// Calcula la cubeta y pone el nodo nuevo como cabeza de la cadena (insertar al inicio es
// inmediato: no hay que recorrer la cadena para enlazarlo).
template<typename T>
bool TablaHashAbierta<T>::insertar(T* dato)
{
   if (dato == nullptr)
   {
      return false;
   }
   // No se permiten claves repetidas: buscar solo revisa una cadena, así que es rápido
   if (buscar(dato->getClave()) != nullptr)
   {
      return false;
   }

   int posicion = funcionHash(dato->getClave());
   Nodo<T>* nuevo = new Nodo<T>(dato);        // la tabla es dueña del nodo, no del dato
   nuevo->setSiguiente(*(cubetas + posicion)); // el nuevo apunta a la antigua cabeza (o a nullptr)
   *(cubetas + posicion) = nuevo;              // y pasa a ser la cabeza de la cadena
   cantidad++;
   return true;
}

// Va directo a la cubeta de la clave y recorre solo esa cadena.
template<typename T>
T* TablaHashAbierta<T>::buscar(std::string clave) const
{
   Nodo<T>* actual = *(cubetas + funcionHash(clave));
   while (actual != nullptr)
   {
      if (actual->getDato()->getClave() == clave)
      {
         return actual->getDato();   // el dato sigue siendo de su lista
      }
      actual = actual->getSiguiente();
   }
   return nullptr;   // la cadena terminó sin encontrar la clave
}

// Recorre la cadena recordando el nodo anterior, para poder saltarse el que se quita.
template<typename T>
bool TablaHashAbierta<T>::quitar(std::string clave)
{
   int posicion = funcionHash(clave);
   Nodo<T>* anterior = nullptr;            // nodo antes del actual (nullptr si actual es la cabeza)
   Nodo<T>* actual = *(cubetas + posicion);

   while (actual != nullptr)
   {
      if (actual->getDato()->getClave() == clave)
      {
         if (anterior == nullptr)
         {
            // Es la cabeza: la cubeta pasa a apuntar al segundo de la cadena (o a nullptr)
            *(cubetas + posicion) = actual->getSiguiente();
         }
         else
         {
            // Está en el medio o al final: el anterior se salta al actual
            anterior->setSiguiente(actual->getSiguiente());
         }
         delete actual;   // se libera solo el nodo; el dato sigue en su lista
         cantidad--;
         return true;
      }
      anterior = actual;
      actual = actual->getSiguiente();
   }
   return false;   // no estaba en la cadena
}

// Hash polinómico (método de Horner): cada letra multiplica lo acumulado por 31 y se suma.
// Se aplica % capacidad en cada paso para que el número nunca crezca demasiado; el resultado
// es el mismo que calcular todo el polinomio y aplicar % al final.
// La letra se convierte a unsigned char para que las letras con tilde (bytes mayores a 127)
// no den números negativos.
template<typename T>
int TablaHashAbierta<T>::funcionHash(std::string clave) const
{
   int valor = 0;
   for (std::string::size_type i = 0; i < clave.length(); i++)
   {
      valor = (valor * 31 + static_cast<unsigned char>(clave[i])) % capacidad;
   }
   return valor;
}

// Dibuja la tabla: una línea por cubeta con su cadena.
template<typename T>
void TablaHashAbierta<T>::mostrar(void) const
{
   for (int i = 0; i < capacidad; i++)
   {
      // Número de cubeta con dos cifras: [00], [01], ...
      std::cout << "[" << std::setw(2) << std::setfill('0') << i << "]" << std::setfill(' ');
      Nodo<T>* actual = *(cubetas + i);
      if (actual == nullptr)
      {
         std::cout << " ·";   // cubeta vacía
      }
      while (actual != nullptr)
      {
         std::cout << " -> " << actual->getDato()->getClave();
         actual = actual->getSiguiente();
      }
      std::cout << std::endl;
   }
}

// Devuelve la cantidad de cubetas.
template<typename T>
int TablaHashAbierta<T>::getCapacidad(void) const
{
   return capacidad;
}

// Devuelve la cantidad de elementos.
template<typename T>
int TablaHashAbierta<T>::getCantidad(void) const
{
   return cantidad;
}

// Se convierte a double para que la división no se trunque (3 / 11 sería 0 con enteros).
template<typename T>
double TablaHashAbierta<T>::factorCarga(void) const
{
   return static_cast<double>(cantidad) / capacidad;
}

// Agregado en el paso 47.
// Recorre solo la cadena de esa cubeta contando sus nodos.
template<typename T>
int TablaHashAbierta<T>::contarEnCubeta(int posicion) const
{
   if (posicion < 0 || posicion >= capacidad)
   {
      return 0;   // no existe esa cubeta
   }
   int total = 0;
   Nodo<T>* actual = *(cubetas + posicion);   // cabeza de la cadena (nullptr si está vacía)
   while (actual != nullptr)
   {
      total++;
      actual = actual->getSiguiente();
   }
   return total;
}

// Agregado en el paso 47.
// Avanza k nodos desde la cabeza de la cadena; si la cadena se acaba antes, k estaba fuera de rango.
template<typename T>
T* TablaHashAbierta<T>::obtenerDeCubeta(int posicion, int k) const
{
   if (posicion < 0 || posicion >= capacidad || k < 0)
   {
      return nullptr;
   }
   Nodo<T>* actual = *(cubetas + posicion);
   for (int i = 0; i < k && actual != nullptr; i++)
   {
      actual = actual->getSiguiente();
   }
   return (actual != nullptr) ? actual->getDato() : nullptr;   // el dato sigue siendo de su lista
}

// Agregado en el paso 47.
// Cuenta cada cadena y se queda con la primera más larga (el > estricto deja la de número menor al empatar).
template<typename T>
int TablaHashAbierta<T>::cubetaMasLlena(void) const
{
   if (cantidad == 0)
   {
      return -1;   // todas las cadenas están vacías
   }
   int mejor = 0;
   for (int i = 1; i < capacidad; i++)
   {
      if (contarEnCubeta(i) > contarEnCubeta(mejor))
      {
         mejor = i;
      }
   }
   return mejor;
}

#endif
