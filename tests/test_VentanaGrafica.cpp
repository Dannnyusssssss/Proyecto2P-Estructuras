// Archivo: test_VentanaGrafica.cpp
// Pruebas de unidad de la clase VentanaGrafica (decisión 54). Se prueba lo que no necesita Windows ni
// pantalla: el modo de dibujo y los cálculos de posición y de letra. Abrir la ventana y leer la tarjeta
// (ejecuta PowerShell) se verifican a mano ejecutando el programa.

#include "doctest.h"
#include "VentanaGrafica.h"
#include <string>

// ---------------------------------------------------------------------
// Constructor y modo de dibujo
// ---------------------------------------------------------------------

// Verifica que la ventana empiece en modo básico: hasta leer la tarjeta no se sabe si hay una dedicada.
TEST_CASE("VentanaGrafica_constructor_modoBasico")
{
   VentanaGrafica* ventana = new VentanaGrafica();
   CHECK_FALSE(ventana->getModoAvanzado());
   delete ventana;
}

// Verifica que setModoAvanzado cambie el modo en los dos sentidos.
TEST_CASE("VentanaGrafica_setModoAvanzado_cambiaElModo")
{
   VentanaGrafica* ventana = new VentanaGrafica();
   ventana->setModoAvanzado(true);
   CHECK(ventana->getModoAvanzado());
   ventana->setModoAvanzado(false);
   CHECK_FALSE(ventana->getModoAvanzado());
   delete ventana;
}

// Verifica que con datos vacíos no se abra ninguna ventana: si se abriera, la prueba quedaría esperando
// a que alguien la cierre. También acepta punteros nulos porque no los lee.
TEST_CASE("VentanaGrafica_mostrar_sinDatosNoAbre")
{
   VentanaGrafica* ventana = new VentanaGrafica();
   ventana->mostrarArbol(nullptr, nullptr, nullptr, 0, 0);
   ventana->mostrarGrafo(nullptr, 0, nullptr, nullptr, 0, nullptr, nullptr);
   ventana->mostrarArbol(nullptr, nullptr, nullptr, -1, 0);   // un total negativo tampoco abre
   CHECK_FALSE(ventana->getModoAvanzado());                   // y no cambia el modo
   delete ventana;
}

// ---------------------------------------------------------------------
// Tarjeta gráfica y cálculos de la ventana (decisiones 51 y 52; antes en test_Menu.cpp)
// ---------------------------------------------------------------------

// Verifica que NVIDIA, AMD y RADEON activen el modo avanzado sin importar las mayúsculas, también
// cuando aparecen junto a otra tarjeta.
TEST_CASE("VentanaGrafica_esModoAvanzado_marcasAceptadas")
{
   CHECK(VentanaGrafica::esModoAvanzado("NVIDIA GeForce RTX 3060"));
   CHECK(VentanaGrafica::esModoAvanzado("nvidia quadro"));
   CHECK(VentanaGrafica::esModoAvanzado("AMD Custom GPU"));
   CHECK(VentanaGrafica::esModoAvanzado("Radeon RX 580"));
   CHECK(VentanaGrafica::esModoAvanzado("Intel(R) UHD Graphics / NVIDIA GeForce MX250"));
}

// Verifica que otras tarjetas y un nombre vacío (no se pudo leer) usen el modo básico.
TEST_CASE("VentanaGrafica_esModoAvanzado_otras")
{
   CHECK_FALSE(VentanaGrafica::esModoAvanzado("Intel(R) UHD Graphics"));
   CHECK_FALSE(VentanaGrafica::esModoAvanzado("Microsoft Basic Display Adapter"));
   CHECK_FALSE(VentanaGrafica::esModoAvanzado(""));
}

// Verifica los centros de 4 partes en 800 píxeles, con y sin margen, un solo elemento (al centro) y
// total 0 (no divide para cero).
TEST_CASE("VentanaGrafica_posicionEnArea_centros")
{
   CHECK(VentanaGrafica::posicionEnArea(0, 4, 800, 0) == 100);
   CHECK(VentanaGrafica::posicionEnArea(1, 4, 800, 0) == 300);
   CHECK(VentanaGrafica::posicionEnArea(3, 4, 800, 0) == 700);
   CHECK(VentanaGrafica::posicionEnArea(0, 4, 800, 40) == 130);   // 40 + 720 / 8
   CHECK(VentanaGrafica::posicionEnArea(0, 1, 800, 40) == 400);
   CHECK(VentanaGrafica::posicionEnArea(0, 0, 800, 40) == 400);
}

// Verifica que la posición sea proporcional al tamaño (al doble de ancho, el doble de lejos) y que todas
// las posiciones queden ordenadas y dentro del área, sea grande o pequeña.
TEST_CASE("VentanaGrafica_posicionEnArea_seAdaptaAlTamano")
{
   CHECK(VentanaGrafica::posicionEnArea(2, 7, 1400, 0) == 2 * VentanaGrafica::posicionEnArea(2, 7, 700, 0));
   bool correcto = true;
   for (int tamano = 200; tamano <= 2000; tamano += 100)
   {
      int anterior = 0;
      for (int i = 0; i < 7; i++)
      {
         int posicion = VentanaGrafica::posicionEnArea(i, 7, tamano, 30);
         correcto = correcto && posicion > anterior && posicion > 30 && posicion < tamano - 30;
         anterior = posicion;
      }
   }
   CHECK(correcto);
}

// Verifica el tamaño de la letra: límite inferior 8, límite superior 22, limitado por el ancho
// (144 * 10 / 72 = 20) y limitado por el alto (45 / 3 = 15).
TEST_CASE("VentanaGrafica_tamanoLetra_limites")
{
   CHECK(VentanaGrafica::tamanoLetra(10, 500, 10) == 8);
   CHECK(VentanaGrafica::tamanoLetra(0, 0, 10) == 8);
   CHECK(VentanaGrafica::tamanoLetra(2000, 2000, 10) == 22);
   CHECK(VentanaGrafica::tamanoLetra(144, 500, 10) == 20);
   CHECK(VentanaGrafica::tamanoLetra(2000, 45, 10) == 15);
}

// ---------------------------------------------------------------------
// Letra del título y ancho de las cajas (paso 34b)
// ---------------------------------------------------------------------

// Verifica que el título crezca y se achique con la ventana: limitado por el alto (500 / 20 = 25 → 24,
// el máximo; 300 / 20 = 15), limitado por el ancho con 38 letras ((480 - 20) * 10 / 228 = 20 y
// (300 - 20) * 10 / 228 = 12) y que nunca baje de 10 aunque la ventana sea diminuta.
TEST_CASE("VentanaGrafica_letraTitulo_proporcionalALaVentana")
{
   CHECK(VentanaGrafica::letraTitulo(2000, 500, 38) == 24);
   CHECK(VentanaGrafica::letraTitulo(2000, 300, 38) == 15);
   CHECK(VentanaGrafica::letraTitulo(480, 1000, 38) == 20);
   CHECK(VentanaGrafica::letraTitulo(300, 1000, 38) == 12);
   CHECK(VentanaGrafica::letraTitulo(50, 50, 38) == 10);
   CHECK(VentanaGrafica::letraTitulo(0, 0, 38) == 10);
}

// Verifica que la letra del título nunca aumente al achicar la ventana (de 2000 a 200 de ancho, con alto
// fijo) y que un título vacío no divida para cero.
TEST_CASE("VentanaGrafica_letraTitulo_noCreceAlAchicar")
{
   bool correcto = true;
   int anterior = 1000;
   for (int ancho = 2000; ancho >= 200; ancho -= 50)
   {
      int letra = VentanaGrafica::letraTitulo(ancho, 600, 38);
      correcto = correcto && letra <= anterior && letra >= 10 && letra <= 24;
      anterior = letra;
   }
   CHECK(correcto);
   CHECK(VentanaGrafica::letraTitulo(800, 600, 0) == 24);
}

// Verifica la mitad del ancho de una caja: una cédula (10 letras) con letra 20 mide (120 + 20) / 2 = 70,
// con letra 8 mide (48 + 8) / 2 = 28, y un texto vacío deja solo el borde (letra / 2).
TEST_CASE("VentanaGrafica_medioAnchoCaja_formula")
{
   CHECK(VentanaGrafica::medioAnchoCaja(20, 10) == 70);
   CHECK(VentanaGrafica::medioAnchoCaja(8, 10) == 28);
   CHECK(VentanaGrafica::medioAnchoCaja(20, 0) == 10);
}

// ---------------------------------------------------------------------
// Grafo interactivo (paso 39)
// ---------------------------------------------------------------------

// Verifica la columna de cada vértice: cédula válida = profesor (0), "NRC " = NRC (1), lo demás = aula (2),
// incluidos un aula con el prefijo AULA-, una cédula inválida y "NRC" sin número.
TEST_CASE("VentanaGrafica_columnaDe_casos")
{
   CHECK(VentanaGrafica::columnaDe("1710034065") == 0);
   CHECK(VentanaGrafica::columnaDe("NRC 12345") == 1);
   CHECK(VentanaGrafica::columnaDe("A-101") == 2);
   CHECK(VentanaGrafica::columnaDe("AULA-1710034065") == 2);
   CHECK(VentanaGrafica::columnaDe("1710034066") == 2);   // dígito verificador incorrecto: no es profesor
   CHECK(VentanaGrafica::columnaDe("NRC ") == 2);
   CHECK(VentanaGrafica::columnaDe("") == 2);
}

// Verifica el clic sobre una caja: una cédula con letra 20 mide 70 de medio ancho y 18 de medio alto, así que
// desde el centro (100, 100) los bordes (30 y 170; 82 y 118) cuentan y un píxel más afuera ya no.
TEST_CASE("VentanaGrafica_puntoEnCaja_bordes")
{
   CHECK(VentanaGrafica::puntoEnCaja(100, 100, 100, 100, 20, 10));
   CHECK(VentanaGrafica::puntoEnCaja(170, 118, 100, 100, 20, 10));
   CHECK(VentanaGrafica::puntoEnCaja(30, 82, 100, 100, 20, 10));
   CHECK_FALSE(VentanaGrafica::puntoEnCaja(171, 100, 100, 100, 20, 10));
   CHECK_FALSE(VentanaGrafica::puntoEnCaja(100, 119, 100, 100, 20, 10));
   CHECK_FALSE(VentanaGrafica::puntoEnCaja(29, 100, 100, 100, 20, 10));
}

// Verifica los colores de los grupos: los 8 primeros son distintos entre sí, el grupo 8 repite al 0 y un
// grupo negativo da el gris de "sin grupo" (170, 178, 189).
TEST_CASE("VentanaGrafica_colorGrupo_distintosYCiclo")
{
   bool distintos = true;
   for (int a = 0; a < 8; a++)
   {
      for (int b = a + 1; b < 8; b++)
      {
         distintos = distintos && VentanaGrafica::colorGrupo(a) != VentanaGrafica::colorGrupo(b);
      }
   }
   CHECK(distintos);
   CHECK(VentanaGrafica::colorGrupo(8) == VentanaGrafica::colorGrupo(0));
   CHECK(VentanaGrafica::colorGrupo(-1) == 170UL + 178UL * 256UL + 189UL * 65536UL);
   CHECK(VentanaGrafica::colorGrupo(0) == 46UL + 111UL * 256UL + 204UL * 65536UL);
}

// ---------------------------------------------------------------------
// Filas y columnas del trie (pasos 45 y 46)
// ---------------------------------------------------------------------

// Verifica filasTrie con los 10 nodos de las 7 cédulas (los de Trie::obtenerNodos): las 7 hojas reciben las
// filas 0 a 6 (medio 0, 2, 4... 12), de arriba hacia abajo en el orden del radix; «0» queda en el medio de sus
// hojas 0 a 2 (0 + 2 = 2), «1» en el de 3 a 5 (8) y la raíz en el medio de todas (0 + 6 = 6).
TEST_CASE("VentanaGrafica_filasTrie_sieteCedulas")
{
   int padres[10] = {-1, 0, 1, 1, 1, 0, 5, 5, 5, 0};
   int medios[10];
   CHECK(VentanaGrafica::filasTrie(padres, 10, medios) == 7);
   int esperados[10] = {6, 2, 0, 2, 4, 8, 6, 8, 10, 12};
   for (int i = 0; i < 10; i++)
   {
      CHECK(*(medios + i) == *(esperados + i));
   }
}

// Verifica los límites: sin nodos no hay hojas; un solo nodo es su propia hoja (fila 0); una cadena raíz -> hoja
// deja a los dos en la misma fila.
TEST_CASE("VentanaGrafica_filasTrie_limites")
{
   int medios[2] = {-9, -9};
   CHECK(VentanaGrafica::filasTrie(nullptr, 0, medios) == 0);
   CHECK(*medios == -9);   // no escribe nada

   int soloRaiz[1] = {-1};
   CHECK(VentanaGrafica::filasTrie(soloRaiz, 1, medios) == 1);
   CHECK(*medios == 0);

   int cadena[2] = {-1, 0};
   CHECK(VentanaGrafica::filasTrie(cadena, 2, medios) == 1);
   CHECK(*(medios + 0) == 0);
   CHECK(*(medios + 1) == 0);
}

// Verifica columnasTrie con las 7 cédulas: la raíz en la columna 0, «0», «1» y la hoja 2401178906 (hijos de la
// raíz) en la 1, y las demás hojas en la 2, aunque sus cédulas tengan 10 dígitos: cada hoja va en la columna donde
// empiezan sus dígitos, no al final. Se usan 3 columnas.
TEST_CASE("VentanaGrafica_columnasTrie_sieteCedulas")
{
   int padres[10] = {-1, 0, 1, 1, 1, 0, 5, 5, 5, 0};
   int columnas[10];
   CHECK(VentanaGrafica::columnasTrie(padres, 10, columnas) == 3);
   int esperadas[10] = {0, 1, 2, 2, 2, 1, 2, 2, 2, 1};
   for (int i = 0; i < 10; i++)
   {
      CHECK(*(columnas + i) == *(esperadas + i));
   }
}

// Verifica un prefijo común largo (1710034065 y 1710099999: raíz, «17100» y dos hojas): el nodo «17100» va en la
// columna 1 aunque tenga 5 dígitos y sus dos hojas en la 2. Así toda línea une columnas vecinas.
TEST_CASE("VentanaGrafica_columnasTrie_prefijoComun")
{
   int padres[4] = {-1, 0, 1, 1};
   int columnas[4];
   CHECK(VentanaGrafica::columnasTrie(padres, 4, columnas) == 3);
   CHECK(*(columnas + 0) == 0);
   CHECK(*(columnas + 1) == 1);
   CHECK(*(columnas + 2) == 2);
   CHECK(*(columnas + 3) == 2);
}

// Verifica los límites: sin nodos no se usa ninguna columna ni se escribe nada; un solo nodo usa la columna 0; una
// cadena raíz -> hoja usa dos.
TEST_CASE("VentanaGrafica_columnasTrie_limites")
{
   int columnas[2] = {-9, -9};
   CHECK(VentanaGrafica::columnasTrie(nullptr, 0, columnas) == 0);
   CHECK(*columnas == -9);

   int soloRaiz[1] = {-1};
   CHECK(VentanaGrafica::columnasTrie(soloRaiz, 1, columnas) == 1);
   CHECK(*columnas == 0);

   int cadena[2] = {-1, 0};
   CHECK(VentanaGrafica::columnasTrie(cadena, 2, columnas) == 2);
   CHECK(*(columnas + 0) == 0);
   CHECK(*(columnas + 1) == 1);
}

// ---------------------------------------------------------------------
// Escalado por puntos por pulgada (paso 46)
// ---------------------------------------------------------------------

// Verifica la regla de tres: 96 puntos por pulgada (100 %) no cambia la medida; 120 (125 %), 144 (150 %) y
// 192 (200 %) la multiplican por 1.25, 1.5 y 2. 12.5 se redondea a 13 (se suma media unidad antes de dividir).
TEST_CASE("VentanaGrafica_escalarPorDpi_escalasComunes")
{
   CHECK(VentanaGrafica::escalarPorDpi(10, 96) == 10);
   CHECK(VentanaGrafica::escalarPorDpi(10, 120) == 13);
   CHECK(VentanaGrafica::escalarPorDpi(10, 144) == 15);
   CHECK(VentanaGrafica::escalarPorDpi(10, 192) == 20);
   CHECK(VentanaGrafica::escalarPorDpi(480, 144) == 720);   // ancho mínimo de la ventana a 150 %
   CHECK(VentanaGrafica::escalarPorDpi(1, 144) == 2);       // 1.5 se redondea hacia arriba
}

// Verifica los límites: una medida 0 sigue en 0 y un dpi 0 o negativo (sin dato del monitor) deja la medida igual.
TEST_CASE("VentanaGrafica_escalarPorDpi_limites")
{
   CHECK(VentanaGrafica::escalarPorDpi(0, 192) == 0);
   CHECK(VentanaGrafica::escalarPorDpi(8, 0) == 8);
   CHECK(VentanaGrafica::escalarPorDpi(8, -5) == 8);
}

// Verifica que los topes de la letra se escalan: a 200 % la letra más grande es 44 (22 x 2) y la más pequeña 16
// (8 x 2); a 150 %, 12. Sin dpi (o con 96) da lo mismo que antes del paso 46.
TEST_CASE("VentanaGrafica_tamanoLetra_conDpi")
{
   CHECK(VentanaGrafica::tamanoLetra(4000, 4000, 10, 192) == 44);
   CHECK(VentanaGrafica::tamanoLetra(10, 500, 10, 192) == 16);
   CHECK(VentanaGrafica::tamanoLetra(10, 500, 10, 144) == 12);
   CHECK(VentanaGrafica::tamanoLetra(144, 500, 10, 96) == VentanaGrafica::tamanoLetra(144, 500, 10));
}

// Verifica que los topes del título se escalan: a 200 % va de 20 a 48 en lugar de 10 a 24.
TEST_CASE("VentanaGrafica_letraTitulo_conDpi")
{
   CHECK(VentanaGrafica::letraTitulo(4000, 2000, 38, 192) == 48);
   CHECK(VentanaGrafica::letraTitulo(100, 100, 38, 192) == 20);
   CHECK(VentanaGrafica::letraTitulo(2000, 500, 38, 96) == VentanaGrafica::letraTitulo(2000, 500, 38));
}

// ---------------------------------------------------------------------
// Camino de la búsqueda en el árbol (paso 48)
// ---------------------------------------------------------------------

// Verifica lugarEnCamino con el camino de 1804129532 (1710, 2401, 1804): cada clave del camino da su lugar,
// empezando en 0 por la raíz, y una clave que la búsqueda no comparó da -1.
TEST_CASE("VentanaGrafica_lugarEnCamino_clavesDelCamino")
{
   std::string camino[3] = {"1710034065", "2401178906", "1804129532"};
   CHECK(VentanaGrafica::lugarEnCamino("1710034065", camino, 3) == 0);
   CHECK(VentanaGrafica::lugarEnCamino("2401178906", camino, 3) == 1);
   CHECK(VentanaGrafica::lugarEnCamino("1804129532", camino, 3) == 2);   // el último comparado
   CHECK(VentanaGrafica::lugarEnCamino("0926687856", camino, 3) == -1);  // otra rama del árbol
}

// Verifica los límites: sin camino (nullptr), con camino vacío (0 claves) o mirando solo las primeras
// claves (totalCamino menor que el arreglo), nada fuera de ese rango cuenta.
TEST_CASE("VentanaGrafica_lugarEnCamino_limites")
{
   std::string camino[3] = {"1710034065", "2401178906", "1804129532"};
   CHECK(VentanaGrafica::lugarEnCamino("1710034065", nullptr, 3) == -1);
   CHECK(VentanaGrafica::lugarEnCamino("1710034065", camino, 0) == -1);
   CHECK(VentanaGrafica::lugarEnCamino("1804129532", camino, 2) == -1);
   CHECK(VentanaGrafica::lugarEnCamino("", camino, 3) == -1);
}

// Verifica el texto de arriba de la ventana: plural y singular, encontrada y no registrada.
TEST_CASE("VentanaGrafica_textoBusqueda_formato")
{
   CHECK(VentanaGrafica::textoBusqueda("1804129532", 3, true) ==
         "Búsqueda de 1804129532: 3 comparaciones (encontrada)");
   CHECK(VentanaGrafica::textoBusqueda("1710034065", 1, true) ==
         "Búsqueda de 1710034065: 1 comparación (encontrada)");
   CHECK(VentanaGrafica::textoBusqueda("1500000000", 3, false) ==
         "Búsqueda de 1500000000: 3 comparaciones (no registrada)");
   CHECK(VentanaGrafica::textoBusqueda("1710034065", 0, false) ==
         "Búsqueda de 1710034065: 0 comparaciones (no registrada)");
}

// Verifica que mostrarArbol con un camino pero sin nodos (total 0) tampoco abra la ventana.
TEST_CASE("VentanaGrafica_mostrarArbol_conCaminoSinDatosNoAbre")
{
   VentanaGrafica* ventana = new VentanaGrafica();
   std::string camino[1] = {"1710034065"};
   ventana->mostrarArbol(nullptr, nullptr, nullptr, 0, 0, camino, 1, "1710034065");
   CHECK_FALSE(ventana->getModoAvanzado());
   delete ventana;
}
