// Archivo: Teclado.h
// Contiene la declaración de la clase Teclado, que lee números, aulas, opciones y respuestas s/n tecla por tecla
// sin dejar escribir caracteres inválidos (hito 21, decisión 63; el aula, paso 42).

#if !defined(__Proyecto_Teclado_h)
#define __Proyecto_Teclado_h

#include <string>

// Clase Teclado
// Responsabilidad: leer de la consola los datos que solo admiten ciertas teclas (cédula, NRC, aula, vértice del
// grafo, opciones de los menús y respuestas s/n) y rechazar cada tecla inválida en el momento, con el motivo junto al campo (prevención de
// errores). No conoce las reglas del sistema ni valida cédulas: solo filtra teclas. Los nombres no pasan por aquí:
// se leen con getline y se validan al presionar Enter (decisión 62).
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

   // Lee un aula con el formato fijo A-101 (paso 42): la primera tecla solo acepta una letra y la pasa a mayúscula,
   // el guion se escribe solo al escribir el primer dígito (o si se escribe a mano), y después solo se aceptan
   // 3 dígitos. Enter confirma si está completa; Retroceso borra la última tecla (y al borrar el primer dígito
   // también se quita el guion). Devuelve el aula ("A-101"), o "" si se terminó la entrada.
   static std::string leerAula(void);

   // Lee un vértice del grafo (paso 44). La primera tecla decide qué se escribe: un dígito empieza una cédula o un
   // NRC (solo dígitos, hasta 10; Enter confirma con 5 o con 10) y una letra empieza un aula (mismo manejo que
   // leerAula: mayúscula, guion automático y 3 dígitos). Enter con el campo vacío devuelve "" para volver.
   // También devuelve "" si se terminó la entrada.
   static std::string leerVertice(void);

   // Método puro (sin entrada ni salida): decide si la tecla se acepta en un campo que ya tiene 'texto' escrito.
   // Devuelve "" si se acepta, o el motivo del rechazo para mostrarlo junto al campo («solo dígitos»,
   // «opción entre 0 y 5», «presione Enter o Retroceso», etc.). Enter aceptado significa «confirmar».
   // - campo: getCampoDigitos(), getCampoOpcion(), getCampoSiNo(), getCampoAula() o getCampoVertice().
   // - minimo y maximo: en un campo de opción, el rango permitido; en un campo de dígitos, maximo es la cantidad
   //   de dígitos (minimo no se usa); en los campos s/n, de aula y de vértice no se usan.
   // - tecla: el código de la tecla. Enter es '\r' y Retroceso es '\b'; las teclas especiales (flechas, F1...)
   //   llegan como 256 + su código y nunca se aceptan.
   static std::string revisarTecla(int tecla, std::string texto, int campo, int minimo, int maximo);

   // Método puro: devuelve cómo queda el campo después de una tecla que revisarTecla ya aceptó.
   // Retroceso quita el último carácter; Enter no cambia nada; cualquier otra tecla se agrega al final.
   // En el campo de aula además: la letra pasa a mayúscula, el primer dígito trae el guion delante ("A" + '1' ->
   // "A-1") y al borrar el primer dígito también se quita el guion ("A-1" -> "A"). El vértice que empieza con una
   // letra se escribe igual que un aula.
   static std::string aplicarTecla(int tecla, std::string texto, int campo);

   // Códigos de los tipos de campo, para llamar a revisarTecla (sin enum, regla 3)
   static int getCampoDigitos(void);
   static int getCampoOpcion(void);
   static int getCampoSiNo(void);
   static int getCampoAula(void);
   static int getCampoVertice(void);

private:
   // Tipos de campo
   static const int CAMPO_DIGITOS = 1;
   static const int CAMPO_OPCION = 2;
   static const int CAMPO_SI_NO = 3;
   static const int CAMPO_AULA = 4;
   static const int CAMPO_VERTICE = 5;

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

   // Cambia el motivo que se ve a la derecha del campo: escribe el nuevo ("" = ninguno), tapa con espacios lo que
   // sobre del anterior y deja el cursor justo después del último carácter válido. No toca lo escrito.
   static void cambiarMotivo(std::string anterior, std::string nuevo);

   // Cambia lo escrito en pantalla de 'anterior' a 'nuevo': borra con "\b \b" lo que sobra del anterior y escribe
   // lo que le falta al nuevo (los dos difieren solo al final). Solo caracteres de un byte.
   static void cambiarEscrito(std::string anterior, std::string nuevo);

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
