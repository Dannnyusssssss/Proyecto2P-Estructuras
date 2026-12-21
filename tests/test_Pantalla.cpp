// Archivo: test_Pantalla.cpp
// Pruebas de unidad de la clase Pantalla (decisión 64): los textos que arma para las pantallas del menú.
// Pantalla no escribe en la consola, así que basta con comparar los textos que devuelve.

#include "doctest.h"
#include "Pantalla.h"
#include <string>

// Clase auxiliar de prueba: separa un texto en líneas para revisarlas una por una.
class AyudaPantalla
{
public:
   // Devuelve la línea número 'indice' (desde 0) del texto, sin el salto de línea; "" si no existe.
   static std::string linea(std::string texto, int indice)
   {
      int actual = 0;
      std::size_t inicio = 0;
      while (inicio <= texto.size())
      {
         std::size_t fin = texto.find('\n', inicio);
         if (fin == std::string::npos)
         {
            fin = texto.size();
         }
         if (actual == indice)
         {
            return texto.substr(inicio, fin - inicio);
         }
         actual++;
         inicio = fin + 1;
      }
      return "";
   }

   // Cuenta las líneas completas (terminadas en salto de línea) del texto.
   static int contarLineas(std::string texto)
   {
      int total = 0;
      for (std::size_t i = 0; i < texto.size(); i++)
      {
         if (texto[i] == '\n')
         {
            total++;
         }
      }
      return total;
   }
};

// Verifica que columnas cuente caracteres y no bytes: las tildes, la ñ, «─» y «›» ocupan una columna.
TEST_CASE("Pantalla_columnas_utf8")
{
   CHECK(Pantalla::columnas("") == 0);
   CHECK(Pantalla::columnas("Hola") == 4);
   CHECK(Pantalla::columnas("ADMINISTRACIÓN") == 14);   // Ó ocupa 2 bytes
   CHECK(Pantalla::columnas("Ñaña") == 4);
   CHECK(Pantalla::columnas("─") == 1);                  // 3 bytes
   CHECK(Pantalla::columnas("Opción › ") == 9);
}

// Verifica que el separador sea «─» repetido exactamente a lo ancho, con salto de línea al final.
TEST_CASE("Pantalla_separador_ancho")
{
   std::string linea = Pantalla::separador();
   CHECK(linea.back() == '\n');
   CHECK(Pantalla::columnas(linea.substr(0, linea.size() - 1)) == Pantalla::getAncho());
   CHECK(linea.find(' ') == std::string::npos);   // solo «─», sin espacios
   CHECK(linea.substr(0, 3) == "─");
}

// Verifica que dosLados ponga la derecha pegada al borde: la línea mide justo el ancho, aunque haya tildes.
TEST_CASE("Pantalla_dosLados_alineaALaDerecha")
{
   std::string linea = Pantalla::dosLados("SISTEMA DE ASISTENCIA DOCENTE", "2026-12-20 · 07:15");
   std::string sinSalto = linea.substr(0, linea.size() - 1);
   CHECK(Pantalla::columnas(sinSalto) == Pantalla::getAncho());
   CHECK(sinSalto.find("SISTEMA DE ASISTENCIA DOCENTE") == 0);              // izquierda al comienzo
   CHECK(sinSalto.substr(sinSalto.size() - std::string("2026-12-20 · 07:15").size()) == "2026-12-20 · 07:15");

   // Con tildes a los dos lados también mide justo el ancho (se cuentan columnas, no bytes)
   std::string conTildes = Pantalla::dosLados("ADMINISTRACIÓN", "Hoy: día laborable");
   CHECK(Pantalla::columnas(conTildes.substr(0, conTildes.size() - 1)) == Pantalla::getAncho());
}

// Verifica los casos límite de dosLados: derecha vacía (sin relleno) y textos que no caben (dos espacios).
TEST_CASE("Pantalla_dosLados_limites")
{
   CHECK(Pantalla::dosLados("Solo izquierda", "") == "Solo izquierda\n");
   std::string largo(70, 'x');
   CHECK(Pantalla::dosLados(largo, "derecha") == largo + "  derecha\n");
}

// Verifica el encabezado: tres líneas (título y fecha, sección y estado, separador).
TEST_CASE("Pantalla_encabezado_tresLineas")
{
   std::string texto = Pantalla::encabezado("2026-12-20 · 07:15", "ADMINISTRACIÓN", "3 profesores · 5 clases");
   CHECK(AyudaPantalla::contarLineas(texto) == 3);
   CHECK(AyudaPantalla::linea(texto, 0) + "\n" ==
         Pantalla::dosLados("SISTEMA DE ASISTENCIA DOCENTE", "2026-12-20 · 07:15"));
   CHECK(AyudaPantalla::linea(texto, 1).find("ADMINISTRACIÓN") == 0);
   CHECK(Pantalla::columnas(AyudaPantalla::linea(texto, 1)) == Pantalla::getAncho());
   CHECK(AyudaPantalla::linea(texto, 2) + "\n" == Pantalla::separador());
}

// Verifica una opción: número con sangría y nombre, sin relleno a la derecha.
TEST_CASE("Pantalla_opcion_numeroYNombre")
{
   CHECK(Pantalla::opcion(3, "Asignar clase") == "  3  Asignar clase\n");
   CHECK(Pantalla::opcion(0, "Volver") == "  0  Volver\n");
}

// Verifica el menú completo: encabezado, opciones numeradas desde 1, la opción 0 al final, el separador y la
// invitación «Opción › » sin salto de línea.
TEST_CASE("Pantalla_menu_completo")
{
   std::string nombres[2] = {"Marcar entrada", "Ver mis asistencias"};
   std::string texto = Pantalla::menu("2026-12-20 · 07:15", "REGISTRO DE ASISTENCIA", "Hoy: día laborable",
                                      nombres, 2, "Volver");
   CHECK(AyudaPantalla::linea(texto, 3) == "  1  Marcar entrada");
   CHECK(AyudaPantalla::linea(texto, 4) == "  2  Ver mis asistencias");
   CHECK(AyudaPantalla::linea(texto, 5) == "  0  Volver");
   CHECK(AyudaPantalla::linea(texto, 6) + "\n" == Pantalla::separador());
   CHECK(AyudaPantalla::linea(texto, 7) == "Opción › ");   // la última, sin salto de línea
   CHECK(texto.back() == ' ');
}

// Verifica la técnica a la derecha (paso 44): con texto, la línea mide justo el ancho y termina en la técnica; sin
// técnica, la opción queda como siempre.
TEST_CASE("Pantalla_opcion_conTecnica")
{
   std::string texto = Pantalla::opcion(1, "Buscar profesor por cédula", "árbol binario");
   std::string linea = texto.substr(0, texto.size() - 1);
   CHECK(linea.find("  1  Buscar profesor por cédula") == 0);
   CHECK(Pantalla::columnas(linea) == Pantalla::getAncho());
   CHECK(linea.substr(linea.size() - std::string("árbol binario").size()) == "árbol binario");
   CHECK(Pantalla::opcion(0, "Volver", "") == "  0  Volver\n");
}

// Verifica el menú con el arreglo de técnicas: cada opción numerada lleva la suya a la derecha y la opción 0
// ninguna. Con los colores encendidos, la técnica va en gris.
TEST_CASE("Pantalla_menu_conTecnicas")
{
   std::string nombres[2] = {"Cédulas en orden", "Ocupación de aulas"};
   std::string tecnicas[2] = {"trie y radix", "hash cerrado"};
   std::string texto = Pantalla::menu("f", "CONSULTAS AVANZADAS", "e", nombres, 2, "Volver", tecnicas);
   CHECK(AyudaPantalla::linea(texto, 3) == Pantalla::dosLados("  1  Cédulas en orden", "trie y radix").substr(0,
         Pantalla::dosLados("  1  Cédulas en orden", "trie y radix").size() - 1));
   CHECK(Pantalla::columnas(AyudaPantalla::linea(texto, 4)) == Pantalla::getAncho());
   CHECK(AyudaPantalla::linea(texto, 5) == "  0  Volver");
   Pantalla::setColores(true);
   CHECK(Pantalla::opcion(1, "Cédulas en orden", "trie y radix").find("\x1b[90mtrie y radix\x1b[0m") != std::string::npos);
   Pantalla::setColores(false);
}

// Verifica un menú sin opciones numeradas: solo la opción 0.
TEST_CASE("Pantalla_menu_soloCero")
{
   std::string texto = Pantalla::menu("f", "S", "e", nullptr, 0, "Salir");
   CHECK(AyudaPantalla::linea(texto, 3) == "  0  Salir");
}

// Verifica titulo (texto y separador), mensaje (con y sin detalle) y pregunta.
TEST_CASE("Pantalla_titulo_mensaje_pregunta")
{
   CHECK(Pantalla::titulo("Asistencias ordenadas") == "Asistencias ordenadas\n" + Pantalla::separador());
   CHECK(Pantalla::mensaje("Entrada rechazada.", "Fuera de la ventana.") ==
         "Entrada rechazada.\n  Fuera de la ventana.\n");
   CHECK(Pantalla::mensaje("Hecho.", "") == "Hecho.\n");
   CHECK(Pantalla::pregunta("Cédula (10 dígitos)") == "Cédula (10 dígitos) › ");
}

// Verifica contar: singular solo con 1; plural con 0, 2 o más.
TEST_CASE("Pantalla_contar_singularPlural")
{
   CHECK(Pantalla::contar(0, "profesor", "profesores") == "0 profesores");
   CHECK(Pantalla::contar(1, "profesor", "profesores") == "1 profesor");
   CHECK(Pantalla::contar(2, "comparación", "comparaciones") == "2 comparaciones");
}


// ---------------------------------------------------------------------
// Colores (decisión 64)
// ---------------------------------------------------------------------

// Verifica que los colores empiecen apagados (las pruebas nunca llaman a activarColores) y que sin colores
// ningún texto lleve secuencias ANSI: lo que se ve en una tubería o un archivo es texto limpio.
TEST_CASE("Pantalla_colores_apagadosPorDefecto")
{
   CHECK(Pantalla::getColores() == false);
   std::string nombres[1] = {"Registrar profesor"};
   std::string todo = Pantalla::menu("f", "INICIO", "e", nombres, 1, "Salir") + Pantalla::mensaje("No.", "Motivo.") +
                      Pantalla::exito("Hecho.") + Pantalla::error("Mal.") + Pantalla::separador();
   CHECK(todo.find("\x1b[") == std::string::npos);
   CHECK(Pantalla::exito("Hecho.") == "Hecho.");
   CHECK(Pantalla::error("Mal.") == "Mal.");
}

// Verifica que con los colores encendidos aparezcan las secuencias de cada color y la de volver al normal,
// y que el texto visible siga siendo el mismo. Al terminar se apagan para no afectar a las demás pruebas.
TEST_CASE("Pantalla_colores_encendidos")
{
   Pantalla::setColores(true);
   CHECK(Pantalla::getColores() == true);
   CHECK(Pantalla::exito("Hecho.") == "\x1b[32mHecho.\x1b[0m");    // verde
   CHECK(Pantalla::error("Mal.") == "\x1b[31mMal.\x1b[0m");         // rojo
   CHECK(Pantalla::opcion(1, "Volver") == "  \x1b[33m1\x1b[0m  Volver\n");   // número en amarillo
   CHECK(Pantalla::separador().find("\x1b[90m") == 0);              // separador en gris
   std::string encabezado = Pantalla::encabezado("2026-12-20 · 07:15", "INICIO", "1 profesor");
   CHECK(encabezado.find("\x1b[36mSISTEMA DE ASISTENCIA DOCENTE\x1b[0m") == 0);   // título en cian
   CHECK(encabezado.find("\x1b[36mINICIO\x1b[0m") != std::string::npos);          // sección en cian
   CHECK(encabezado.find("\x1b[90m2026-12-20 · 07:15\x1b[0m") != std::string::npos);   // fecha en gris
   CHECK(encabezado.find("\x1b[90m1 profesor\x1b[0m") != std::string::npos);           // estado en gris
   CHECK(Pantalla::mensaje("No.", "Motivo.") == "\x1b[31mNo.\x1b[0m\n  \x1b[31mMotivo.\x1b[0m\n");
   CHECK(Pantalla::exito("") == "");   // sin texto no se agregan códigos
   Pantalla::setColores(false);
   CHECK(Pantalla::getColores() == false);
}

// Verifica que columnas no cuente las secuencias de color, así las líneas con color siguen midiendo el ancho.
TEST_CASE("Pantalla_columnas_ignoraColores")
{
   CHECK(Pantalla::columnas("\x1b[31mMal.\x1b[0m") == 4);
   CHECK(Pantalla::columnas("\x1b[90m─\x1b[0m") == 1);
   Pantalla::setColores(true);
   std::string linea = AyudaPantalla::linea(Pantalla::encabezado("2026-12-20 · 07:15", "INICIO", "1 profesor"), 1);
   CHECK(Pantalla::columnas(linea) == Pantalla::getAncho());
   Pantalla::setColores(false);
}
