// Archivo: Teclado.h
// Contiene la declaración de la clase Teclado, que lee números, opciones y respuestas s/n tecla por tecla
// sin dejar escribir caracteres inválidos (hito 21, decisión 63).

#if !defined(__Proyecto_Teclado_h)
#define __Proyecto_Teclado_h

#include <string>

// Clase Teclado
// Responsabilidad: leer de la consola los datos que solo admiten ciertas teclas (cédula, NRC, opciones de los menús
// y respuestas s/n) y rechazar cada tecla inválida en el momento, con el motivo junto al campo (prevención de
// errores). No conoce las reglas del sistema ni valida cédulas: solo filtra teclas. Los nombres y el aula no pasan
// por aquí: se leen con getline y se validan al presionar Enter (decisión 62).
// Si la entrada no es una consola (por ejemplo, stdin redirigido desde un archivo), lee líneas completas con getline
// y les aplica las mismas reglas, tecla por tecla.
// Solo tiene métodos static, igual que Validador.
class Teclado
{
public:
   // Lee exactamente 'cantidad' dígitos. Solo acepta dígitos y no deja pasar de 'cantidad'; Retroceso borra el
   // último. Enter solo confirma si el número está completo; si no, avisa cuántos faltan.
   // Devuelve el texto de dígitos, o "" si se terminó la entrada (fin de archivo o Ctrl+C).
   static std::string leerDigitos(int cantidad);

   // Lee una opción de una sola tecla entre minimo y maximo (los dos entre 0 y 9). Solo deja escribir una tecla del
   // rango, la muestra y espera Enter para confirmarla; Retroceso la borra para cambiarla.
   // Devuelve el número elegido, o -1 si se terminó la entrada.
   static int leerOpcion(int minimo, int maximo);

   // Lee una respuesta s/S/n/N: la tecla se muestra y Enter la confirma; Retroceso la borra.
   // Devuelve true para s o S y false para n o N. Si se terminó la entrada devuelve false (como responder que no).
   static bool leerSiNo(void);

   // Método puro (sin entrada ni salida): decide si la tecla se acepta en un campo que ya tiene 'texto' escrito.
   // Devuelve "" si se acepta, o el motivo del rechazo para mostrarlo junto al campo («solo dígitos»,
   // «opción entre 0 y 5», «presione Enter o Retroceso», etc.). Enter aceptado significa «confirmar».
   // - campo: getCampoDigitos(), getCampoOpcion() o getCampoSiNo().
   // - minimo y maximo: en un campo de opción, el rango permitido; en un campo de dígitos, maximo es la cantidad
   //   de dígitos (minimo no se usa); en un campo s/n no se usan.
   // - tecla: el código de la tecla. Enter es '\r' y Retroceso es '\b'; las teclas especiales (flechas, F1...)
   //   llegan como 256 + su código y nunca se aceptan.
   static std::string revisarTecla(int tecla, std::string texto, int campo, int minimo, int maximo);

   // Códigos de los tipos de campo, para llamar a revisarTecla (sin enum, regla 3)
   static int getCampoDigitos(void);
   static int getCampoOpcion(void);
   static int getCampoSiNo(void);

private:
   // Tipos de campo
   static const int CAMPO_DIGITOS = 1;
   static const int CAMPO_OPCION = 2;
   static const int CAMPO_SI_NO = 3;

   // Códigos de las teclas que tienen un significado propio
   static const int TECLA_ENTER = 13;       // '\r': así llega Enter con _getch
   static const int TECLA_RETROCESO = 8;    // '\b'
   static const int TECLA_CTRL_C = 3;       // _getch entrega Ctrl+C como un carácter, no como señal
   static const int TECLA_ESPECIAL = 256;   // se suma al código de las flechas y teclas de función

   // Queda en true cuando se termina la entrada (fin de archivo o Ctrl+C). A partir de ahí todas las lecturas
   // devuelven «se terminó», igual que getline después del fin de archivo, para que el menú salga por completo.
   static bool terminada;

   // Devuelve true si la entrada estándar es una consola (se puede leer tecla por tecla).
   static bool esConsola(void);

   // Espera una tecla de la consola, sin mostrarla, y devuelve su código (teclas especiales: 256 + código).
   static int leerTecla(void);

   // Cuántas columnas ocupa un texto UTF-8 en la consola (las tildes ocupan dos bytes pero una columna).
   static int columnas(std::string texto);

   // Cambia el motivo que se ve a la derecha del campo: escribe el nuevo ("" = ninguno), tapa con espacios lo que
   // sobre del anterior y deja el cursor justo después del último carácter válido. No toca lo escrito.
   static void cambiarMotivo(std::string anterior, std::string nuevo);

   // Lee un campo de la consola tecla por tecla hasta que Enter lo confirme. Deja en 'escrito' lo aceptado.
   // Devuelve false si se terminó la entrada (Ctrl+C).
   static bool leerCampoConsola(int campo, int minimo, int maximo, std::string& escrito);

   // Lee un campo cuando la entrada no es una consola: cada línea se revisa como si sus caracteres fueran teclas
   // y el final de la línea fuera Enter; si algo se rechaza, se avisa y se lee otra línea.
   // Devuelve false si se terminó la entrada.
   static bool leerCampoLineas(int campo, int minimo, int maximo, std::string& escrito);

   // Lee un campo por consola o por líneas, según lo que sea la entrada. Devuelve false si se terminó la entrada.
   static bool leerCampo(int campo, int minimo, int maximo, std::string& escrito);
};

#endif
