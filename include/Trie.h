// Archivo: Trie.h
// Contiene la clase genérica Trie<T>, un árbol de prefijos de dígitos que sirve para buscar
// cédulas y para ordenarlas con el ordenamiento radix.
// Al ser un template, su implementación está en este mismo archivo y no en un .cpp:
// el compilador necesita ver el código completo del template en el momento de usarlo
// con un tipo concreto (por ejemplo, Trie<Profesor>), y desde un .cpp aparte no lo vería.

#if !defined(__Proyecto_Trie_h)
#define __Proyecto_Trie_h

#include "NodoTrie.h"
#include <iostream>
#include <string>

// Clase Trie<T>
// Trie de dígitos: cada nivel corresponde a una posición de la clave (primer dígito, segundo...)
// y cada nodo tiene hasta 10 hijos, uno por dígito. Las claves con el mismo comienzo comparten
// el camino inicial. Buscar una clave de 10 dígitos toma siempre 10 pasos, sin importar cuántas
// claves haya guardadas.
// Recorrerlo en preorden visitando los hijos del 0 al 9 entrega las claves ordenadas: eso es el
// ORDENAMIENTO RADIX MSD (por el dígito más significativo primero), decisión 35.
// Es un ÍNDICE SIN DUEÑO (decisión 32): libera sus nodos, pero NUNCA el dato de cada clave.
// Requisito para T: debe tener getClave() const (implementar IIdentificable), con una clave de dígitos.
template<typename T>
class Trie
{
public:
   // Crea un trie vacío (solo la raíz, que no representa ningún dígito).
   Trie();

   // Libera la raíz, que libera en cascada a todos los nodos. No libera los datos.
   ~Trie();

   // Copia bloqueada: una copia compartiría los mismos nodos y al destruirse
   // ambos tries harían delete dos veces de la misma memoria.
   Trie(const Trie<T>&) = delete;
   Trie<T>& operator=(const Trie<T>&) = delete;

   // Inserta dato usando su clave. Devuelve false (y no crea ningún nodo) si dato es nullptr,
   // si la clave está vacía, si algún carácter no es un dígito o si la clave ya existe.
   // El trie NO pasa a ser dueño del dato: solo guarda el puntero para encontrarlo.
   bool insertar(T* dato);

   // Devuelve el elemento con esa clave exacta, o nullptr si no existe. Un prefijo de una clave
   // guardada (por ejemplo "17100") no cuenta como clave. Quien lo recibe no debe liberarlo.
   T* buscar(std::string clave) const;

   // Ordenamiento radix MSD: llena salida con los elementos ordenados por clave de menor a mayor
   // y deja en n cuántos escribió. salida debe tener espacio para getCantidad() punteros
   // (lo reserva quien llama, y lo libera sin liberar los elementos). Si salida es nullptr, n = 0.
   void ordenar(T** salida, int& n) const;

   // Dibuja el trie en la consola con ramas (├── y └──). Los dígitos de un camino sin
   // bifurcaciones se juntan en la misma línea y donde termina una clave se muestra la clave
   // completa. Si está vacío imprime "(trie vacío)".
   // Con ramasUnicode == false usa solo caracteres ASCII (|--, `-- y ->), decisión 52.
   void imprimir(bool ramasUnicode = true) const;

   // Devuelve cuántas claves tiene el trie.
   int getCantidad(void) const;

   // Agregado en el paso 45: cuántos nodos tiene el dibujo del trie, el mismo que imprime imprimir(): la raíz y,
   // por cada rama, un nodo al final de su cadena sin bifurcaciones. Con el trie vacío devuelve 0.
   int contarNodos(void) const;

   // Agregado en el paso 45: llena los arreglos con los nodos del dibujo en preorden (hijos del 0 al 9), para
   // que la ventana los dibuje sin conocer el trie. Para cada nodo i: etiquetas[i] son sus dígitos ("" en la
   // raíz; "710034065" si junta una cadena sin bifurcaciones), claves[i] la clave completa si ahí termina una
   // ("" si no), niveles[i] cuántos dígitos lleva el camino hasta él (0 en la raíz, 10 al final de una cédula) y
   // padres[i] la posición de su padre en estos arreglos (-1 la raíz). Cada arreglo debe tener lugar para
   // contarNodos() elementos; los reserva y libera quien llama. Con el trie vacío no escribe nada.
   void obtenerNodos(std::string* etiquetas, std::string* claves, int* niveles, int* padres) const;

protected:
private:
   NodoTrie<T>* raiz;   // nodo inicial, sin dígito propio (el trie es su dueño)
   int cantidad;        // cantidad de claves guardadas

   // Convierte un carácter en el índice de su hijo: '0' -> 0, ..., '9' -> 9.
   // Devuelve -1 si el carácter no es un dígito (no tiene casilla en el nodo).
   int indiceDe(char caracter) const;

   // Recorre el subárbol en preorden, hijos del 0 al 9, y copia a salida cada dato que encuentra.
   void ordenarRecursivo(NodoTrie<T>* nodo, T** salida, int& n) const;

   // Imprime los hijos de nodo, cada uno en su línea, con el prefijo de ramas que le toca.
   void imprimirHijos(NodoTrie<T>* nodo, std::string prefijo, bool ramasUnicode) const;

   // Devuelve cuántos hijos tiene nodo (0 a 10).
   int contarHijos(NodoTrie<T>* nodo) const;

   // Devuelve el índice del primer hijo existente de nodo, o -1 si no tiene hijos.
   int primerHijo(NodoTrie<T>* nodo) const;

   // Agregado en el paso 45: desde hijo (cuyo dígito ya está en etiqueta), baja mientras el camino no se
   // bifurque ni termine una clave, agregando cada dígito a etiqueta. Devuelve el nodo donde para: es el que se
   // dibuja. Lo usan imprimirHijos y obtenerNodos, así la consola y la ventana muestran los mismos nodos.
   NodoTrie<T>* finDeCadena(NodoTrie<T>* hijo, std::string& etiqueta) const;

   // Agregado en el paso 45: cuenta los nodos del dibujo en el subárbol de nodo, incluido él.
   int contarNodosRecursivo(NodoTrie<T>* nodo) const;

   // Agregado en el paso 45: escribe nodo en la posición siguiente de los arreglos y luego, en preorden, los
   // nodos del dibujo de sus hijos. prefijo son los dígitos desde la raíz hasta nodo, incluidos los de etiqueta.
   void obtenerNodosRecursivo(NodoTrie<T>* nodo, std::string etiqueta, std::string prefijo, int padre,
                              int& siguiente, std::string* etiquetas, std::string* claves, int* niveles,
                              int* padres) const;


};

// ---------------------------------------------------------------------
// Implementación de los métodos (en el .h por ser un template)
// ---------------------------------------------------------------------

// La raíz existe siempre, aunque el trie esté vacío: así insertar no tiene caso especial.
template<typename T>
Trie<T>::Trie() : raiz(new NodoTrie<T>()), cantidad(0)
{
}

// Al liberar la raíz, su destructor libera a sus hijos y ellos a los suyos.
template<typename T>
Trie<T>::~Trie()
{
   delete raiz;
   raiz = nullptr;
}

// Baja por el trie dígito por dígito, creando los nodos que falten.
template<typename T>
bool Trie<T>::insertar(T* dato)
{
   // Sin dato no hay clave que guardar
   if (dato == nullptr)
   {
      return false;
   }

   std::string clave = dato->getClave();
   if (clave.empty())
   {
      return false;
   }

   // Primero se revisa la clave completa: si un carácter no tiene casilla (no es dígito) se
   // rechaza ANTES de crear nodos, para no dejar un camino a medias en el trie
   for (std::string::size_type i = 0; i < clave.length(); i++)
   {
      if (indiceDe(clave[i]) == -1)
      {
         return false;
      }
   }

   // Se baja desde la raíz: cada dígito elige uno de los 10 hijos
   NodoTrie<T>* actual = raiz;
   for (std::string::size_type i = 0; i < clave.length(); i++)
   {
      int indice = indiceDe(clave[i]);
      // Si todavía no hay camino para este dígito, se crea el nodo (el padre pasa a ser su dueño)
      if (actual->getHijo(indice) == nullptr)
      {
         actual->setHijo(indice, new NodoTrie<T>());
      }
      actual = actual->getHijo(indice);
   }

   // En el último nodo termina la clave. Si ya estaba marcado, la clave es repetida
   if (actual->getEsFin())
   {
      return false;
   }
   actual->setEsFin(true);
   actual->setDato(dato);   // solo se guarda el puntero: la dueña sigue siendo la lista
   cantidad++;
   return true;
}

// Sigue el camino de los dígitos; si se corta o no termina en un fin de clave, no está.
template<typename T>
T* Trie<T>::buscar(std::string clave) const
{
   if (clave.empty())
   {
      return nullptr;
   }

   NodoTrie<T>* actual = raiz;
   for (std::string::size_type i = 0; i < clave.length(); i++)
   {
      int indice = indiceDe(clave[i]);
      // getHijo devuelve nullptr con un índice -1 (carácter que no es dígito) o sin camino
      actual = actual->getHijo(indice);
      if (actual == nullptr)
      {
         return nullptr;   // el camino se cortó: ninguna clave empieza así
      }
   }

   // Se recorrió toda la clave, pero solo cuenta si aquí termina una clave completa
   // (si no, era solo el prefijo de otra, como "17100")
   if (!actual->getEsFin())
   {
      return nullptr;
   }
   return actual->getDato();
}

// Radix MSD: el preorden con hijos del 0 al 9 agrupa primero por el primer dígito, dentro de
// cada grupo por el segundo, y así sucesivamente. Por eso las claves salen ya ordenadas.
template<typename T>
void Trie<T>::ordenar(T** salida, int& n) const
{
   n = 0;   // todavía no se escribió ningún elemento
   if (salida == nullptr)
   {
      return;
   }
   ordenarRecursivo(raiz, salida, n);
}

// Imprime una línea para la raíz y debajo sus ramas.
template<typename T>
void Trie<T>::imprimir(bool ramasUnicode) const
{
   if (cantidad == 0)
   {
      std::cout << "(trie vacío)" << std::endl;
      return;
   }
   std::cout << "(raíz)" << std::endl;
   imprimirHijos(raiz, "", ramasUnicode);
}

// Devuelve la cantidad de claves.
template<typename T>
int Trie<T>::getCantidad(void) const
{
   return cantidad;
}

// ---------------------------------------------------------------------
// Métodos privados
// ---------------------------------------------------------------------

// En la tabla de caracteres los dígitos '0' a '9' están seguidos, así que restar '0' da 0 a 9.
// Es el cálculo de la casilla del hijo, no una validación de formato: la cédula ya la validó
// el Validador antes de que el sistema la inserte.
template<typename T>
int Trie<T>::indiceDe(char caracter) const
{
   if (caracter < '0' || caracter > '9')
   {
      return -1;
   }
   return caracter - '0';
}

// Preorden: primero el propio nodo (si es fin de clave, su clave es menor que las de sus hijos,
// porque es un prefijo de ellas) y luego los hijos en orden de dígito.
template<typename T>
void Trie<T>::ordenarRecursivo(NodoTrie<T>* nodo, T** salida, int& n) const
{
   if (nodo == nullptr)
   {
      return;
   }
   if (nodo->getEsFin())
   {
      *(salida + n) = nodo->getDato();   // casilla n del arreglo de salida
      n++;
   }
   for (int i = 0; i < NodoTrie<T>::getAlfabeto(); i++)
   {
      ordenarRecursivo(nodo->getHijo(i), salida, n);
   }
}

// Para cada hijo junta en una etiqueta los dígitos de su camino mientras no haya bifurcación
// (un solo hijo) y no termine una clave; así una cédula sin vecinos ocupa una sola línea.
template<typename T>
void Trie<T>::imprimirHijos(NodoTrie<T>* nodo, std::string prefijo, bool ramasUnicode) const
{
   // Los mismos dibujos en sus dos versiones; todos miden 4 columnas
   std::string ramaMedia = ramasUnicode ? "├── " : "|-- ";
   std::string ramaFinal = ramasUnicode ? "└── " : "`-- ";
   std::string vertical = ramasUnicode ? "│   " : "|   ";

   int restantes = contarHijos(nodo);   // hijos que faltan por dibujar (para saber cuál es el último)
   for (int i = 0; i < NodoTrie<T>::getAlfabeto(); i++)
   {
      NodoTrie<T>* hijo = nodo->getHijo(i);
      if (hijo == nullptr)
      {
         continue;
      }
      restantes--;
      bool esUltimo = (restantes == 0);

      // Etiqueta: el dígito de este hijo más los de la cadena sin bifurcaciones que le sigue
      std::string etiqueta(1, static_cast<char>('0' + i));
      NodoTrie<T>* actual = finDeCadena(hijo, etiqueta);

      // Se dibuja la rama; si ahí termina una clave, se muestra la clave completa
      std::cout << prefijo << (esUltimo ? ramaFinal : ramaMedia) << etiqueta;
      if (actual->getEsFin())
      {
         std::cout << (ramasUnicode ? " → " : " -> ") << actual->getDato()->getClave();
      }
      std::cout << std::endl;

      // Los hijos del final de la cadena van debajo, con la línea vertical si quedan hermanos
      imprimirHijos(actual, prefijo + (esUltimo ? "    " : vertical), ramasUnicode);
   }
}

// Cuenta las casillas ocupadas del nodo.
template<typename T>
int Trie<T>::contarHijos(NodoTrie<T>* nodo) const
{
   int total = 0;
   for (int i = 0; i < NodoTrie<T>::getAlfabeto(); i++)
   {
      if (nodo->getHijo(i) != nullptr)
      {
         total++;
      }
   }
   return total;
}

// Busca la primera casilla ocupada del nodo.
template<typename T>
int Trie<T>::primerHijo(NodoTrie<T>* nodo) const
{
   for (int i = 0; i < NodoTrie<T>::getAlfabeto(); i++)
   {
      if (nodo->getHijo(i) != nullptr)
      {
         return i;
      }
   }
   return -1;
}

// Agregado en el paso 45.
// Avanza mientras el nodo no sea fin de clave y tenga un solo hijo: esos nodos no se dibujan aparte.
template<typename T>
NodoTrie<T>* Trie<T>::finDeCadena(NodoTrie<T>* hijo, std::string& etiqueta) const
{
   NodoTrie<T>* actual = hijo;
   while (!actual->getEsFin() && contarHijos(actual) == 1)
   {
      int siguiente = primerHijo(actual);
      etiqueta += static_cast<char>('0' + siguiente);   // '0' + 7 es el carácter '7'
      actual = actual->getHijo(siguiente);
   }
   return actual;
}

// Agregado en el paso 45.
// Sin claves no hay nada que dibujar, ni siquiera la raíz (igual que imprimir, que dice «trie vacío»).
template<typename T>
int Trie<T>::contarNodos(void) const
{
   if (cantidad == 0)
   {
      return 0;
   }
   return contarNodosRecursivo(raiz);
}

// Agregado en el paso 45.
// El propio nodo más, por cada hijo, los nodos del dibujo que cuelgan del final de su cadena.
template<typename T>
int Trie<T>::contarNodosRecursivo(NodoTrie<T>* nodo) const
{
   int total = 1;   // este nodo
   for (int i = 0; i < NodoTrie<T>::getAlfabeto(); i++)
   {
      NodoTrie<T>* hijo = nodo->getHijo(i);
      if (hijo != nullptr)
      {
         std::string etiqueta(1, static_cast<char>('0' + i));   // no se usa: solo hace falta el final
         total += contarNodosRecursivo(finDeCadena(hijo, etiqueta));
      }
   }
   return total;
}

// Agregado en el paso 45.
// Empieza por la raíz (sin dígitos, sin padre) en la posición 0.
template<typename T>
void Trie<T>::obtenerNodos(std::string* etiquetas, std::string* claves, int* niveles, int* padres) const
{
   if (cantidad == 0)
   {
      return;
   }
   int siguiente = 0;
   obtenerNodosRecursivo(raiz, "", "", -1, siguiente, etiquetas, claves, niveles, padres);
}

// Agregado en el paso 45.
// Preorden con los hijos del 0 al 9: es el mismo orden del radix, así las hojas quedan ordenadas en los arreglos.
template<typename T>
void Trie<T>::obtenerNodosRecursivo(NodoTrie<T>* nodo, std::string etiqueta, std::string prefijo, int padre,
                                    int& siguiente, std::string* etiquetas, std::string* claves, int* niveles,
                                    int* padres) const
{
   int posicion = siguiente;   // lugar de este nodo en los arreglos
   siguiente++;
   *(etiquetas + posicion) = etiqueta;
   *(claves + posicion) = nodo->getEsFin() ? nodo->getDato()->getClave() : "";
   *(niveles + posicion) = static_cast<int>(prefijo.size());   // dígitos desde la raíz
   *(padres + posicion) = padre;

   for (int i = 0; i < NodoTrie<T>::getAlfabeto(); i++)
   {
      NodoTrie<T>* hijo = nodo->getHijo(i);
      if (hijo != nullptr)
      {
         std::string etiquetaHijo(1, static_cast<char>('0' + i));
         NodoTrie<T>* fin = finDeCadena(hijo, etiquetaHijo);
         // El hijo se dibuja al final de su cadena, con todos sus dígitos sumados al prefijo
         obtenerNodosRecursivo(fin, etiquetaHijo, prefijo + etiquetaHijo, posicion, siguiente, etiquetas, claves,
                               niveles, padres);
      }
   }
}

#endif
