// Archivo: Grafo.cpp
// Contiene la implementación de la clase Grafo.
// Los arreglos propios se recorren con aritmética de punteros: *(*(matriz + i) + j) es la casilla
// de la fila i y la columna j (matriz + i apunta a la fila i; esa fila + j, a su columna j).

#include "Grafo.h"
#include <iostream>
#include <iomanip>

// Empieza sin vértices; la matriz de 8 x 8 se crea llena de ceros (sin conexiones).
Grafo::Grafo() : nombres(new std::string[8]), matriz(nullptr), cantidad(0), capacidad(8)
{
   matriz = crearMatriz(capacidad);
}

// Libera todo lo que el grafo creó con new[].
Grafo::~Grafo()
{
   liberarMatriz(matriz, capacidad);
   matriz = nullptr;
   delete[] nombres;
   nombres = nullptr;
}

// Agrega al final, salvo que el nombre ya exista.
int Grafo::agregarVertice(std::string nombre)
{
   if (nombre.empty())
   {
      return -1;   // un vértice sin nombre no se podría buscar
   }

   // Un aula con varias franjas llega varias veces: se reutiliza su vértice
   int existente = indiceDe(nombre);
   if (existente != -1)
   {
      return existente;
   }

   if (cantidad == capacidad)
   {
      crecer();   // no queda lugar: se duplica el espacio sin perder nada
   }

   // Su fila y su columna ya están en cero: todavía no tiene conexiones
   *(nombres + cantidad) = nombre;
   cantidad++;
   return cantidad - 1;
}

// Marca la conexión en los dos sentidos.
bool Grafo::agregarArista(std::string a, std::string b)
{
   int i = indiceDe(a);
   int j = indiceDe(b);

   // Deben existir los dos y ser distintos (un vértice no se conecta consigo mismo)
   if (i == -1 || j == -1 || i == j)
   {
      return false;
   }

   // No dirigido: si a está conectado con b, b lo está con a
   *(*(matriz + i) + j) = 1;
   *(*(matriz + j) + i) = 1;
   return true;
}

// Traduce los nombres a índices; un nombre inexistente da -1, que la otra versión rechaza.
bool Grafo::existeArista(std::string a, std::string b) const
{
   return existeArista(indiceDe(a), indiceDe(b));
}

// Mira directamente la casilla de la matriz: por eso saber si dos vértices están conectados es inmediato.
bool Grafo::existeArista(int i, int j) const
{
   if (i < 0 || i >= cantidad || j < 0 || j >= cantidad)
   {
      return false;
   }
   return *(*(matriz + i) + j) == 1;
}

// Búsqueda secuencial del nombre.
int Grafo::indiceDe(std::string nombre) const
{
   for (int i = 0; i < cantidad; i++)
   {
      if (*(nombres + i) == nombre)
      {
         return i;
      }
   }
   return -1;   // no está
}

// Devuelve una copia del nombre.
std::string Grafo::getNombre(int i) const
{
   if (i < 0 || i >= cantidad)
   {
      return "";
   }
   return *(nombres + i);
}

// Devuelve la cantidad de vértices.
int Grafo::getCantidad(void) const
{
   return cantidad;
}

// Agregado en el hito 20 (decisión 54): copia los nombres en el mismo orden de los índices.
void Grafo::obtenerNombres(std::string* salida) const
{
   for (int i = 0; i < cantidad; i++)
   {
      *(salida + i) = *(nombres + i);
   }
}

// Agregado en el hito 20 (decisión 54). Solo se recorre la mitad de arriba de la matriz (j > i):
// como es simétrica, cada arista aparece ahí una sola vez.
int Grafo::contarAristas(void) const
{
   int total = 0;
   for (int i = 0; i < cantidad; i++)
   {
      for (int j = i + 1; j < cantidad; j++)
      {
         if (*(*(matriz + i) + j) == 1)
         {
            total++;
         }
      }
   }
   return total;
}

// Agregado en el hito 20 (decisión 54). Mismo recorrido que contarAristas, guardando cada par.
void Grafo::obtenerAristas(int* origenes, int* destinos) const
{
   int k = 0;   // próxima posición libre de los arreglos
   for (int i = 0; i < cantidad; i++)
   {
      for (int j = i + 1; j < cantidad; j++)
      {
         if (*(*(matriz + i) + j) == 1)
         {
            *(origenes + k) = i;
            *(destinos + k) = j;
            k++;
         }
      }
   }
}

// Une los nombres en el orden en que los visita el recorrido por niveles.
std::string Grafo::bfs(std::string origen) const
{
   int inicio = indiceDe(origen);
   if (inicio == -1)
   {
      return "";
   }

   int* orden = new int[cantidad];    // índices en orden de visita
   int* previo = new int[cantidad];   // no se usa aquí, pero el recorrido lo necesita
   int visitados = recorrerAnchura(inicio, orden, previo);

   std::string texto;
   for (int i = 0; i < visitados; i++)
   {
      if (i > 0)
      {
         texto += ", ";
      }
      texto += *(nombres + *(orden + i));
   }
   delete[] orden;
   delete[] previo;
   return texto;
}

// Prepara el arreglo de visitados y empieza la recursión en el origen.
std::string Grafo::dfs(std::string origen) const
{
   int inicio = indiceDe(origen);
   if (inicio == -1)
   {
      return "";
   }

   bool* visitado = new bool[cantidad];
   for (int i = 0; i < cantidad; i++)
   {
      *(visitado + i) = false;
   }
   std::string texto;
   dfsRecursivo(inicio, visitado, texto);
   delete[] visitado;
   return texto;
}

// El recorrido por niveles llega a cada vértice por el camino más corto, así que basta con
// retroceder desde el destino siguiendo el arreglo previo.
std::string Grafo::camino(std::string origen, std::string destino) const
{
   int inicio = indiceDe(origen);
   int fin = indiceDe(destino);
   if (inicio == -1 || fin == -1)
   {
      return "";
   }

   int* orden = new int[cantidad];
   int* previo = new int[cantidad];
   recorrerAnchura(inicio, orden, previo);

   std::string texto;
   // Hay camino si el destino es el mismo origen o si se llegó a él desde algún vértice
   if (fin == inicio || *(previo + fin) != -1)
   {
      // Se arma de atrás hacia adelante: cada vértice se escribe delante de lo que ya hay
      texto = *(nombres + fin);
      int actual = *(previo + fin);
      while (actual != -1)   // el origen tiene previo -1: ahí termina
      {
         texto = *(nombres + actual) + " -> " + texto;
         actual = *(previo + actual);
      }
   }
   delete[] orden;
   delete[] previo;
   return texto;
}

// Cada vez que se encuentra un vértice sin visitar empieza un grupo nuevo, y el recorrido en
// profundidad marca a todos los que están conectados con él.
int Grafo::contarGrupos(void) const
{
   bool* visitado = new bool[cantidad];   // con 0 vértices es un arreglo vacío, que también se libera
   for (int i = 0; i < cantidad; i++)
   {
      *(visitado + i) = false;
   }

   int grupos = 0;
   for (int i = 0; i < cantidad; i++)
   {
      if (!*(visitado + i))
      {
         std::string texto;   // aquí no interesan los nombres, solo las marcas
         dfsRecursivo(i, visitado, texto);
         grupos++;
      }
   }
   delete[] visitado;
   return grupos;
}

// Agregado en el paso 39 (decisión 60).
// Igual que contarGrupos, pero en lugar de solo contar, anota en cada vértice el grupo al que pertenece.
void Grafo::obtenerGrupos(int* grupos) const
{
   for (int i = 0; i < cantidad; i++)
   {
      *(grupos + i) = -1;   // -1 = todavía sin grupo (sin visitar)
   }
   int grupo = 0;   // número del próximo grupo
   for (int i = 0; i < cantidad; i++)
   {
      // Un vértice sin grupo empieza uno nuevo: el recorrido en profundidad marca a todos sus conectados
      if (*(grupos + i) == -1)
      {
         marcarGrupo(i, grupo, grupos);
         grupo++;
      }
   }
}

// Agregado en el paso 39 (decisión 60).
// El recorrido por niveles visita primero a los más cercanos, así que el nivel de cada vértice es el de
// quien lo descubrió más uno (el arreglo previo dice quién fue).
void Grafo::obtenerNiveles(int origen, int* niveles) const
{
   for (int i = 0; i < cantidad; i++)
   {
      *(niveles + i) = -1;   // -1 = no se alcanza
   }
   if (origen < 0 || origen >= cantidad)
   {
      return;   // origen inexistente: nadie se alcanza
   }

   int* orden = new int[cantidad];
   int* previo = new int[cantidad];
   int visitados = recorrerAnchura(origen, orden, previo);

   *(niveles + origen) = 0;   // el origen está a 0 aristas de sí mismo
   // En el orden de visita, el que descubrió a un vértice siempre aparece antes que él,
   // así que su nivel ya está calculado cuando se lo necesita
   for (int k = 1; k < visitados; k++)
   {
      int vertice = *(orden + k);
      *(niveles + vertice) = *(niveles + *(previo + vertice)) + 1;
   }
   delete[] orden;
   delete[] previo;
}

// Las columnas se numeran en lugar de llevar el nombre, porque una cédula es muy ancha.
void Grafo::mostrarMatriz(void) const
{
   if (cantidad == 0)
   {
      std::cout << "(grafo vacío)" << std::endl;
      return;
   }

   // El ancho de la columna de nombres es el del nombre más largo, para que la matriz quede alineada.
   // Las aulas y las cédulas no llevan tildes, así que size() coincide con lo que se ve en pantalla
   int ancho = 0;
   for (int i = 0; i < cantidad; i++)
   {
      int largo = static_cast<int>((nombres + i)->size());
      if (largo > ancho)
      {
         ancho = largo;
      }
   }

   // setfill(' ') porque otra parte del programa pudo dejar '0' como relleno en std::cout
   std::cout << std::setfill(' ');

   // Encabezado: espacio del número (3) y del nombre, y luego el número de cada columna
   std::cout << std::string(ancho + 4, ' ');
   for (int j = 0; j < cantidad; j++)
   {
      std::cout << std::setw(4) << j;
   }
   std::cout << std::endl;

   // Una fila por vértice: su número, su nombre y sus 0 y 1
   for (int i = 0; i < cantidad; i++)
   {
      std::cout << std::setw(3) << i << " " << *(nombres + i)
                << std::string(ancho - static_cast<int>((nombres + i)->size()), ' ');
      for (int j = 0; j < cantidad; j++)
      {
         std::cout << std::setw(4) << *(*(matriz + i) + j);
      }
      std::cout << std::endl;
   }
}

// Lista de vecinos de cada vértice. Cada arista sale dos veces, una por cada extremo.
void Grafo::imprimir(bool ramasUnicode) const
{
   if (cantidad == 0)
   {
      std::cout << "(grafo vacío)" << std::endl;
      return;
   }

   for (int i = 0; i < cantidad; i++)
   {
      std::cout << *(nombres + i) << std::endl;

      // Se busca el último vecino, porque su rama se dibuja distinta (└── en lugar de ├──)
      int ultimo = -1;
      for (int j = 0; j < cantidad; j++)
      {
         if (existeArista(i, j))
         {
            ultimo = j;
         }
      }
      if (ultimo == -1)
      {
         std::cout << "    (sin conexiones)" << std::endl;
         continue;
      }

      for (int j = 0; j <= ultimo; j++)
      {
         if (!existeArista(i, j))
         {
            continue;
         }
         if (ramasUnicode)
         {
            std::cout << (j == ultimo ? "└── " : "├── ");
         }
         else
         {
            std::cout << (j == ultimo ? "`-- " : "|-- ");
         }
         std::cout << *(nombres + j) << std::endl;
      }
   }
}

// Reserva el arreglo de filas y después cada fila.
int** Grafo::crearMatriz(int tamanio) const
{
   int** filas = new int*[tamanio];
   for (int i = 0; i < tamanio; i++)
   {
      *(filas + i) = new int[tamanio];
      for (int j = 0; j < tamanio; j++)
      {
         *(*(filas + i) + j) = 0;   // sin conexión
      }
   }
   return filas;
}

// En orden inverso a la creación: si se borrara primero el arreglo, se perderían las filas.
void Grafo::liberarMatriz(int** filas, int tamanio) const
{
   for (int i = 0; i < tamanio; i++)
   {
      delete[] *(filas + i);
   }
   delete[] filas;
}

// Crea arreglos del doble de tamaño, copia lo que había y libera los viejos.
void Grafo::crecer(void)
{
   int nuevaCapacidad = capacidad * 2;
   std::string* nuevosNombres = new std::string[nuevaCapacidad];
   int** nuevaMatriz = crearMatriz(nuevaCapacidad);   // las casillas nuevas quedan en cero

   for (int i = 0; i < cantidad; i++)
   {
      *(nuevosNombres + i) = *(nombres + i);
      for (int j = 0; j < cantidad; j++)
      {
         *(*(nuevaMatriz + i) + j) = *(*(matriz + i) + j);
      }
   }

   liberarMatriz(matriz, capacidad);
   delete[] nombres;
   matriz = nuevaMatriz;
   nombres = nuevosNombres;
   capacidad = nuevaCapacidad;
}

// BFS con una cola hecha con un arreglo. El propio arreglo orden hace de cola: se agrega por el
// final (visitados) y se atiende por el frente, y al terminar queda el orden de visita completo.
int Grafo::recorrerAnchura(int origen, int* orden, int* previo) const
{
   bool* visitado = new bool[cantidad];
   for (int i = 0; i < cantidad; i++)
   {
      *(visitado + i) = false;
      *(previo + i) = -1;
   }

   int frente = 0;      // siguiente vértice de la cola por atender
   int visitados = 0;   // final de la cola
   *(orden + visitados) = origen;
   visitados++;
   *(visitado + origen) = true;

   while (frente < visitados)   // mientras queden vértices por atender
   {
      int actual = *(orden + frente);
      frente++;

      // Se encolan sus vecinos no visitados. Se marcan al encolarlos (no al atenderlos) para que
      // dos vértices que comparten un vecino no lo pongan dos veces en la cola
      for (int j = 0; j < cantidad; j++)
      {
         if (existeArista(actual, j) && !*(visitado + j))
         {
            *(visitado + j) = true;
            *(previo + j) = actual;   // se llegó a j desde actual
            *(orden + visitados) = j;
            visitados++;
         }
      }
   }
   delete[] visitado;
   return visitados;
}

// Agregado en el paso 39. Igual que dfsRecursivo: las llamadas recursivas hacen de pila.
void Grafo::marcarGrupo(int vertice, int grupo, int* grupos) const
{
   *(grupos + vertice) = grupo;   // marcado: ya pertenece a este grupo
   for (int j = 0; j < cantidad; j++)
   {
      if (existeArista(vertice, j) && *(grupos + j) == -1)
      {
         marcarGrupo(j, grupo, grupos);
      }
   }
}

// Las llamadas recursivas hacen de pila: al acabar los vecinos de uno se vuelve al anterior.
void Grafo::dfsRecursivo(int vertice, bool* visitado, std::string& texto) const
{
   *(visitado + vertice) = true;
   if (!texto.empty())
   {
      texto += ", ";
   }
   texto += *(nombres + vertice);

   for (int j = 0; j < cantidad; j++)
   {
      if (existeArista(vertice, j) && !*(visitado + j))
      {
         dfsRecursivo(j, visitado, texto);
      }
   }
}
