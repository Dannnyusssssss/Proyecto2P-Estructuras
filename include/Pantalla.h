// Archivo: Pantalla.h
// Contiene la declaración de la clase Pantalla, que arma el texto de las pantallas del menú con el estilo A
// (hito 22, decisión 64): encabezado, separadores, listas de opciones, mensajes y los colores de la consola.

#if !defined(__Proyecto_Pantalla_h)
#define __Proyecto_Pantalla_h

#include <string>

// Clase Pantalla
// Responsabilidad: dar formato a lo que se ve en la consola. Recibe textos ya listos (la sección, el estado, las
// opciones) y devuelve el texto alineado a un ancho fijo y con sus colores, para que Menu lo escriba. No lee el
// teclado, no consulta el reloj y no conoce a SistemaAsistencia: Menu decide el flujo y le pasa los datos.
// Solo tiene métodos static (igual que Validador). Como devuelve textos, se prueba con doctest.
// Colores (secuencias ANSI): cian para el título del sistema y la sección, amarillo para los números de opción,
// gris para los separadores, la fecha y la línea de estado, verde para lo que salió bien y rojo para rechazos y
// errores. Solo se usan si activarColores() confirmó que la salida es una consola; si no, el texto sale limpio.
class Pantalla
{
public:
   // Ancho de todas las pantallas, en columnas.
   static int getAncho(void);

   // Cuántas columnas ocupa un texto UTF-8 en la consola: las letras con tilde, la ñ, «─» y «›» ocupan varios
   // bytes pero una sola columna, y las secuencias de color (ESC [ ... m) no ocupan ninguna.
   static int columnas(std::string texto);

   // Prepara la consola para los colores. Se llama una sola vez, al iniciar el menú. En Windows activa el
   // procesamiento de secuencias ANSI de la consola; si la salida no es una consola (tubería o archivo) o no se
   // pudo activar, los colores quedan apagados. Fuera de Windows quedan apagados.
   static void activarColores(void);

   // Enciende o apaga los colores a mano (lo usan las pruebas) y dice si están encendidos.
   static void setColores(bool activos);
   static bool getColores(void);

   // Texto en verde (operación exitosa) o en rojo (rechazo o error), sin salto de línea.
   // Con los colores apagados devuelven el texto tal cual.
   static std::string exito(std::string texto);
   static std::string error(std::string texto);

   // Línea de separación: «─» repetido a lo ancho de la pantalla (en gris), con salto de línea.
   static std::string separador(void);

   // Una línea con un texto a la izquierda y otro a la derecha, rellenando con espacios hasta el ancho. Si no
   // caben, los separa con dos espacios (la línea queda más larga, pero no se corta nada). Con salto de línea.
   static std::string dosLados(std::string izquierda, std::string derecha);

   // Encabezado de una pantalla de menú (tres líneas, cada una con salto de línea):
   //   SISTEMA DE ASISTENCIA DOCENTE ............................ fechaHora
   //   seccion ...................................................... estado
   //   ─────────────────────────────────────────────────────────────────────
   static std::string encabezado(std::string fechaHora, std::string seccion, std::string estado);

   // Una opción numerada: "  1  nombre", con el número en amarillo. Si tecnica no está vacía (paso 44), va a la
   // derecha, pegada al borde y en gris ("árbol binario"). Con salto de línea.
   static std::string opcion(int numero, std::string nombre, std::string tecnica = "");

   // Pantalla de menú completa: encabezado, las 'cantidad' opciones numeradas desde 1, la opción 0 con textoCero
   // («Volver» o «Salir»), un separador y la invitación «Opción › » (sin salto de línea).
   // nombres es un arreglo de 'cantidad' textos. tecnicas (paso 44) es opcional: un arreglo de 'cantidad' textos
   // que van a la derecha de cada opción, o nullptr para no mostrar nada (lo usa solo Consultas avanzadas).
   static std::string menu(std::string fechaHora, std::string seccion, std::string estado,
                           const std::string* nombres, int cantidad, std::string textoCero,
                           const std::string* tecnicas = nullptr);

   // Línea corta que dice qué se está viendo, seguida de un separador. Va al comienzo de cada resultado.
   static std::string titulo(std::string texto);

   // Mensaje de rechazo en rojo: qué pasó y, en la línea siguiente con sangría, por qué (si detalle no está vacío).
   // Ejemplo: mensaje("Entrada rechazada.", "La ventana de entrada ya se cerró.").
   static std::string mensaje(std::string que, std::string detalle);

   // Texto que pide un dato, terminado en « › » (sin salto de línea): "Cédula (10 dígitos) › ".
   static std::string pregunta(std::string texto);

   // Cantidad con su palabra en singular o plural: contar(1, "profesor", "profesores") -> "1 profesor".
   static std::string contar(int cantidad, std::string singular, std::string plural);

private:
   static const int ANCHO = 72;   // columnas de todas las pantallas: cabe en una consola de 80 sin cortarse

   // Códigos de color ANSI (el número que va entre "ESC [" y "m")
   static const int COLOR_ROJO = 31;
   static const int COLOR_VERDE = 32;
   static const int COLOR_AMARILLO = 33;
   static const int COLOR_CIAN = 36;
   static const int COLOR_GRIS = 90;

   // true si se pueden usar colores; empieza apagado, así las pruebas y las tuberías reciben texto limpio
   static bool colores;

   // Devuelve el texto repetido 'veces' veces ("" si veces es 0 o menos).
   static std::string repetir(std::string texto, int veces);

   // Envuelve el texto en la secuencia del color y la de volver al color normal; sin colores, lo deja igual.
   static std::string pintar(std::string texto, int color);
};

#endif
