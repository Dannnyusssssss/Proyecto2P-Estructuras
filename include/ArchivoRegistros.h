// Archivo: ArchivoRegistros.h
// Contiene la declaración de la clase ArchivoRegistros, que guarda y vuelve a cargar las operaciones del
// sistema en registros.txt (decisiones 42, 55 y 56).

#if !defined(__Proyecto_ArchivoRegistros_h)
#define __Proyecto_ArchivoRegistros_h

#include "SistemaAsistencia.h"
#include <string>

// Clase ArchivoRegistros
// Responsabilidad: todo lo de registros.txt. Escribe una línea legible por cada operación que salió bien
// (NUEVO PROFESOR, ASIGNAR CLASE, MARCAR ENTRADA, MARCAR SALIDA) y, al iniciar el programa, lee el archivo
// y repite cada línea con los métodos normales de SistemaAsistencia, así se vuelven a aplicar todas las
// reglas. También lee las líneas del formato anterior (PROFESOR, FRANJA, ENTRADA, SALIDA).
// SistemaAsistencia no conoce el archivo: esta clase lo recibe solo para cargar o para consultar nombres.
// Es el único archivo del programa que usa <fstream> para registros.txt (regla 8).
class ArchivoRegistros
{
public:
   // Prepara el archivo de esa ruta (el programa usa "registros.txt"; las pruebas, un archivo *.tmp).
   // No abre nada todavía: la numeración empieza en 0 hasta que se llame a cargar().
   ArchivoRegistros(std::string ruta);

   // No tiene memoria propia que liberar (el archivo se abre y se cierra en cada operación).
   ~ArchivoRegistros();

   // Lee el archivo y aplica cada operación al sistema. Muestra en la consola los números que faltan,
   // las líneas ignoradas agrupadas por motivo (por ejemplo «Líneas 2 y 3 ignoradas: el profesor
   // 1728771138 no existe.») y un resumen. Devuelve cuántas operaciones se aplicaron.
   // Si el archivo no existe, no hace nada y devuelve 0 (el sistema empieza vacío).
   // No libera el sistema: solo lo usa.
   int cargar(SistemaAsistencia* sistema);

   // Agrega «NUEVO PROFESOR» con esos datos (ya registrados en el sistema).
   // Devuelve false si no se pudo escribir; la operación queda entonces solo en memoria.
   bool guardarProfesor(std::string cedula, std::string nombre, std::string apellido);

   // Agrega «ASIGNAR CLASE» con la franja de 2 horas que empieza en horaInicio ("07:00"), el aula y el
   // NRC (decisión 59; si nrc está vacío, la línea termina en el aula).
   // Del sistema solo toma el nombre del profesor para escribirlo entre paréntesis (no lo modifica).
   // Devuelve false si no se pudo escribir.
   bool guardarClase(const SistemaAsistencia* sistema, std::string cedula, std::string horaInicio,
                     std::string aula, std::string nrc = "");

   // Agrega «MARCAR ENTRADA» (entrada == true) o «MARCAR SALIDA» con la fecha y la hora ("07:01").
   // Del sistema solo toma el nombre del profesor. Devuelve false si no se pudo escribir.
   bool guardarAsistencia(const SistemaAsistencia* sistema, bool entrada, std::string cedula,
                          std::string fecha, std::string hora);

   // Devuelve el número de la última línea leída o escrita (0 si el archivo está vacío o no existe).
   int getUltimoNumero(void) const;

   // Devuelve la ruta del archivo.
   std::string getRuta(void) const;

private:
   // Escribe "número | TIPO | datos" al final del archivo; si el archivo no existe, primero escribe el
   // encabezado que explica cada parte. Devuelve false si no se pudo abrir o escribir, o si se llegó al
   // número máximo (999999); en ese caso no gasta el número.
   bool escribirLinea(std::string tipo, std::string datos);

   // Devuelve "cédula=1728771138 (Danny Sivinta)" con el nombre que tenga el profesor en el sistema, o
   // solo "cédula=1728771138" si no lo encuentra. El nombre es solo para leer: al cargar se usa la cédula.
   std::string cedulaConNombre(const SistemaAsistencia* sistema, std::string cedula) const;

   // Devuelve el valor de "campo=valor" en una línea ya validada (hasta el siguiente " |" o el final),
   // o "" si la línea no tiene ese campo.
   static std::string valorCampo(std::string linea, std::string campo);

   // Devuelve los 10 dígitos de la cédula de una línea ya validada, escrita como "cédula=" (formato nuevo)
   // o "cedula=" (formato anterior). Ignora el nombre entre paréntesis.
   static std::string cedulaDe(std::string linea);

   // Anota una línea ignorada en los arreglos de cargar (que crecen al doble si se llenan).
   // delArchivo indica si numero es la línea física del archivo (true) o el N.º de la acción (false).
   static void anotarIgnorada(int*& numeros, bool*& delArchivo, std::string*& motivos, int& cantidad,
                              int& capacidad, int numero, bool esDelArchivo, std::string motivo);

   // Muestra un aviso por cada motivo distinto, con todas sus líneas: «Línea 4 ignorada: ...» o
   // «Líneas 2, 3 y 5 ignoradas: ...». No libera los arreglos.
   static void mostrarIgnoradas(const int* numeros, const bool* delArchivo, const std::string* motivos,
                                int cantidad);

   std::string ruta;     // ruta del archivo de registros
   int ultimoNumero;     // N.º de la última acción leída o escrita (0 si no hay ninguna)
};

#endif
