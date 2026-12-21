// Archivo: VentanaGrafica.h
// Contiene la declaración de la clase VentanaGrafica, que dibuja el árbol, el trie (paso 45) y el grafo en una
// ventana de Windows y lee el nombre de la tarjeta gráfica (decisiones 51, 52 y 54). Paso 46: nítida en
// pantallas de alta resolución (todo se escala con los puntos por pulgada de la ventana).

#if !defined(__Proyecto_VentanaGrafica_h)
#define __Proyecto_VentanaGrafica_h

#include <string>

// Clase VentanaGrafica
// Responsabilidad: todo lo gráfico del programa. Averigua la tarjeta gráfica para elegir el modo de dibujo
// (avanzado: colores y doble búfer; básico: blanco y negro) y abre una ventana que se adapta a su tamaño.
// No conoce las estructuras del sistema: recibe los datos ya extraídos (textos, niveles, padres, aristas),
// así puede dibujar sin depender del árbol ni del grafo.
// Solo src/VentanaGrafica.cpp incluye <windows.h>; fuera de Windows las ventanas no hacen nada.
class VentanaGrafica
{
public:
   // Crea la ventana en modo básico y sin datos. La tarjeta se consulta aparte, con detectarTarjeta().
   // Paso 46: también le avisa a Windows que el programa dibuja según la resolución de cada monitor, para que
   // no estire las ventanas (se verían borrosas). Se crea una sola vez, al iniciar el programa.
   VentanaGrafica();

   // No libera nada: los arreglos que recibe son de quien llama.
   ~VentanaGrafica();

   // Averigua el nombre de la tarjeta gráfica (PowerShell y, de respaldo, wmic) y elige el modo de dibujo.
   // Devuelve el nombre (varios separados por " / "), o "" si no se pudo leer (queda el modo básico).
   // Ejecuta comandos de Windows: se llama una sola vez, al iniciar el programa.
   std::string detectarTarjeta(void);

   // Devuelve true si está en modo avanzado (colores en la ventana y ramas Unicode en la consola).
   bool getModoAvanzado(void) const;

   // Cambia el modo de dibujo (true = avanzado).
   void setModoAvanzado(bool avanzado);

   // Abre la ventana con el árbol y no vuelve hasta que el usuario la cierra.
   // Recibe, para cada uno de los total nodos en inorden: su clave, su nivel (0 = raíz) y la posición de su
   // padre en esos mismos arreglos (-1 para la raíz). altura es la cantidad de niveles.
   // Solo lee los arreglos mientras la ventana está abierta; no los guarda ni los libera.
   // Con total menor que 1 (o fuera de Windows) vuelve enseguida sin abrir nada.
   // Paso 48: camino son las totalCamino claves que comparó la búsqueda de la cédula buscada, en orden, como
   // las entrega ArbolBinario::obtenerCamino. Si totalCamino es mayor que 0, arriba se escribe «Búsqueda de
   // <cédula>: N comparaciones» y se resalta el camino: los nodos comparados en naranja, el último en verde si
   // es la cédula buscada o en rojo si no existe (en blanco y negro: bordes gruesos y el último relleno de
   // negro), y las ramas que los unen más gruesas. Sin camino (por defecto) dibuja el árbol como antes.
   // Tampoco guarda ni libera camino.
   void mostrarArbol(const std::string* claves, const int* niveles, const int* padres, int total, int altura,
                     const std::string* camino = nullptr, int totalCamino = 0, std::string buscada = "");

   // Agregado en el paso 45 (paso 46: de izquierda a derecha): abre la ventana con el trie de cédulas y no vuelve
   // hasta que el usuario la cierra. Recibe los total nodos del dibujo en preorden, como los entrega
   // Trie::obtenerNodos: los dígitos de cada uno, la clave completa si ahí termina una ("" si no) y la posición de
   // su padre (-1 la raíz). La raíz va a la izquierda, cada nivel en una columna hacia la derecha y cada hoja en su
   // propia fila, de arriba hacia abajo en ese orden, que es el del radix; la caja de cada hoja dice su cédula
   // completa. No guarda ni libera los arreglos.
   // Con total menor que 1 (o fuera de Windows) vuelve enseguida sin abrir nada.
   void mostrarTrie(const std::string* etiquetas, const std::string* claves, const int* padres, int total);

   // Abre la ventana con el grafo y no vuelve hasta que el usuario la cierra.
   // Recibe los nombres de los totalVertices vértices y totalAristas aristas, cada una como el par
   // (origenes[i], destinos[i]) de posiciones en nombres. Cada vértice va a su columna según columnaDe
   // (profesor, NRC o aula). Paso 39 (ventana interactiva): grupos tiene el grupo DFS de cada vértice y
   // nivelesBfs, una fila por vértice con el nivel BFS de cada uno desde él (-1 si no se alcanza).
   // Al abrir se ve cada grupo de un color; un clic en un vértice resalta lo que alcanza su BFS y un clic
   // en el fondo vuelve a los grupos. No calcula recorridos ni guarda ni libera los arreglos.
   // Con totalVertices menor que 1 (o fuera de Windows) vuelve enseguida sin abrir nada.
   void mostrarGrafo(const std::string* nombres, int totalVertices, const int* origenes, const int* destinos,
                     int totalAristas, const int* grupos, const int* const* nivelesBfs);

   // --- Cálculos sin Windows (públicos y static para poder probarlos) ---

   // Devuelve true si el nombre de la tarjeta contiene NVIDIA, AMD o RADEON (sin distinguir mayúsculas):
   // con ellas se usa el modo avanzado. Con cualquier otro nombre, o "", devuelve false.
   static bool esModoAvanzado(std::string tarjeta);

   // Divide un área de ese tamaño (menos un margen a cada lado) en total partes iguales y devuelve el
   // centro de la parte indice (desde 0), en píxeles. Como es una proporción del tamaño, el dibujo se
   // adapta solo cuando la ventana cambia. Si total es menor que 1 devuelve el centro del área.
   static int posicionEnArea(int indice, int total, int tamano, int margen);

   // Agregado en el paso 46: convierte una medida pensada para una pantalla normal (96 puntos por pulgada) a la
   // de una pantalla con dpi puntos por pulgada, redondeando: con 144 (escala 150 %), 10 píxeles pasan a 15.
   // Con dpi menor que 1 devuelve el valor sin cambios.
   static int escalarPorDpi(int valor, int dpi);

   // Devuelve el alto de letra en píxeles (entre 8 y 22) con el que un texto de esa cantidad de letras
   // cabe en una celda de anchoCelda x altoCelda. Paso 46: los límites 8 y 22 se escalan con dpi.
   static int tamanoLetra(int anchoCelda, int altoCelda, int letras, int dpi = 96);

   // Agregado en el paso 34b: devuelve el alto de letra (entre 10 y 24) de un título de esa cantidad de
   // letras en una ventana de ancho x alto. Crece y se achica con la ventana: es la menor entre la letra
   // con la que el título cabe a lo ancho (dejando 20 píxeles de margen) y un veinteavo del alto.
   // Paso 46: el margen y los límites 10 y 24 se escalan con dpi.
   static int letraTitulo(int ancho, int alto, int letras, int dpi = 96);

   // Agregado en el paso 34b: devuelve la mitad del ancho, en píxeles, de la caja que dibuja dibujarCaja
   // para un texto de esa cantidad de letras con ese alto de letra (0.6 de letra por carácter más el borde).
   // Sirve para dejar margen suficiente y que ninguna caja quede cortada en el borde de la ventana.
   static int medioAnchoCaja(int letra, int letras);

   // Agregado en el paso 45 (paso 46: antes se llamaba columnasTrie, porque las hojas iban en columnas): fila de
   // cada nodo del trie. Las hojas (nodos que no son padre de nadie) reciben filas seguidas 0, 1, 2... en el orden
   // de los arreglos (preorden) y cada nodo queda en el medio de su primera y su última hoja. Como ese medio puede
   // caer entre dos filas, en medios[i] se deja la SUMA de las dos (el doble del medio, siempre un entero): una
   // hoja k vale 2k. padres está en preorden (cada padre antes que sus hijos); medios es de quien llama, con lugar
   // para total enteros. Devuelve la cantidad de hojas (0 si total es menor que 1).
   static int filasTrie(const int* padres, int total, int* medios);

   // Agregado en el paso 46: columna de cada nodo del trie: la raíz en la 0 y cada nodo en la siguiente a la de
   // su padre, así toda línea une columnas vecinas y ninguna atraviesa el dibujo. Una hoja queda en la columna
   // donde empiezan sus dígitos, no al final. padres está en preorden; columnas es de quien llama, con lugar para
   // total enteros. Devuelve cuántas columnas se usan (0 si total es menor que 1).
   static int columnasTrie(const int* padres, int total, int* columnas);

   // Agregado en el paso 39: columna del grafo en la que va un vértice según su nombre: 0 si es una cédula
   // válida (profesor), 1 si empieza con "NRC " (NRC) y 2 en cualquier otro caso (aula).
   static int columnaDe(std::string nombre);

   // Agregado en el paso 39: devuelve true si el punto (px, py) cae dentro de la caja que dibujarCaja hace
   // centrada en (x, y) para un texto de esa cantidad de letras con ese alto de letra (bordes incluidos).
   // Sirve para saber en qué vértice se hizo clic.
   static bool puntoEnCaja(int px, int py, int x, int y, int letra, int letras);

   // Agregado en el paso 39: color (como lo arma RGB de Windows: rojo + verde * 256 + azul * 65536) con el
   // que se pinta el grupo número grupo. Hay 8 colores distintos que se repiten desde el grupo 8. Un grupo
   // negativo da gris.
   static unsigned long colorGrupo(int grupo);

   // Agregado en el paso 48: devuelve en qué lugar del camino de búsqueda está la clave (0 = la primera
   // comparada, la raíz), o -1 si la búsqueda no la comparó (o el camino es nullptr o está vacío).
   static int lugarEnCamino(std::string clave, const std::string* camino, int totalCamino);

   // Agregado en el paso 48: texto de arriba de la ventana del árbol:
   // «Búsqueda de 1710034065: 3 comparaciones (encontrada)» o «... (no registrada)», con «1 comparación»
   // en singular.
   static std::string textoBusqueda(std::string buscada, int comparaciones, bool encontrada);

private:
   // Ejecuta la consulta de la tarjeta, que deja el resultado en un archivo temporal, lo lee y lo borra.
   // Fuera de Windows devuelve "".
   static std::string leerTarjetaGrafica(void);

   // Agregado en el paso 46: le avisa a Windows que el programa dibuja según los puntos por pulgada de cada
   // monitor (PER_MONITOR_AWARE_V2; en un Windows anterior a esa opción, SetProcessDPIAware). Fuera de Windows
   // no hace nada.
   static void declararDpi(void);

   // Agregado en el paso 46 (solo Windows): puntos por pulgada del monitor donde está la ventana (96 = 100 %).
   static int dpiDeVentana(void* ventana);

   // Agregado en el paso 46: escalarPorDpi con los puntos por pulgada de la ventana abierta.
   int escalar(int valor) const;

   // Los métodos siguientes están solo en Windows. Los parámetros ventana y contexto son tipos de Windows
   // (HWND y HDC); aquí se declaran como void* para no incluir <windows.h> en este archivo.

   // Crea la ventana con el dibujo actual y atiende sus mensajes hasta que se cierra.
   void abrir(void);

   // Dibuja el contenido según el tamaño actual de la ventana. Windows lo pide al mostrarla y cada vez
   // que cambia de tamaño.
   void pintar(void* ventana) const;

   // Dibuja el fondo, el título y el árbol o el grafo en un área de ancho x alto píxeles.
   void dibujarContenido(void* contexto, int ancho, int alto) const;

   // Dibuja el árbol con los datos recibidos en mostrarArbol.
   void dibujarArbol(void* contexto, int ancho, int alto) const;

   // Agregado en el paso 45 (paso 46: de izquierda a derecha): dibuja el trie con los datos recibidos en
   // mostrarTrie: la raíz a la izquierda, una columna por nivel (columnasTrie) y una fila por hoja (filasTrie),
   // con líneas en escalón entre columnas vecinas. La caja de cada hoja dice su cédula completa.
   void dibujarTrie(void* contexto, int ancho, int alto) const;

   // Dibuja el grafo en tres columnas (profesores, NRC, aulas) y una línea por cada arista. Sin vértice
   // elegido pinta cada grupo de un color; con uno elegido resalta lo que alcanza su BFS (paso 39).
   void dibujarGrafo(void* contexto, int ancho, int alto) const;

   // Agregado en el paso 39: calcula, para una ventana de ancho x alto, el centro (xs[i], ys[i]) de la caja de
   // cada vértice, el alto de letra de las cajas y la posición y la letra de los nombres de las columnas.
   // Cada arista profesor–aula (clase sin NRC) recibe además su propio lugar en la columna NRC, en
   // (xsMarca[k], ysMarca[k]), donde se escribe «sin NRC» (no es un vértice: así la línea no cruza la caja de
   // otro NRC). xs e ys son de quien llama, con lugar para totalTextos enteros, y xsMarca e ysMarca para
   // totalAristas, o nullptr si no se necesitan. Lo usan el dibujo y el clic, así ven las cajas en el mismo lugar.
   void calcularPosiciones(int ancho, int alto, int* xs, int* ys, int* xsMarca, int* ysMarca, int& letra,
                           int& yColumnas, int& letraColumna) const;

   // Agregado en el paso 39: atiende un clic en (px, py): si cae en la caja de un vértice, lo elige
   // (seleccionado); si cae en el fondo, vuelve a la vista de grupos (seleccionado = -1).
   void seleccionarEn(int px, int py, int ancho, int alto);

   // Dibuja una caja con texto centrada en (x, y). En modo básico ignora el color. grosorBorde (paso 39)
   // engruesa el borde para resaltar la caja también en blanco y negro. invertida (paso 40b): en modo básico,
   // caja rellena de negro con texto blanco, para que se distinga sin leer su etiqueta; en modo avanzado no cambia nada.
   void dibujarCaja(void* contexto, int x, int y, int letra, std::string texto,
                    unsigned long color, bool redondeada, int grosorBorde = 1, bool invertida = false) const;

   // Escribe un texto centrado en (x, y) con ese alto de letra y ese color. Si anchoMaximo es mayor que 0 y el
   // texto medido no cabe en ese ancho, reduce la letra de a 1 píxel hasta que quepa (mínimo LETRA_MINIMA),
   // así el texto se achica en vez de cortarse (paso 34b).
   void escribirTexto(void* contexto, int x, int y, int letra, std::string texto, unsigned long color,
                      int anchoMaximo) const;

   // Qué se dibuja en la ventana (sin enum, regla 3)
   static const int DIBUJO_ARBOL = 1;
   static const int DIBUJO_GRAFO = 2;
   static const int DIBUJO_TRIE = 3;   // paso 45

   // Paso 34b: la ventana no se puede achicar más que esto (WM_GETMINMAXINFO), para que el dibujo siga legible.
   // Como todas las medidas de este archivo, están pensadas para 96 puntos por pulgada y se escalan (paso 46)
   static const int ANCHO_MINIMO = 480;
   static const int ALTO_MINIMO = 360;
   // Letra más pequeña que se usa al reducir un texto para que quepa
   static const int LETRA_MINIMA = 8;
   // Paso 46: puntos por pulgada de una pantalla normal (escala 100 %), la base de todas las medidas
   static const int DPI_BASE = 96;
   // Letras de cada título (se cuentan letras, no bytes): los usan el título y el espacio que se reserva debajo
   static const int LETRAS_TITULO_ARBOL = 38;   // "Árbol binario de búsqueda (por cédula)"
   static const int LETRAS_TITULO_GRAFO = 32;   // "Grafo de profesores, NRC y aulas"
   static const int LETRAS_TITULO_TRIE = 36;    // "Trie de cédulas (ordenamiento radix)"
   // Columnas del grafo (paso 39), las que devuelve columnaDe
   static const int COLUMNA_PROFESOR = 0;
   static const int COLUMNA_NRC = 1;
   static const int COLUMNA_AULA = 2;

   bool modoAvanzado;        // true con tarjeta NVIDIA o AMD: colores, doble búfer y ramas Unicode
   int dibujoActual;         // lo que muestra la ventana: DIBUJO_ARBOL, DIBUJO_GRAFO o DIBUJO_TRIE
   int dpi;                  // paso 46: puntos por pulgada del monitor de la ventana abierta (96 = 100 %)

   // Datos del dibujo. Apuntan a arreglos de quien llamó (la ventana NO es su dueña) y solo valen
   // mientras mostrarArbol o mostrarGrafo están en ejecución; al volver quedan en nullptr.
   const std::string* textos;   // claves del árbol, dígitos de los nodos del trie o nombres de los vértices
   int totalTextos;             // cuántos textos hay
   const int* niveles;          // árbol: nivel de cada nodo
   const int* padres;           // árbol y trie: posición del padre de cada nodo (-1 la raíz)
   const std::string* clavesTrie;   // trie (paso 45): clave completa de cada nodo, "" si ahí no termina una
   int altura;                  // árbol: cantidad de niveles
   const int* origenes;         // grafo: primer vértice de cada arista
   const int* destinos;         // grafo: segundo vértice de cada arista
   int totalAristas;            // grafo: cuántas aristas hay
   const int* grupos;           // grafo (paso 39): grupo DFS de cada vértice
   const int* const* nivelesBfs;   // grafo (paso 39): fila i = nivel BFS de cada vértice desde el vértice i
   int seleccionado;            // grafo (paso 39): vértice elegido con un clic, o -1 (vista de grupos)
   const std::string* camino;   // árbol (paso 48): claves comparadas por la búsqueda, en orden (de quien llamó)
   int totalCamino;             // árbol (paso 48): cuántas claves tiene el camino (0 = sin búsqueda)
   std::string buscada;         // árbol (paso 48): cédula que se buscó
};

#endif
