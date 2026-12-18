// Archivo: NodoTrie.h
// Contiene la clase genérica NodoTrie<T>, el nodo del trie de dígitos.
// Al ser un template, su implementación está en este mismo archivo y no en un .cpp:
// el compilador necesita ver el código completo del template en el momento de usarlo
// con un tipo concreto (por ejemplo, NodoTrie<Profesor>), y desde un .cpp aparte no lo vería.

#if !defined(__Proyecto_NodoTrie_h)
#define __Proyecto_NodoTrie_h

// Clase NodoTrie<T>
// Representa un nodo del trie: tiene un hijo posible por cada dígito (0 a 9). El camino desde la
// raíz hasta un nodo forma un prefijo de la clave; si en ese nodo termina una clave completa,
// esFin es true y dato apunta al elemento.
// El nodo ES DUEÑO de sus hijos (los libera al destruirse) pero NO de su dato, que pertenece
// a la lista del sistema.
template<typename T>
class NodoTrie
{
public:
   // Crea un nodo sin hijos (las 10 casillas en nullptr), que no es fin de clave y sin dato.
   NodoTrie();

   // Libera a sus hijos (y ellos a los suyos) y el arreglo de hijos. No libera el dato.
   ~NodoTrie();

   // Copia bloqueada: una copia compartiría los mismos hijos y al destruirse
   // ambos nodos harían delete dos veces de la misma memoria.
   NodoTrie(const NodoTrie<T>&) = delete;
   NodoTrie<T>& operator=(const NodoTrie<T>&) = delete;

   // Devuelve la cantidad de hijos posibles de un nodo (10, uno por dígito decimal).
   // Es static porque vale lo mismo para todos los nodos: Trie la usa para recorrer los hijos.
   static int getAlfabeto(void);

   // Devuelve el hijo del dígito indice (0 a 9), o nullptr si no existe o el índice es inválido.
   NodoTrie<T>* getHijo(int indice) const;

   // Pone newHijo como hijo del dígito indice. El nodo pasa a ser dueño de newHijo.
   // Si indice es inválido no hace nada. Si ya había un hijo en esa casilla, lo libera antes.
   void setHijo(int indice, NodoTrie<T>* newHijo);

   // Devuelve true si en este nodo termina una clave completa.
   bool getEsFin(void) const;

   // Marca o desmarca este nodo como fin de una clave.
   void setEsFin(bool newEsFin);

   // Devuelve el elemento cuya clave termina aquí (nullptr si no termina ninguna).
   T* getDato(void) const;

   // Guarda el elemento cuya clave termina aquí. No libera el anterior: el nodo no es su dueño.
   void setDato(T* newDato);

protected:
private:
   // Cantidad de hijos posibles: uno por cada dígito decimal. Desde fuera se lee con getAlfabeto().
   static const int ALFABETO = 10;

   NodoTrie<T>** hijos;   // arreglo dinámico de 10 punteros a hijos, uno por dígito (el nodo es su dueño)
   bool esFin;            // true si una clave completa termina en este nodo
   T* dato;               // elemento cuya clave termina aquí (su dueña es la lista del sistema)


};

// ---------------------------------------------------------------------
// Implementación de los métodos (en el .h por ser un template)
// ---------------------------------------------------------------------

// Reserva el arreglo de 10 hijos y deja todas las casillas vacías.
template<typename T>
NodoTrie<T>::NodoTrie() : hijos(new NodoTrie<T>*[ALFABETO]), esFin(false), dato(nullptr)
{
   for (int i = 0; i < ALFABETO; i++)
   {
      *(hijos + i) = nullptr;   // aritmética de punteros: casilla i del arreglo
   }
}

// Libera cada hijo (su destructor libera a sus propios hijos, en cascada) y después el arreglo.
template<typename T>
NodoTrie<T>::~NodoTrie()
{
   for (int i = 0; i < ALFABETO; i++)
   {
      delete *(hijos + i);   // delete de nullptr no hace nada, así que las casillas vacías no molestan
   }
   delete[] hijos;   // el arreglo se creó con new[], por eso se libera con delete[]
   hijos = nullptr;
}

// Da acceso de solo lectura a la constante privada.
template<typename T>
int NodoTrie<T>::getAlfabeto(void)
{
   return ALFABETO;
}

// Devuelve el hijo pedido, protegiendo contra índices fuera del arreglo.
template<typename T>
NodoTrie<T>* NodoTrie<T>::getHijo(int indice) const
{
   if (indice < 0 || indice >= ALFABETO)
   {
      return nullptr;
   }
   return *(hijos + indice);
}

// Cambia el hijo pedido; libera el anterior porque el nodo es dueño de sus hijos.
template<typename T>
void NodoTrie<T>::setHijo(int indice, NodoTrie<T>* newHijo)
{
   if (indice < 0 || indice >= ALFABETO)
   {
      return;
   }
   // Si se vuelve a poner el mismo hijo no se libera (quedaría apuntando a memoria liberada)
   if (*(hijos + indice) != newHijo)
   {
      delete *(hijos + indice);
   }
   *(hijos + indice) = newHijo;
}

// Indica si aquí termina una clave.
template<typename T>
bool NodoTrie<T>::getEsFin(void) const
{
   return esFin;
}

// Marca si aquí termina una clave.
template<typename T>
void NodoTrie<T>::setEsFin(bool newEsFin)
{
   esFin = newEsFin;
}

// Devuelve el elemento guardado sin transferir su propiedad.
template<typename T>
T* NodoTrie<T>::getDato(void) const
{
   return dato;
}

// Guarda el elemento sin hacerse dueño de él.
template<typename T>
void NodoTrie<T>::setDato(T* newDato)
{
   dato = newDato;
}

#endif
