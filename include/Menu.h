/***********************************************************************
 * Module:  Menu.h
 * Author:  gdann
 * Modified: martes, 3 de noviembre de 2026 11:22:21
 * Purpose: Declaration of the class Menu
 ***********************************************************************/

// Archivo: Menu.h
// Contiene la declaración de la clase Menu, la interfaz de consola del sistema.

#if !defined(__Proyecto_Menu_h)
#define __Proyecto_Menu_h

class SistemaAsistencia;

#include "SistemaAsistencia.h"
#include "Hora.h"
#include <string>

// Clase Menu
// Interfaz de consola: muestra los menús, lee y valida lo que escribe el usuario
// (con el Validador) y llama al SistemaAsistencia.
// Es la ÚNICA clase que consulta el reloj del sistema (<ctime>): de ahí salen la fecha y la hora
// de cada entrada o salida, sin pedirlas al usuario (decisión 46). Así el resto del sistema se puede probar con cualquier hora.
// Es dueña del SistemaAsistencia y lo libera al destruirse.
class Menu
{
public:
   // Crea el menú y su SistemaAsistencia vacío.
   Menu();

   // Libera el SistemaAsistencia (y con él todos los profesores, franjas y asistencias).
   ~Menu();

   // Copia bloqueada: una copia compartiría el mismo sistema y al destruirse
   // ambos menús harían delete dos veces de la misma memoria.
   Menu(const Menu&) = delete;
   Menu& operator=(const Menu&) = delete;

   // Muestra el menú principal y atiende las opciones hasta que el usuario elige salir
   // (o se termina la entrada estándar).
   void iniciar(void);

   // Agregado en la ampliación (decisión 50): explica por qué se rechazaría una entrada (entrada == true)
   // o una salida (false) con esa cédula, fecha y hora. Revisa las causas en orden y devuelve UN solo mensaje,
   // más la próxima ventana disponible de ese día si existe. Devuelve "" si no hay ningún motivo de rechazo.
   // Es público y static (recibe el sistema) para poder probarlo sin teclado ni reloj. No modifica ni libera nada.
   static std::string motivoRechazo(const SistemaAsistencia* sistema, std::string cedula, std::string fecha,
                                    Hora* hora, bool entrada);

   // --- Cálculos para la ventana y la tarjeta gráfica (decisiones 51 y 52) ---
   // Son públicos y static porque no dependen de Windows ni del teclado: así se pueden probar.

   // Devuelve true si el nombre de la tarjeta gráfica contiene NVIDIA, AMD o RADEON (sin distinguir
   // mayúsculas): el programa usa entonces el modo avanzado. Con cualquier otro, o "", devuelve false.
   static bool esModoAvanzado(std::string tarjeta);

   // Divide un área de ese tamaño (menos un margen a cada lado) en total partes iguales y devuelve el
   // centro de la parte indice (desde 0), en píxeles. Como es una proporción del tamaño, el dibujo se
   // adapta solo cuando la ventana cambia. Si total es menor que 1 devuelve el centro del área.
   static int posicionEnArea(int indice, int total, int tamano, int margen);

   // Devuelve el alto de letra en píxeles (entre 8 y 22) con el que un texto de esa cantidad de letras
   // cabe en una celda de anchoCelda x altoCelda.
   static int tamanoLetra(int anchoCelda, int altoCelda, int letras);

protected:
private:
   // Menú del administrador: registrar profesores, asignar franjas y consultar.
   void menuAdministrador(void);

   // Menú del profesor: registrar entrada, registrar salida y ver sus asistencias.
   void menuProfesor(void);

   // Agregado en la ampliación (método privado): submenú «Búsquedas y consultas»,
   // que muestra las estructuras de búsqueda del sistema (árbol binario, trie, tablas hash y grafo).
   // Se repite hasta elegir 0 (volver) o hasta que se termine la entrada.
   void menuEstructuras(void);

   // Pide una cédula hasta que sea válida (Validador::validarCedula) y la devuelve.
   // Devuelve "" si se termina la entrada estándar.
   std::string leerCedula(void);

   // Toma la hora actual (solo horas y minutos) del reloj de la PC, sin preguntar (decisión 46).
   // Para probar otra hora se cambia la hora de Windows.
   // Devuelve un Hora* NUEVO que quien llama debe liberar.
   Hora* leerHora(void);

   // Toma la fecha actual del reloj de la PC, sin preguntar (decisión 46).
   // Devuelve el texto "AAAA-MM-DD".
   std::string leerFecha(void);

   // Agregado en la ampliación (decisión 42): agrega al final de registros.txt una línea
   // "número | TIPO | datos" por una operación que salió bien. Si el archivo no existe, lo crea
   // con dos líneas de comentario. Si no se puede escribir, avisa y el programa sigue en memoria.
   void guardarRegistro(std::string tipo, std::string datos);

   // Agregado en la ampliación (decisión 42): lee registros.txt al iniciar y vuelve a aplicar
   // cada línea con los métodos normales del sistema, así se cumplen otra vez todas las reglas.
   // Informa las líneas con formato inválido, las rechazadas y los saltos de numeración.
   // Si el archivo no existe, no hace nada (el sistema empieza vacío).
   void cargarRegistros(void);

   // Agregado en la ampliación: devuelve el valor del campo "nombre=valor" de una línea de
   // registros.txt (el texto hasta el siguiente " |" o el final). Devuelve "" si no lo encuentra.
   std::string valorCampo(std::string linea, std::string campo) const;

   // Agregado en la ampliación (decisión 52): averigua el nombre de la tarjeta gráfica con PowerShell y, si
   // no responde, con wmic. Devuelve los nombres separados por " / " si hay varias, o "" si no se pudo
   // leer. Se llama una sola vez, al iniciar. Fuera de Windows devuelve "".
   std::string leerTarjetaGrafica(void) const;

   // Agregado en la ampliación (decisión 51): pregunta «¿Abrir en ventana? (s/n)» y, con s, abre la ventana
   // con ese dibujo (DIBUJO_ARBOL o DIBUJO_GRAFO). Fuera de Windows no pregunta nada.
   void preguntarVentana(int dibujo);

   // --- Métodos de la ventana (decisión 51), implementados en MenuVentana.cpp solo para Windows ---
   // Los parámetros ventana y contexto son tipos de Windows (HWND y HDC). Aquí se declaran como void*
   // para no incluir <windows.h> en este archivo, que usan las demás clases.

   // Abre la ventana con ese dibujo y espera hasta que el usuario la cierre.
   void abrirVentana(int dibujo);

   // Dibuja el contenido de la ventana según su tamaño actual. Windows lo pide al mostrarla y cada vez
   // que cambia de tamaño.
   void pintarVentana(void* ventana) const;

   // Dibuja el fondo, el título y el árbol o el grafo en un área de ancho x alto píxeles.
   void dibujarContenido(void* contexto, int ancho, int alto) const;

   // Dibuja el árbol binario de profesores.
   void dibujarArbol(void* contexto, int ancho, int alto) const;

   // Dibuja el grafo: profesores a la izquierda, aulas a la derecha y una línea por cada conexión.
   void dibujarGrafo(void* contexto, int ancho, int alto) const;

   // Dibuja una caja con texto centrada en (x, y). En modo básico ignora el color.
   void dibujarCaja(void* contexto, int x, int y, int letra, std::string texto,
                    unsigned long color, bool redondeada) const;

   // Escribe un texto centrado en (x, y) con ese alto de letra y ese color.
   void escribirTexto(void* contexto, int x, int y, int letra, std::string texto, unsigned long color) const;

   // Qué se dibuja en la ventana (sin enum, regla 3)
   static const int DIBUJO_ARBOL = 1;
   static const int DIBUJO_GRAFO = 2;

   SistemaAsistencia* sistema;   // sistema con los profesores y asistencias (el menú es su dueño)
   int ultimoNumeroRegistro;     // número de la última línea de registros.txt (0 si está vacío)
   bool modoAvanzado;            // true con tarjeta NVIDIA o AMD: colores, doble búfer y ramas Unicode
   int dibujoActual;             // lo que muestra la ventana: DIBUJO_ARBOL o DIBUJO_GRAFO


};

#endif
