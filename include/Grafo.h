// Archivo: Grafo.h
// Contiene la declaración de la clase Grafo, un grafo no dirigido y sin pesos guardado en una
// matriz de adyacencia.

#if !defined(__Proyecto_Grafo_h)
#define __Proyecto_Grafo_h

#include <string>

// Clase Grafo
// Guarda vértices con nombre y las conexiones (aristas) entre ellos en una matriz de adyacencia:
// la casilla (i, j) vale 1 si los vértices i y j están conectados y 0 si no. Como es no dirigido,
// la matriz es simétrica: (i, j) y (j, i) siempre valen lo mismo.
// En el sistema los vértices son las cédulas de los profesores y las aulas, y hay una arista por
// cada franja asignada (decisiones 38 y 53). Solo guarda copias de textos y enteros, así que no
// apunta a objetos de otras estructuras.
class Grafo
{
public:
   // Crea un grafo sin vértices, con espacio inicial para 8.
   Grafo();

   // Libera los nombres y la matriz (cada fila y el arreglo de filas).
   ~Grafo();

   // Copia bloqueada: una copia compartiría la misma matriz y al destruirse
   // ambos grafos harían delete dos veces de la misma memoria.
   Grafo(const Grafo&) = delete;
   Grafo& operator=(const Grafo&) = delete;

   // Agrega un vértice y devuelve su índice. Si ya existe no lo repite: devuelve el índice que tenía.
   // Con un nombre vacío devuelve -1. Si no hay espacio, duplica la capacidad conservando todo.
   int agregarVertice(std::string nombre);

   // Conecta dos vértices por su nombre (marca las dos casillas simétricas). Devuelve false si falta
   // alguno de los dos o si son el mismo. Repetir una arista no cambia nada y devuelve true.
   bool agregarArista(std::string a, std::string b);

   // Devuelve true si los dos vértices existen y están conectados.
   bool existeArista(std::string a, std::string b) const;

   // Igual que la anterior, pero por índices. Con un índice fuera de rango devuelve false.
   bool existeArista(int i, int j) const;

   // Devuelve el índice del vértice con ese nombre, o -1 si no existe.
   int indiceDe(std::string nombre) const;

   // Devuelve el nombre del vértice i, o "" si el índice está fuera de rango.
   std::string getNombre(int i) const;

   // Devuelve cuántos vértices hay.
   int getCantidad(void) const;

   // Agregado en el hito 20 (decisión 54): copian los datos que necesita la ventana, para que no tenga
   // que conocer el grafo.

   // Copia el nombre de cada vértice en salida, que debe tener lugar para getCantidad() textos.
   void obtenerNombres(std::string* salida) const;

   // Devuelve cuántas aristas hay (cada conexión se cuenta una vez, aunque la matriz la marque dos).
   int contarAristas(void) const;

   // Copia cada arista como el par (origenes[k], destinos[k]) de índices de vértices, con origen menor
   // que destino. Los arreglos deben tener lugar para contarAristas() pares.
   void obtenerAristas(int* origenes, int* destinos) const;

   // Recorrido en anchura (por niveles): primero los vecinos del origen, luego los vecinos de ellos.
   // Devuelve los nombres separados por ", ", o "" si el origen no existe.
   std::string bfs(std::string origen) const;

   // Recorrido en profundidad: avanza por un vecino hasta el fondo antes de probar el siguiente.
   // Devuelve los nombres separados por ", ", o "" si el origen no existe.
   std::string dfs(std::string origen) const;

   // Devuelve el camino con menos aristas entre los dos vértices ("a -> b -> c"), o "" si no hay
   // camino o falta alguno. Si origen y destino son el mismo, devuelve solo ese nombre.
   std::string camino(std::string origen, std::string destino) const;

   // Devuelve cuántos grupos separados hay (componentes conexas). Un vértice aislado es un grupo.
   int contarGrupos(void) const;

   // Agregado en el paso 39 (decisión 60): deja en grupos el número de grupo de cada vértice (0, 1, 2...,
   // en el orden en que el recorrido en profundidad los encuentra). Dos vértices tienen el mismo número
   // si están conectados. grupos es de quien llama y debe tener lugar para getCantidad() enteros.
   // La ventana lo usa para pintar cada grupo de un color.
   void obtenerGrupos(int* grupos) const;

   // Agregado en el paso 39 (decisión 60): deja en niveles a cuántas aristas está cada vértice del vértice
   // origen (posición en el grafo), según el recorrido en anchura: 0 el origen, 1 sus vecinos, etc., y -1
   // los que no se alcanzan. Con un origen fuera de rango todos quedan en -1. niveles es de quien llama
   // y debe tener lugar para getCantidad() enteros. La ventana lo usa para resaltar lo que alcanza el BFS.
   void obtenerNiveles(int origen, int* niveles) const;

   // Muestra la matriz de adyacencia. Formato del paso 47, que entra en 72 columnas con hasta 40 vértices:
   // vértices numerados desde 1, celdas de un carácter ("1" si hay arista, "·" si no) con un espacio cada
   // 10 columnas, encabezado de columnas en dos filas (decenas y unidades) y, debajo, la leyenda
   // "N = nombre del vértice" en dos columnas. Con más de 40 vértices, la matriz se parte en bloques de
   // 40 columnas ("Columnas 41 a 80:"). Con el grafo vacío muestra "(grafo vacío)".
   void mostrarMatriz(void) const;

   // Muestra cada vértice con sus vecinos debajo, dibujados con ramas. Con ramasUnicode == true
   // usa ├── y └──; con false, solo caracteres ASCII (|-- y `--).
   void imprimir(bool ramasUnicode = true) const;

protected:
private:
   // Paso 47: columnas de la matriz que se muestran juntas (40 celdas + 3 separadores + el número de fila
   // entran en 72 columnas) y ancho de la columna izquierda de la leyenda (dos columnas de 36 = 72).
   static const int COLUMNAS_POR_BLOQUE = 40;
   static const int ANCHO_LEYENDA = 36;

   std::string* nombres;   // arreglo dinámico con el nombre de cada vértice (el grafo es su dueño)
   int** matriz;           // matriz de adyacencia: arreglo dinámico de filas de enteros 0 o 1
   int cantidad;           // vértices guardados
   int capacidad;          // vértices que caben antes de crecer

   // Reserva una matriz de tamanio x tamanio llena de ceros. Quien la recibe es su dueño.
   int** crearMatriz(int tamanio) const;

   // Libera una matriz de ese tamaño: primero cada fila y después el arreglo de filas.
   void liberarMatriz(int** filas, int tamanio) const;

   // Duplica la capacidad copiando los nombres y la matriz a arreglos nuevos.
   void crecer(void);

   // Recorre por niveles desde el vértice origen. Deja en orden los índices visitados y en previo, el
   // índice desde el que se llegó a cada vértice (-1 si es el origen o no se visitó).
   // Ambos arreglos son de quien llama y deben tener espacio para cantidad enteros.
   // Devuelve cuántos vértices visitó.
   int recorrerAnchura(int origen, int* orden, int* previo) const;

   // Parte recursiva del recorrido en profundidad: marca el vértice, agrega su nombre al texto y
   // sigue por cada vecino que no se haya visitado.
   void dfsRecursivo(int vertice, bool* visitado, std::string& texto) const;

   // Agregado en el paso 39: recorrido en profundidad que pone el número grupo a cada vértice que alcanza
   // desde vertice. Un -1 en grupos indica que el vértice todavía no se visitó.
   void marcarGrupo(int vertice, int grupo, int* grupos) const;


};

#endif
