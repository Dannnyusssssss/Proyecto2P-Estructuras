// Archivo: Pantalla.cpp
// Contiene la implementación de la clase Pantalla (hito 22, decisión 64): arma los textos de las pantallas del
// menú con el estilo A y sus colores. No escribe en la consola: devuelve los textos y Menu los muestra.
// <windows.h> se incluye solo aquí y en VentanaGrafica.cpp (regla 8), únicamente para activar los colores de la
// consola con SetConsoleMode.

#include "Pantalla.h"
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN   // solo lo básico de Windows: menos cabeceras y compilación más rápida
#ifndef NOMINMAX              // la librería de C++ de MinGW ya puede haberla definido
#define NOMINMAX              // evita las macros min y max de Windows, que chocan con nombres de C++
#endif
#include <windows.h>          // GetStdHandle, GetConsoleMode y SetConsoleMode
// Compiladores con cabeceras antiguas pueden no tener esta constante; su valor fijo es 4
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif

// Al empezar los colores están apagados: solo activarColores() los enciende
bool Pantalla::colores = false;

// Ancho fijo de las pantallas
int Pantalla::getAncho(void)
{
   return ANCHO;
}

// Columnas de un texto UTF-8: cada carácter empieza en un byte que no es de continuación (10xxxxxx).
// Las secuencias de color se saltan enteras porque la consola no las muestra.
int Pantalla::columnas(std::string texto)
{
   int total = 0;
   for (std::size_t i = 0; i < texto.size(); i++)
   {
      // ESC (código 27) empieza una secuencia de color "ESC [ números m": se avanza hasta la 'm' que la cierra
      if (texto[i] == '\x1b')
      {
         while (i < texto.size() && texto[i] != 'm')
         {
            i++;
         }
         continue;   // el for avanza una vez más y deja i después de la 'm'
      }
      // 0xC0 separa los dos bits altos; 0x80 (10xxxxxx) marca los bytes que continúan un carácter de varios bytes
      if ((static_cast<unsigned char>(texto[i]) & 0xC0) != 0x80)
      {
         total++;
      }
   }
   return total;
}

// Enciende los colores solo si la salida es una consola que acepta secuencias ANSI.
void Pantalla::activarColores(void)
{
   colores = false;
#ifdef _WIN32
   // Manejador de la salida estándar: si está redirigida a un archivo o una tubería, no es una consola
   HANDLE salida = GetStdHandle(STD_OUTPUT_HANDLE);
   DWORD modo = 0;
   // GetConsoleMode falla cuando la salida no es una consola: en ese caso los colores siguen apagados
   if (salida == INVALID_HANDLE_VALUE || !GetConsoleMode(salida, &modo))
   {
      return;
   }
   // Se agrega al modo actual el procesamiento de secuencias ANSI; si la consola no lo admite (Windows antiguo),
   // SetConsoleMode falla y los colores siguen apagados para no llenar la pantalla de códigos raros
   if (SetConsoleMode(salida, modo | ENABLE_VIRTUAL_TERMINAL_PROCESSING))
   {
      colores = true;
   }
#endif
}

// Enciende o apaga los colores sin consultar la consola (para las pruebas).
void Pantalla::setColores(bool activos)
{
   colores = activos;
}

bool Pantalla::getColores(void)
{
   return colores;
}

// Pinta un texto: "ESC[<color>m" cambia el color y "ESC[0m" vuelve al color normal de la consola.
std::string Pantalla::pintar(std::string texto, int color)
{
   if (!colores || texto.empty())
   {
      return texto;   // sin colores (o sin texto) no se agrega nada
   }
   return "\x1b[" + std::to_string(color) + "m" + texto + "\x1b[0m";
}

// Verde: operación exitosa.
std::string Pantalla::exito(std::string texto)
{
   return pintar(texto, COLOR_VERDE);
}

// Rojo: rechazo o error.
std::string Pantalla::error(std::string texto)
{
   return pintar(texto, COLOR_ROJO);
}

// Texto repetido, para los separadores y el relleno con espacios.
std::string Pantalla::repetir(std::string texto, int veces)
{
   std::string resultado;
   for (int i = 0; i < veces; i++)
   {
      resultado += texto;
   }
   return resultado;
}

// «─» a lo ancho de la pantalla, en gris.
std::string Pantalla::separador(void)
{
   return pintar(repetir("─", ANCHO), COLOR_GRIS) + "\n";
}

// Izquierda y derecha en la misma línea, con la derecha pegada al borde.
std::string Pantalla::dosLados(std::string izquierda, std::string derecha)
{
   // Espacios que faltan para que la línea mida exactamente ANCHO columnas (columnas no cuenta los colores)
   int relleno = ANCHO - columnas(izquierda) - columnas(derecha);
   if (derecha.empty())
   {
      return izquierda + "\n";   // sin texto a la derecha no hace falta rellenar
   }
   if (relleno < 2)
   {
      relleno = 2;   // no caben: se separan con dos espacios en vez de cortar
   }
   return izquierda + repetir(" ", relleno) + derecha + "\n";
}

// Las tres líneas de arriba de cada menú: título del sistema y sección en cian; fecha, estado y separador en gris.
std::string Pantalla::encabezado(std::string fechaHora, std::string seccion, std::string estado)
{
   return dosLados(pintar("SISTEMA DE ASISTENCIA DOCENTE", COLOR_CIAN), pintar(fechaHora, COLOR_GRIS)) +
          dosLados(pintar(seccion, COLOR_CIAN), pintar(estado, COLOR_GRIS)) +
          separador();
}

// "  1  nombre", con el número en amarillo y, si hay, la técnica en gris al borde derecho.
std::string Pantalla::opcion(int numero, std::string nombre, std::string tecnica)
{
   // dosLados no rellena cuando la derecha está vacía, y pintar no agrega códigos a un texto vacío
   return dosLados("  " + pintar(std::to_string(numero), COLOR_AMARILLO) + "  " + nombre, pintar(tecnica, COLOR_GRIS));
}

// El menú entero, listo para escribir.
std::string Pantalla::menu(std::string fechaHora, std::string seccion, std::string estado,
                           const std::string* nombres, int cantidad, std::string textoCero,
                           const std::string* tecnicas)
{
   std::string texto = encabezado(fechaHora, seccion, estado);
   // Las opciones se numeran desde 1; el arreglo se recorre con aritmética de punteros (regla 18)
   for (int i = 0; i < cantidad; i++)
   {
      // Sin arreglo de técnicas, la opción va sin texto a la derecha
      texto += opcion(i + 1, *(nombres + i), (tecnicas == nullptr) ? "" : *(tecnicas + i));
   }
   texto += opcion(0, textoCero);   // la salida del menú va siempre al final
   texto += separador();
   texto += pregunta("Opción");
   return texto;
}

// Una línea que dice qué se ve y su separador.
std::string Pantalla::titulo(std::string texto)
{
   return texto + "\n" + separador();
}

// Qué pasó y por qué, en rojo. Cada línea se pinta por separado para que el color no pase al salto de línea.
std::string Pantalla::mensaje(std::string que, std::string detalle)
{
   if (detalle.empty())
   {
      return error(que) + "\n";
   }
   return error(que) + "\n  " + error(detalle) + "\n";   // el motivo va con sangría, debajo
}

// Petición de un dato.
std::string Pantalla::pregunta(std::string texto)
{
   return texto + " › ";
}

// Número con la palabra en singular (exactamente 1) o en plural (0, 2 o más).
std::string Pantalla::contar(int cantidad, std::string singular, std::string plural)
{
   return std::to_string(cantidad) + " " + (cantidad == 1 ? singular : plural);
}
