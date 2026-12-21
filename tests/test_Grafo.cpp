// Archivo: test_Grafo.cpp
// Pruebas de unidad de la clase Grafo: vértices, aristas, recorridos, caminos, grupos,
// crecimiento de la matriz e impresión.

#include "doctest.h"
#include "Grafo.h"
#include <iostream>
#include <sstream>
#include <string>

// Clase auxiliar de prueba que redirige std::cout a un buffer mientras existe.
class CapturaSalidaGrafo
{
public:
   // Guarda el buffer original de std::cout y lo reemplaza por el interno.
   CapturaSalidaGrafo() : original(std::cout.rdbuf(buffer.rdbuf())) {}

   // Devuelve std::cout a su buffer original.
   ~CapturaSalidaGrafo()
   {
      std::cout.rdbuf(original);
   }

   // Devuelve lo que se imprimió mientras la captura estuvo activa.
   std::string texto(void) const
   {
      return buffer.str();
   }

private:
   std::ostringstream buffer;   // destino temporal de la salida
   std::streambuf* original;    // buffer original de std::cout (no es dueño)
};

// Clase auxiliar de prueba: arma el grafo de ejemplo del paso 25.
class DatosGrafo
{
public:
   // Juan (1710) en A-101 y C-301, Ana (0926) en C-301 y B-201, Luis (0502) en B-201 y Rosa (0104) en
   // A-102. Los vértices se agregan en el orden en que los encontraría el sistema.
   static Grafo* crear(void)
   {
      Grafo* grafo = new Grafo();
      std::string nombres[8] = {"1710034065", "A-101", "C-301", "0926687856",
                                "B-201", "0502341175", "0104553219", "A-102"};
      for (int i = 0; i < 8; i++)
      {
         grafo->agregarVertice(*(nombres + i));
      }
      grafo->agregarArista("1710034065", "A-101");
      grafo->agregarArista("1710034065", "C-301");
      grafo->agregarArista("0926687856", "C-301");
      grafo->agregarArista("0926687856", "B-201");
      grafo->agregarArista("0502341175", "B-201");
      grafo->agregarArista("0104553219", "A-102");
      return grafo;
   }
};

// Verifica que un grafo nuevo no tenga vértices ni grupos y que las consultas no fallen.
TEST_CASE("Grafo_constructor_vacio")
{
   Grafo* grafo = new Grafo();
   CHECK(grafo->getCantidad() == 0);
   CHECK(grafo->contarGrupos() == 0);
   CHECK(grafo->bfs("A-101") == "");
   CHECK(grafo->dfs("A-101") == "");
   CHECK(grafo->camino("A-101", "B-201") == "");
   CHECK_NOTHROW(delete grafo);
}

// Verifica que cada vértice nuevo reciba el índice siguiente, que repetir un nombre devuelva el índice
// que ya tenía y que el nombre vacío se rechace con -1.
TEST_CASE("Grafo_agregarVertice_sinDuplicados")
{
   Grafo* grafo = new Grafo();
   CHECK(grafo->agregarVertice("1710034065") == 0);
   CHECK(grafo->agregarVertice("A-101") == 1);
   CHECK(grafo->agregarVertice("1710034065") == 0);
   CHECK(grafo->agregarVertice("") == -1);
   CHECK(grafo->getCantidad() == 2);
   delete grafo;
}

// Verifica indiceDe y getNombre con datos existentes, inexistentes y fuera de rango.
TEST_CASE("Grafo_indiceDeYGetNombre_casos")
{
   Grafo* grafo = DatosGrafo::crear();
   CHECK(grafo->indiceDe("C-301") == 2);
   CHECK(grafo->indiceDe("B-999") == -1);
   CHECK(grafo->getNombre(0) == "1710034065");
   CHECK(grafo->getNombre(7) == "A-102");
   CHECK(grafo->getNombre(-1) == "");
   CHECK(grafo->getNombre(8) == "");
   delete grafo;
}

// Verifica que la arista valga en los dos sentidos (grafo no dirigido) y se vea por nombre y por índice.
TEST_CASE("Grafo_agregarArista_simetrica")
{
   Grafo* grafo = new Grafo();
   grafo->agregarVertice("1710034065");
   grafo->agregarVertice("A-101");
   CHECK_FALSE(grafo->existeArista("1710034065", "A-101"));
   CHECK(grafo->agregarArista("1710034065", "A-101"));
   CHECK(grafo->existeArista("1710034065", "A-101"));
   CHECK(grafo->existeArista("A-101", "1710034065"));
   CHECK(grafo->existeArista(0, 1));
   CHECK(grafo->existeArista(1, 0));
   CHECK(grafo->agregarArista("1710034065", "A-101"));   // repetirla no cambia nada
   delete grafo;
}

// Verifica los rechazos: vértice inexistente y arista de un vértice consigo mismo; y que consultar
// índices fuera de rango devuelva false.
TEST_CASE("Grafo_agregarArista_rechazos")
{
   Grafo* grafo = new Grafo();
   grafo->agregarVertice("A-101");
   CHECK_FALSE(grafo->agregarArista("A-101", "B-201"));
   CHECK_FALSE(grafo->agregarArista("B-201", "A-101"));
   CHECK_FALSE(grafo->agregarArista("A-101", "A-101"));
   CHECK_FALSE(grafo->existeArista(0, 0));
   CHECK_FALSE(grafo->existeArista(0, 1));
   CHECK_FALSE(grafo->existeArista(-1, 0));
   delete grafo;
}

// Verifica la anchura desde C-301: primero sus dos profesores, después las otras aulas de ellos y al
// final Luis. Rosa y A-102 no aparecen porque están en otro grupo.
TEST_CASE("Grafo_bfs_porNiveles")
{
   Grafo* grafo = DatosGrafo::crear();
   CHECK(grafo->bfs("C-301") == "C-301, 1710034065, 0926687856, A-101, B-201, 0502341175");
   CHECK(grafo->bfs("B-999") == "");
   delete grafo;
}

// Verifica la profundidad desde C-301: agota el lado de Juan (A-101) antes de pasar al de Ana.
TEST_CASE("Grafo_dfs_profundidad")
{
   Grafo* grafo = DatosGrafo::crear();
   CHECK(grafo->dfs("C-301") == "C-301, 1710034065, A-101, 0926687856, B-201, 0502341175");
   CHECK(grafo->dfs("B-999") == "");
   delete grafo;
}

// Verifica el camino de Juan a Luis (pasa por C-301, Ana y B-201), el de un vértice a sí mismo, la
// falta de camino hacia otro grupo y los vértices inexistentes.
TEST_CASE("Grafo_camino_casos")
{
   Grafo* grafo = DatosGrafo::crear();
   CHECK(grafo->camino("1710034065", "0502341175")
         == "1710034065 -> C-301 -> 0926687856 -> B-201 -> 0502341175");
   CHECK(grafo->camino("C-301", "C-301") == "C-301");
   CHECK(grafo->camino("1710034065", "A-102") == "");
   CHECK(grafo->camino("1710034065", "B-999") == "");
   CHECK(grafo->camino("B-999", "1710034065") == "");
   delete grafo;
}

// Verifica los grupos: Juan, Ana y Luis están conectados por aulas y Rosa está aparte. Un vértice sin
// aristas cuenta como un grupo más.
TEST_CASE("Grafo_contarGrupos_conAislado")
{
   Grafo* grafo = DatosGrafo::crear();
   CHECK(grafo->contarGrupos() == 2);
   grafo->agregarVertice("E-500");
   CHECK(grafo->contarGrupos() == 3);
   delete grafo;
}

// Verifica que pasar de 8 vértices (la capacidad inicial) conserve los nombres y las aristas, y que las
// casillas nuevas empiecen sin conexión. Con 20 vértices la capacidad crece dos veces.
TEST_CASE("Grafo_crecer_conservaTodo")
{
   Grafo* grafo = DatosGrafo::crear();
   for (int i = 0; i < 12; i++)
   {
      CHECK(grafo->agregarVertice("D-" + std::to_string(100 + i)) == 8 + i);
   }
   CHECK(grafo->getCantidad() == 20);
   CHECK(grafo->bfs("C-301") == "C-301, 1710034065, 0926687856, A-101, B-201, 0502341175");
   CHECK(grafo->getNombre(7) == "A-102");
   CHECK_FALSE(grafo->existeArista("D-111", "C-301"));
   CHECK(grafo->agregarArista("D-111", "C-301"));
   CHECK(grafo->existeArista("C-301", "D-111"));
   delete grafo;
}

// Verifica la matriz impresa (formato del paso 47): vértices numerados desde 1, celdas de un carácter
// ("1" o "·") simétricas, solo la fila de unidades en el encabezado (ninguna columna llega a 10) y la
// leyenda "N = nombre" debajo, en dos columnas de 36. El grafo vacío lo avisa.
TEST_CASE("Grafo_mostrarMatriz_formato")
{
   Grafo* grafo = new Grafo();
   std::string vacio;
   std::string impreso;
   {
      CapturaSalidaGrafo captura;
      grafo->mostrarMatriz();
      vacio = captura.texto();
   }
   grafo->agregarVertice("1710034065");
   grafo->agregarVertice("C-301");
   grafo->agregarArista("1710034065", "C-301");
   {
      CapturaSalidaGrafo captura;
      grafo->mostrarMatriz();
      impreso = captura.texto();
   }
   CHECK(vacio == "(grafo vacío)\n");
   CHECK(impreso == "    12\n"
                    " 1  ·1\n"
                    " 2  1·\n"
                    "\n"
                    " 1 = 1710034065                      2 = C-301\n");
   delete grafo;
}

// Clase auxiliar de prueba (paso 47): mide lo que ocupa en pantalla cada línea de un texto y arma grafos
// grandes para probar el ancho de la matriz.
class MedidaMatriz
{
public:
   // Devuelve cuántas columnas ocupa la línea más larga del texto. En UTF-8 cada carácter empieza con un
   // byte que NO es de continuación (los de continuación son 10xxxxxx, de 0x80 a 0xBF), así que "·"
   // (2 bytes) y "ó" cuentan como una sola columna.
   static int anchoMaximo(const std::string& texto)
   {
      int maximo = 0;
      int actual = 0;
      for (std::string::size_type i = 0; i < texto.size(); i++)
      {
         unsigned char byte = static_cast<unsigned char>(texto[i]);
         if (byte == '\n')
         {
            actual = 0;   // empieza otra línea
         }
         else if (byte < 0x80 || byte > 0xBF)
         {
            actual++;     // primer byte de un carácter
            if (actual > maximo)
            {
               maximo = actual;
            }
         }
      }
      return maximo;
   }

   // Crea un grafo con cantidad vértices con nombre de cédula (10 caracteres, lo más ancho del sistema)
   // y une cada vértice con el siguiente, en cadena. Quien llama lo libera.
   static Grafo* cadena(int cantidad)
   {
      Grafo* grafo = new Grafo();
      for (int i = 0; i < cantidad; i++)
      {
         grafo->agregarVertice(std::to_string(1700000000 + i));
         if (i > 0)
         {
            grafo->agregarArista(std::to_string(1700000000 + i - 1), std::to_string(1700000000 + i));
         }
      }
      return grafo;
   }

   // Captura lo que imprime mostrarMatriz.
   static std::string matriz(const Grafo* grafo)
   {
      CapturaSalidaGrafo captura;
      grafo->mostrarMatriz();
      return captura.texto();
   }
};

// Verifica el encabezado en dos filas con 12 vértices: arriba las decenas (en blanco del 1 al 9) y
// abajo las unidades, con un espacio entre la columna 10 y la 11. También la primera y la última fila
// (la cadena une 1-2 y 11-12) y la leyenda: 6 filas, con el 1 a la izquierda y el 7 a la derecha.
TEST_CASE("Grafo_mostrarMatriz_encabezadoDosFilas")
{
   Grafo* grafo = MedidaMatriz::cadena(12);
   std::string impreso = MedidaMatriz::matriz(grafo);
   CHECK(impreso.find("             1 11\n"
                      "    1234567890 12\n"
                      " 1  ·1········ ··\n") == 0);
   CHECK(impreso.find("12  ·········· 1·\n") != std::string::npos);
   CHECK(impreso.find(" 1 = 1700000000                      7 = 1700000006\n") != std::string::npos);
   CHECK(impreso.find(" 6 = 1700000005                     12 = 1700000011\n") != std::string::npos);
   delete grafo;
}

// Verifica la leyenda con una cantidad impar (3 vértices): la columna izquierda lleva uno más y la
// última fila no tiene pareja ni espacios al final.
TEST_CASE("Grafo_mostrarMatriz_leyendaImpar")
{
   Grafo* grafo = MedidaMatriz::cadena(3);
   std::string impreso = MedidaMatriz::matriz(grafo);
   CHECK(impreso.find(" 1 = 1700000000                      3 = 1700000002\n"
                      " 2 = 1700000001\n") != std::string::npos);
   delete grafo;
}

// Verifica el límite de 40 vértices: un solo bloque (sin "Columnas"), la columna 40 en el encabezado y
// ninguna línea más ancha que 72 columnas.
TEST_CASE("Grafo_mostrarMatriz_cuarentaVerticesEntraEn72")
{
   Grafo* grafo = MedidaMatriz::cadena(40);
   std::string impreso = MedidaMatriz::matriz(grafo);
   CHECK(impreso.find("Columnas") == std::string::npos);
   CHECK(impreso.find("    1234567890 1234567890 1234567890 1234567890\n") != std::string::npos);
   CHECK(impreso.find("40  ·········· ·········· ·········· ········1·\n") != std::string::npos);
   CHECK(MedidaMatriz::anchoMaximo(impreso) <= 72);
   delete grafo;
}

// Verifica que con 45 vértices la matriz se parta en dos bloques de columnas (1 a 40 y 41 a 45), que
// cada bloque tenga todas las filas, que el segundo encabezado diga 41 a 45 y que todo entre en 72.
TEST_CASE("Grafo_mostrarMatriz_masDe40EnBloques")
{
   Grafo* grafo = MedidaMatriz::cadena(45);
   std::string impreso = MedidaMatriz::matriz(grafo);
   CHECK(impreso.find("Columnas 1 a 40:\n") == 0);
   CHECK(impreso.find("\nColumnas 41 a 45:\n"
                      "    44444\n"
                      "    12345\n"
                      " 1  ·····\n") != std::string::npos);
   CHECK(impreso.find("45  ···1·\n") != std::string::npos);   // la 45 se une solo con la 44
   CHECK(MedidaMatriz::anchoMaximo(impreso) <= 72);
   delete grafo;
}

// Verifica la lista de conexiones con ramas Unicode y con ramas ASCII, incluido un vértice aislado.
TEST_CASE("Grafo_imprimir_ramasUnicodeYAscii")
{
   Grafo* grafo = new Grafo();
   std::string vacio;
   std::string unicode;
   std::string ascii;
   {
      CapturaSalidaGrafo captura;
      grafo->imprimir();
      vacio = captura.texto();
   }
   grafo->agregarVertice("1710034065");
   grafo->agregarVertice("A-101");
   grafo->agregarVertice("C-301");
   grafo->agregarVertice("0926687856");
   grafo->agregarArista("1710034065", "A-101");
   grafo->agregarArista("1710034065", "C-301");
   {
      CapturaSalidaGrafo captura;
      grafo->imprimir();
      unicode = captura.texto();
   }
   {
      CapturaSalidaGrafo captura;
      grafo->imprimir(false);
      ascii = captura.texto();
   }
   CHECK(vacio == "(grafo vacío)\n");
   CHECK(unicode == "1710034065\n├── A-101\n└── C-301\n"
                    "A-101\n└── 1710034065\n"
                    "C-301\n└── 1710034065\n"
                    "0926687856\n    (sin conexiones)\n");
   CHECK(ascii == "1710034065\n|-- A-101\n`-- C-301\n"
                  "A-101\n`-- 1710034065\n"
                  "C-301\n`-- 1710034065\n"
                  "0926687856\n    (sin conexiones)\n");
   delete grafo;
}

// ---------------------------------------------------------------------
// Datos para la ventana (hito 20, decisión 54)
// ---------------------------------------------------------------------

// Verifica que un grafo vacío no tenga aristas y que obtenerNombres y obtenerAristas no escriban nada
// (los arreglos conservan su valor inicial).
TEST_CASE("Grafo_datosVentana_grafoVacio")
{
   Grafo* grafo = new Grafo();
   std::string nombre[1] = {"sin tocar"};
   int origen[1] = {-5};
   int destino[1] = {-5};
   grafo->obtenerNombres(nombre);
   grafo->obtenerAristas(origen, destino);
   CHECK(grafo->contarAristas() == 0);
   CHECK(nombre[0] == "sin tocar");
   CHECK(origen[0] == -5);
   CHECK(destino[0] == -5);
   delete grafo;
}

// Verifica que obtenerNombres copie los nombres en el orden de los índices.
TEST_CASE("Grafo_obtenerNombres_ordenDeIndices")
{
   Grafo* grafo = new Grafo();
   grafo->agregarVertice("1710034065");
   grafo->agregarVertice("A-101");
   grafo->agregarVertice("C-301");
   std::string* nombres = new std::string[3];
   grafo->obtenerNombres(nombres);
   CHECK(*(nombres + 0) == "1710034065");
   CHECK(*(nombres + 1) == "A-101");
   CHECK(*(nombres + 2) == "C-301");
   delete[] nombres;
   delete grafo;
}

// Verifica que cada arista se cuente y se copie una sola vez aunque la matriz la marque en las dos
// casillas simétricas, con el índice menor como origen, y que un vértice aislado no agregue aristas.
// Aristas: 1710–A-101 (0,1), 1710–C-301 (0,2), 0926–C-301 (3,2) que sale como (2,3). 0104 queda aislado.
TEST_CASE("Grafo_contarYObtenerAristas_unaVezCadaUna")
{
   Grafo* grafo = new Grafo();
   grafo->agregarVertice("1710034065");
   grafo->agregarVertice("A-101");
   grafo->agregarVertice("C-301");
   grafo->agregarVertice("0926687856");
   grafo->agregarVertice("0104553219");
   grafo->agregarArista("1710034065", "A-101");
   grafo->agregarArista("1710034065", "C-301");
   grafo->agregarArista("0926687856", "C-301");
   grafo->agregarArista("C-301", "0926687856");   // repetida al revés: no crea otra arista

   int total = grafo->contarAristas();
   REQUIRE(total == 3);
   int* origenes = new int[total];
   int* destinos = new int[total];
   grafo->obtenerAristas(origenes, destinos);
   // Se recorren por filas: primero las de 0, luego las de 2
   CHECK(*(origenes + 0) == 0);
   CHECK(*(destinos + 0) == 1);
   CHECK(*(origenes + 1) == 0);
   CHECK(*(destinos + 1) == 2);
   CHECK(*(origenes + 2) == 2);
   CHECK(*(destinos + 2) == 3);
   delete[] origenes;
   delete[] destinos;
   delete grafo;
}

// ---------------------------------------------------------------------
// Grupos y niveles para la ventana interactiva (paso 39)
// ---------------------------------------------------------------------

// Verifica obtenerGrupos: Juan, Ana, Luis y sus aulas (índices 0 a 5) forman el grupo 0, que es el primero
// que encuentra el DFS; Rosa y A-102 (6 y 7) el grupo 1. Un vértice aislado nuevo es el grupo 2.
TEST_CASE("Grafo_obtenerGrupos_numeraPorOrden")
{
   Grafo* grafo = DatosGrafo::crear();
   grafo->agregarVertice("E-500");
   int grupos[9];
   grafo->obtenerGrupos(grupos);
   bool primerGrupo = true;
   for (int i = 0; i < 6; i++)
   {
      primerGrupo = primerGrupo && *(grupos + i) == 0;
   }
   CHECK(primerGrupo);
   CHECK(*(grupos + 6) == 1);
   CHECK(*(grupos + 7) == 1);
   CHECK(*(grupos + 8) == 2);
   delete grafo;
}

// Verifica que con el grafo vacío obtenerGrupos no escriba nada.
TEST_CASE("Grafo_obtenerGrupos_vacio")
{
   Grafo* grafo = new Grafo();
   int grupos[1] = {-5};
   grafo->obtenerGrupos(grupos);
   CHECK(grupos[0] == -5);
   delete grafo;
}

// Verifica obtenerNiveles desde C-301 (índice 2): C-301 nivel 0; Juan y Ana nivel 1; A-101 y B-201 nivel 2;
// Luis nivel 3; Rosa y A-102 no se alcanzan (-1). Son los niveles que pintaría la ventana.
TEST_CASE("Grafo_obtenerNiveles_desdeC301")
{
   Grafo* grafo = DatosGrafo::crear();
   int niveles[8];
   grafo->obtenerNiveles(2, niveles);
   CHECK(*(niveles + 2) == 0);
   CHECK(*(niveles + 0) == 1);
   CHECK(*(niveles + 3) == 1);
   CHECK(*(niveles + 1) == 2);
   CHECK(*(niveles + 4) == 2);
   CHECK(*(niveles + 5) == 3);
   CHECK(*(niveles + 6) == -1);
   CHECK(*(niveles + 7) == -1);
   delete grafo;
}

// Verifica los límites de obtenerNiveles: un origen negativo o fuera de rango deja todos en -1, y un vértice
// aislado solo se alcanza a sí mismo.
TEST_CASE("Grafo_obtenerNiveles_origenInvalidoYAislado")
{
   Grafo* grafo = DatosGrafo::crear();
   int niveles[9];
   grafo->obtenerNiveles(-1, niveles);
   CHECK(*(niveles + 0) == -1);
   CHECK(*(niveles + 7) == -1);
   grafo->obtenerNiveles(8, niveles);
   CHECK(*(niveles + 2) == -1);
   grafo->agregarVertice("E-500");
   grafo->obtenerNiveles(8, niveles);
   CHECK(*(niveles + 8) == 0);
   CHECK(*(niveles + 0) == -1);
   delete grafo;
}
