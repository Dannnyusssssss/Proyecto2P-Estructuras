// Archivo: ArbolBinario.h
// Contiene la clase genérica ArbolBinario<T>, un árbol binario de búsqueda que sirve como
// índice para encontrar elementos por su clave sin recorrer toda la lista.
// Al ser un template, su implementación está en este mismo archivo y no en un .cpp:
// el compilador necesita ver el código completo del template en el momento de usarlo
// con un tipo concreto (por ejemplo, ArbolBinario<Profesor>), y desde un .cpp aparte no lo vería.

#if !defined(__Proyecto_ArbolBinario_h)
#define __Proyecto_ArbolBinario_h

#include "NodoArbol.h"
#include <iostream>
#include <string>

// Clase ArbolBinario<T>
// Árbol binario de búsqueda ordenado por la clave de cada elemento (getClave()):
// a la izquierda de un nodo van las claves menores y a la derecha las mayores.
// Las claves se comparan como texto; para las cédulas da el mismo orden que como número,
// porque todas tienen exactamente 10 dígitos.
// Es un ÍNDICE SIN DUEÑO (decisión 32): solo guarda punteros a elementos que pertenecen a otra
// estructura (la lista del sistema). Libera sus propios nodos, pero NUNCA hace delete del dato.
// Requisito para T: debe tener getClave() const (implementar IIdentificable).
template<typename T>
class ArbolBinario
{
public:
   // Crea un árbol vacío.
   ArbolBinario();

   // Libera todos los nodos (en postorden). No libera los datos: el árbol no es su dueño.
   ~ArbolBinario();

   // Copia bloqueada: una copia compartiría los mismos nodos y al destruirse
   // ambos árboles harían delete dos veces de la misma memoria.
   ArbolBinario(const ArbolBinario<T>&) = delete;
   ArbolBinario<T>& operator=(const ArbolBinario<T>&) = delete;

   // Inserta dato en la posición que le toca según su clave.
   // Devuelve false (y no inserta) si dato es nullptr o si ya existe un elemento con esa clave.
   // El árbol NO pasa a ser dueño del dato: solo guarda el puntero para encontrarlo.
   bool insertar(T* dato);

   // Busca el elemento con esa clave. Devuelve su puntero o nullptr si no existe o el árbol
   // está vacío. Quien lo recibe no debe liberarlo.
   T* buscar(std::string clave) const;

   // Igual que buscar(clave), pero además devuelve en comparaciones cuántos nodos tuvo que
   // comparar con la clave (0 si el árbol está vacío). Sirve para comparar con otras búsquedas.
   T* buscar(std::string clave, int& comparaciones) const;

   // Agregado en el paso 48: hace la misma búsqueda que buscar(clave, comparaciones) y deja en camino las
   // claves de los nodos comparados, en el orden en que se compararon (la primera es la raíz). Devuelve
   // cuántas son, que es el número de comparaciones (0 si el árbol está vacío). Si la clave existe, es la
   // última del camino; si no, la última es la del último nodo comparado. camino es de quien llama y debe
   // tener lugar para getAltura() claves (una búsqueda nunca compara más nodos que niveles tiene el árbol).
   int obtenerCamino(std::string clave, std::string* camino) const;

   // Quita del árbol el nodo con esa clave, contemplando los tres casos: hoja, un hijo y
   // dos hijos (se reemplaza por su sucesor inorden). Libera solo el nodo, nunca el dato.
   // Devuelve true si lo quitó; false si no existe o el árbol está vacío.
   bool eliminar(std::string clave);

   // Dibuja el árbol en la consola con ramas (├── y └──): la raíz arriba y cada hijo debajo
   // de su padre, marcado (izq) o (der). Si está vacío imprime "(árbol vacío)".
   // Con ramasUnicode == false las ramas usan solo caracteres ASCII (|-- y `--), decisión 52.
   void imprimir(bool ramasUnicode = true) const;

   // Agregado en la ampliación (decisión 51): devuelve cuántos niveles tiene el árbol
   // (0 si está vacío, 1 si solo tiene la raíz).
   int getAltura(void) const;

   // Agregado en la ampliación (decisión 51): entrega los datos para dibujar el árbol, en inorden.
   // En la posición i deja la clave del nodo, su nivel (0 = raíz) y la posición de su padre en estos
   // mismos arreglos (-1 = raíz). Los arreglos son de quien llama y deben tener espacio para
   // getTamanio() elementos; si el árbol está vacío no escribe nada.
   void obtenerNodos(std::string* claves, int* niveles, int* padres) const;

   // Recorrido preorden (raíz, izquierdo, derecho). Devuelve las claves separadas por un
   // espacio, o "" si el árbol está vacío.
   std::string preorden(void) const;

   // Recorrido inorden (izquierdo, raíz, derecho): da las claves ordenadas de menor a mayor.
   // Devuelve las claves separadas por un espacio, o "" si el árbol está vacío.
   std::string inorden(void) const;

   // Recorrido postorden (izquierdo, derecho, raíz). Devuelve las claves separadas por un
   // espacio, o "" si el árbol está vacío.
   std::string postorden(void) const;

   // Devuelve cuántos elementos tiene el árbol.
   int getTamanio(void) const;

   // Devuelve true si el árbol no tiene elementos.
   bool estaVacio(void) const;

protected:
private:
   NodoArbol<T>* raiz;   // nodo superior del árbol, o nullptr si está vacío
   int tamanio;          // cantidad de elementos guardados

   // Métodos privados recursivos: cada uno trabaja sobre el subárbol que empieza en nodo.

   // Inserta dato en el subárbol y devuelve la (posiblemente nueva) raíz de ese subárbol.
   // Pone insertado en true solo si creó un nodo (false si la clave ya existía).
   NodoArbol<T>* insertarRecursivo(NodoArbol<T>* nodo, T* dato, bool& insertado);

   // Quita la clave del subárbol y devuelve la nueva raíz de ese subárbol.
   // Pone eliminado en true solo si encontró y liberó el nodo.
   NodoArbol<T>* eliminarRecursivo(NodoArbol<T>* nodo, std::string clave, bool& eliminado);

   // Devuelve el nodo con la clave más pequeña del subárbol (el que está más a la izquierda).
   NodoArbol<T>* minimo(NodoArbol<T>* nodo) const;

   // Libera los nodos del subárbol en postorden (primero los hijos, después el padre).
   void liberarRecursivo(NodoArbol<T>* nodo);

   // Agregan al texto las claves del subárbol en el orden de cada recorrido.
   void preordenRecursivo(NodoArbol<T>* nodo, std::string& texto) const;
   void inordenRecursivo(NodoArbol<T>* nodo, std::string& texto) const;
   void postordenRecursivo(NodoArbol<T>* nodo, std::string& texto) const;

   // Agrega una clave al texto del recorrido, separándola con un espacio de la anterior.
   void agregarClave(std::string& texto, std::string clave) const;

   // Imprime los hijos de nodo, cada uno en su línea, con el prefijo de ramas que le toca.
   void imprimirHijos(NodoArbol<T>* nodo, std::string prefijo, bool ramasUnicode) const;

   // Devuelve cuántos niveles tiene el subárbol (0 si nodo es nullptr).
   int alturaRecursiva(NodoArbol<T>* nodo) const;

   // Llena los arreglos de obtenerNodos con el subárbol. siguiente es la próxima posición libre.
   // Devuelve la posición que ocupó nodo, o -1 si es nullptr.
   int obtenerNodosRecursivo(NodoArbol<T>* nodo, int nivel, int& siguiente,
                             std::string* claves, int* niveles, int* padres) const;


};

// ---------------------------------------------------------------------
// Implementación de los métodos (en el .h por ser un template)
// ---------------------------------------------------------------------

// Un árbol nuevo no tiene raíz ni elementos.
template<typename T>
ArbolBinario<T>::ArbolBinario() : raiz(nullptr), tamanio(0)
{
}

// Libera los nodos empezando por las hojas. Los datos no se tocan: los libera la lista.
template<typename T>
ArbolBinario<T>::~ArbolBinario()
{
   liberarRecursivo(raiz);
   raiz = nullptr;
   tamanio = 0;
}

// Inserta usando la versión recursiva, que devuelve la raíz (nueva si el árbol estaba vacío).
template<typename T>
bool ArbolBinario<T>::insertar(T* dato)
{
   // Sin dato no hay clave con la que ubicarlo
   if (dato == nullptr)
   {
      return false;
   }

   bool insertado = false;
   raiz = insertarRecursivo(raiz, dato, insertado);

   // Solo se cuenta si de verdad se creó un nodo (una clave repetida no se inserta)
   if (insertado)
   {
      tamanio++;
   }
   return insertado;
}

// Busca sin informar las comparaciones: reutiliza la versión que las cuenta.
template<typename T>
T* ArbolBinario<T>::buscar(std::string clave) const
{
   int comparaciones = 0;   // no se usa, pero la otra versión necesita dónde guardarlo
   return buscar(clave, comparaciones);
}

// Búsqueda iterativa: en cada nodo se decide bajar a la izquierda o a la derecha,
// así se descarta la mitad del árbol en cada paso (si está balanceado).
template<typename T>
T* ArbolBinario<T>::buscar(std::string clave, int& comparaciones) const
{
   comparaciones = 0;
   NodoArbol<T>* actual = raiz;   // se empieza por la raíz

   while (actual != nullptr)
   {
      comparaciones++;   // se compara la clave buscada con la de este nodo
      std::string claveActual = actual->getDato()->getClave();

      if (clave == claveActual)
      {
         return actual->getDato();   // encontrado: el dato sigue siendo de la lista
      }
      else if (clave < claveActual)
      {
         actual = actual->getIzquierdo();   // es menor: solo puede estar a la izquierda
      }
      else
      {
         actual = actual->getDerecho();     // es mayor: solo puede estar a la derecha
      }
   }

   // Se llegó a un hijo vacío: la clave no está en el árbol
   return nullptr;
}

// Agregado en el paso 48.
// El mismo recorrido de buscar: baja desde la raíz hacia la izquierda o la derecha, pero anota cada clave
// comparada. Solo baja un nivel por comparación, por eso el camino nunca es más largo que la altura.
template<typename T>
int ArbolBinario<T>::obtenerCamino(std::string clave, std::string* camino) const
{
   int total = 0;                 // claves anotadas = comparaciones hechas
   NodoArbol<T>* actual = raiz;   // se empieza por la raíz
   while (actual != nullptr)
   {
      std::string claveActual = actual->getDato()->getClave();
      *(camino + total) = claveActual;   // aritmética de punteros: siguiente casilla libre del camino
      total++;
      if (clave == claveActual)
      {
         break;   // encontrada: es la última del camino
      }
      // Menor a la izquierda, mayor a la derecha, igual que en buscar
      actual = (clave < claveActual) ? actual->getIzquierdo() : actual->getDerecho();
   }
   return total;   // si no se encontró, la última anotada es la del último nodo comparado
}

// Elimina usando la versión recursiva, que devuelve la nueva raíz (cambia si se quita la raíz).
template<typename T>
bool ArbolBinario<T>::eliminar(std::string clave)
{
   bool eliminado = false;
   raiz = eliminarRecursivo(raiz, clave, eliminado);
   if (eliminado)
   {
      tamanio--;
   }
   return eliminado;
}

// Imprime la raíz en la primera línea y debajo sus hijos con ramas.
template<typename T>
void ArbolBinario<T>::imprimir(bool ramasUnicode) const
{
   if (raiz == nullptr)
   {
      std::cout << "(árbol vacío)" << std::endl;
      return;
   }
   std::cout << raiz->getDato()->getClave() << std::endl;
   imprimirHijos(raiz, "", ramasUnicode);
}

// Cuenta los niveles desde la raíz.
template<typename T>
int ArbolBinario<T>::getAltura(void) const
{
   return alturaRecursiva(raiz);
}

// Empieza en la raíz (nivel 0) y en la primera posición de los arreglos.
template<typename T>
void ArbolBinario<T>::obtenerNodos(std::string* claves, int* niveles, int* padres) const
{
   int siguiente = 0;
   obtenerNodosRecursivo(raiz, 0, siguiente, claves, niveles, padres);
}

// Preorden: la raíz primero; sirve para copiar el árbol en el mismo orden de inserción.
template<typename T>
std::string ArbolBinario<T>::preorden(void) const
{
   std::string texto;
   preordenRecursivo(raiz, texto);
   return texto;
}

// Inorden: como los menores están a la izquierda, sale todo ordenado de menor a mayor.
template<typename T>
std::string ArbolBinario<T>::inorden(void) const
{
   std::string texto;
   inordenRecursivo(raiz, texto);
   return texto;
}

// Postorden: la raíz al final; es el orden en que se liberan los nodos.
template<typename T>
std::string ArbolBinario<T>::postorden(void) const
{
   std::string texto;
   postordenRecursivo(raiz, texto);
   return texto;
}

// Devuelve la cantidad de elementos.
template<typename T>
int ArbolBinario<T>::getTamanio(void) const
{
   return tamanio;
}

// El árbol está vacío cuando no tiene raíz.
template<typename T>
bool ArbolBinario<T>::estaVacio(void) const
{
   return raiz == nullptr;
}

// ---------------------------------------------------------------------
// Métodos privados recursivos
// ---------------------------------------------------------------------

// Baja por el árbol comparando claves hasta encontrar un hueco (nullptr) donde crear el nodo.
template<typename T>
NodoArbol<T>* ArbolBinario<T>::insertarRecursivo(NodoArbol<T>* nodo, T* dato, bool& insertado)
{
   // Caso base: se llegó a un hueco; aquí va el nodo nuevo (el árbol es dueño del nodo, no del dato)
   if (nodo == nullptr)
   {
      insertado = true;
      return new NodoArbol<T>(dato);
   }

   std::string clave = dato->getClave();
   std::string claveNodo = nodo->getDato()->getClave();

   if (clave < claveNodo)
   {
      // Es menor: se inserta en el subárbol izquierdo y se reenlaza (puede haber nacido un hijo)
      nodo->setIzquierdo(insertarRecursivo(nodo->getIzquierdo(), dato, insertado));
   }
   else if (clave > claveNodo)
   {
      // Es mayor: se inserta en el subárbol derecho
      nodo->setDerecho(insertarRecursivo(nodo->getDerecho(), dato, insertado));
   }
   // Si es igual, la clave ya existe: no se inserta e insertado queda en false

   return nodo;   // la raíz de este subárbol no cambia
}

// Busca la clave y la quita según cuántos hijos tenga su nodo.
template<typename T>
NodoArbol<T>* ArbolBinario<T>::eliminarRecursivo(NodoArbol<T>* nodo, std::string clave, bool& eliminado)
{
   // Caso base: subárbol vacío, la clave no estaba
   if (nodo == nullptr)
   {
      return nullptr;
   }

   std::string claveNodo = nodo->getDato()->getClave();

   if (clave < claveNodo)
   {
      // Está a la izquierda: se elimina ahí y se reenlaza el hijo izquierdo
      nodo->setIzquierdo(eliminarRecursivo(nodo->getIzquierdo(), clave, eliminado));
      return nodo;
   }
   if (clave > claveNodo)
   {
      // Está a la derecha: se elimina ahí y se reenlaza el hijo derecho
      nodo->setDerecho(eliminarRecursivo(nodo->getDerecho(), clave, eliminado));
      return nodo;
   }

   // Se encontró el nodo a eliminar
   // Caso 1 (hoja) y caso 2 (un hijo): el padre se queda con el único hijo que haya
   // (o con nullptr si era hoja) y se libera solo el nodo, nunca el dato
   if (nodo->getIzquierdo() == nullptr)
   {
      NodoArbol<T>* hijo = nodo->getDerecho();   // puede ser nullptr si era hoja
      delete nodo;
      eliminado = true;
      return hijo;
   }
   if (nodo->getDerecho() == nullptr)
   {
      NodoArbol<T>* hijo = nodo->getIzquierdo();
      delete nodo;
      eliminado = true;
      return hijo;
   }

   // Caso 3 (dos hijos): se busca el sucesor inorden, el menor del subárbol derecho.
   // Su clave es la siguiente en orden, así que puede ocupar este lugar sin romper el árbol.
   // Se copia su puntero de dato a este nodo (no se copia ni se libera el objeto) y después
   // se quita el sucesor del subárbol derecho, que como mucho tiene un hijo (caso 1 o 2)
   NodoArbol<T>* sucesor = minimo(nodo->getDerecho());
   nodo->setDato(sucesor->getDato());
   nodo->setDerecho(eliminarRecursivo(nodo->getDerecho(), sucesor->getDato()->getClave(), eliminado));
   return nodo;
}

// El menor de un subárbol es el que está más a la izquierda.
template<typename T>
NodoArbol<T>* ArbolBinario<T>::minimo(NodoArbol<T>* nodo) const
{
   while (nodo != nullptr && nodo->getIzquierdo() != nullptr)
   {
      nodo = nodo->getIzquierdo();
   }
   return nodo;
}

// Postorden: se liberan primero los hijos, porque después de borrar al padre ya no se
// podría llegar a ellos. Solo se libera el nodo; el dato es de la lista.
template<typename T>
void ArbolBinario<T>::liberarRecursivo(NodoArbol<T>* nodo)
{
   if (nodo == nullptr)
   {
      return;
   }
   liberarRecursivo(nodo->getIzquierdo());
   liberarRecursivo(nodo->getDerecho());
   delete nodo;
}

// Raíz, izquierdo, derecho.
template<typename T>
void ArbolBinario<T>::preordenRecursivo(NodoArbol<T>* nodo, std::string& texto) const
{
   if (nodo == nullptr)
   {
      return;
   }
   agregarClave(texto, nodo->getDato()->getClave());
   preordenRecursivo(nodo->getIzquierdo(), texto);
   preordenRecursivo(nodo->getDerecho(), texto);
}

// Izquierdo, raíz, derecho.
template<typename T>
void ArbolBinario<T>::inordenRecursivo(NodoArbol<T>* nodo, std::string& texto) const
{
   if (nodo == nullptr)
   {
      return;
   }
   inordenRecursivo(nodo->getIzquierdo(), texto);
   agregarClave(texto, nodo->getDato()->getClave());
   inordenRecursivo(nodo->getDerecho(), texto);
}

// Izquierdo, derecho, raíz.
template<typename T>
void ArbolBinario<T>::postordenRecursivo(NodoArbol<T>* nodo, std::string& texto) const
{
   if (nodo == nullptr)
   {
      return;
   }
   postordenRecursivo(nodo->getIzquierdo(), texto);
   postordenRecursivo(nodo->getDerecho(), texto);
   agregarClave(texto, nodo->getDato()->getClave());
}

// Separa con un espacio solo si ya hay alguna clave, para no dejar espacios al inicio ni al final.
template<typename T>
void ArbolBinario<T>::agregarClave(std::string& texto, std::string clave) const
{
   if (!texto.empty())
   {
      texto += " ";
   }
   texto += clave;
}

// Imprime los hijos existentes de nodo. El último hijo se dibuja con └── y el anterior con ├──.
// El prefijo acumula las líneas verticales de los niveles de arriba: "│   " si al padre todavía
// le quedan hermanos por dibujar debajo, o "    " si ya no.
template<typename T>
void ArbolBinario<T>::imprimirHijos(NodoArbol<T>* nodo, std::string prefijo, bool ramasUnicode) const
{
   // Los mismos dibujos en sus dos versiones; todos miden 4 columnas, así la forma no cambia
   std::string ramaMedia = ramasUnicode ? "├── " : "|-- ";
   std::string ramaFinal = ramasUnicode ? "└── " : "`-- ";
   std::string vertical = ramasUnicode ? "│   " : "|   ";

   NodoArbol<T>* izquierdo = nodo->getIzquierdo();
   NodoArbol<T>* derecho = nodo->getDerecho();

   // Hijo izquierdo: si también hay derecho, no es el último y su rama sigue hacia abajo
   if (izquierdo != nullptr)
   {
      bool esUltimo = (derecho == nullptr);
      std::cout << prefijo << (esUltimo ? ramaFinal : ramaMedia) << "(izq) "
                << izquierdo->getDato()->getClave() << std::endl;
      imprimirHijos(izquierdo, prefijo + (esUltimo ? "    " : vertical), ramasUnicode);
   }

   // Hijo derecho: siempre es el último hijo que se dibuja
   if (derecho != nullptr)
   {
      std::cout << prefijo << ramaFinal << "(der) " << derecho->getDato()->getClave() << std::endl;
      imprimirHijos(derecho, prefijo + "    ", ramasUnicode);
   }
}

// La altura es la del hijo más alto más el propio nodo.
template<typename T>
int ArbolBinario<T>::alturaRecursiva(NodoArbol<T>* nodo) const
{
   if (nodo == nullptr)
   {
      return 0;
   }
   int izquierda = alturaRecursiva(nodo->getIzquierdo());
   int derecha = alturaRecursiva(nodo->getDerecho());
   return 1 + (izquierda > derecha ? izquierda : derecha);
}

// Izquierdo, raíz, derecho. La posición de un nodo se conoce después de recorrer su lado izquierdo,
// por eso cada hijo recibe su padre cuando ya se tienen las dos posiciones.
template<typename T>
int ArbolBinario<T>::obtenerNodosRecursivo(NodoArbol<T>* nodo, int nivel, int& siguiente,
                                           std::string* claves, int* niveles, int* padres) const
{
   if (nodo == nullptr)
   {
      return -1;
   }
   int izquierdo = obtenerNodosRecursivo(nodo->getIzquierdo(), nivel + 1, siguiente, claves, niveles, padres);

   int propia = siguiente;   // todos los menores ya están colocados: este es su lugar en el inorden
   siguiente++;
   *(claves + propia) = nodo->getDato()->getClave();
   *(niveles + propia) = nivel;
   *(padres + propia) = -1;  // si tiene padre, lo anota él al terminar

   int derecho = obtenerNodosRecursivo(nodo->getDerecho(), nivel + 1, siguiente, claves, niveles, padres);
   if (izquierdo != -1)
   {
      *(padres + izquierdo) = propia;
   }
   if (derecho != -1)
   {
      *(padres + derecho) = propia;
   }
   return propia;
}

#endif
