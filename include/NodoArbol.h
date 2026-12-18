// Archivo: NodoArbol.h
// Contiene la clase genérica NodoArbol<T>, el nodo del árbol binario de búsqueda.
// Al ser un template, su implementación está en este mismo archivo y no en un .cpp:
// el compilador necesita ver el código completo del template en el momento de usarlo
// con un tipo concreto (por ejemplo, NodoArbol<Profesor>), y desde un .cpp aparte no lo vería.

#if !defined(__Proyecto_NodoArbol_h)
#define __Proyecto_NodoArbol_h

// Clase NodoArbol<T>
// Representa un nodo del árbol binario: guarda un puntero al dato y punteros a sus dos hijos.
// El nodo NO es dueño de nada: no libera su dato ni a sus hijos.
// Quien crea y libera los nodos es ArbolBinario<T>; el dato pertenece a la lista del sistema.
template<typename T>
class NodoArbol
{
public:
   // Crea un nodo hoja (sin hijos) que guarda el puntero _dato (puede ser nullptr).
   NodoArbol(T* _dato);

   // Devuelve el puntero al dato guardado (puede ser nullptr).
   T* getDato(void) const;

   // Reemplaza el dato guardado. No libera el anterior: el nodo no es su dueño.
   void setDato(T* newDato);

   // Devuelve el hijo izquierdo (claves menores), o nullptr si no tiene.
   NodoArbol<T>* getIzquierdo(void) const;

   // Cambia el hijo izquierdo (nullptr para quitarlo). No libera el hijo anterior.
   void setIzquierdo(NodoArbol<T>* newIzquierdo);

   // Devuelve el hijo derecho (claves mayores), o nullptr si no tiene.
   NodoArbol<T>* getDerecho(void) const;

   // Cambia el hijo derecho (nullptr para quitarlo). No libera el hijo anterior.
   void setDerecho(NodoArbol<T>* newDerecho);

protected:
private:
   T* dato;                  // puntero al elemento guardado (su dueña es la lista del sistema)
   NodoArbol<T>* izquierdo;  // subárbol con las claves menores, o nullptr
   NodoArbol<T>* derecho;    // subárbol con las claves mayores, o nullptr


};

// ---------------------------------------------------------------------
// Implementación de los métodos (en el .h por ser un template)
// ---------------------------------------------------------------------

// Guarda el dato y deja el nodo como hoja: todavía no tiene hijos.
template<typename T>
NodoArbol<T>::NodoArbol(T* _dato) : dato(_dato), izquierdo(nullptr), derecho(nullptr)
{
}

// Devuelve el dato guardado sin transferir su propiedad.
template<typename T>
T* NodoArbol<T>::getDato(void) const
{
   return dato;
}

// Cambia el dato guardado. El anterior no se libera porque el nodo no es su dueño.
template<typename T>
void NodoArbol<T>::setDato(T* newDato)
{
   dato = newDato;
}

// Devuelve el enlace al hijo izquierdo.
template<typename T>
NodoArbol<T>* NodoArbol<T>::getIzquierdo(void) const
{
   return izquierdo;
}

// Cambia el enlace al hijo izquierdo.
template<typename T>
void NodoArbol<T>::setIzquierdo(NodoArbol<T>* newIzquierdo)
{
   izquierdo = newIzquierdo;
}

// Devuelve el enlace al hijo derecho.
template<typename T>
NodoArbol<T>* NodoArbol<T>::getDerecho(void) const
{
   return derecho;
}

// Cambia el enlace al hijo derecho.
template<typename T>
void NodoArbol<T>::setDerecho(NodoArbol<T>* newDerecho)
{
   derecho = newDerecho;
}

#endif
