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
#include "VentanaGrafica.h"
#include "ArchivoRegistros.h"
#include <string>

// Clase Menu
// Interfaz de consola: muestra los menús, lee y valida lo que escribe el usuario
// (con el Validador) y llama al SistemaAsistencia.
// Es la ÚNICA clase que consulta el reloj del sistema (<ctime>): de ahí salen la fecha y la hora
// de cada entrada o salida, sin pedirlas al usuario (decisión 46). Así el resto del sistema se puede probar con cualquier hora.
// Es dueña del SistemaAsistencia, de la VentanaGrafica y del ArchivoRegistros, y los libera al destruirse.
// Solo pide datos, llama a las clases y muestra resultados (decisión 31): lo gráfico está en VentanaGrafica
// y registros.txt en ArchivoRegistros.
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

protected:
private:
   // Pantalla «Administración» (decisión 64): registrar profesores, ver profesores, asignar clases y ver asistencias.
   void menuAdministrador(void);

   // Pantalla «Registro de asistencia» (decisión 64): el profesor marca su entrada o salida y ve sus asistencias.
   void menuProfesor(void);

   // Agregado en la ampliación (método privado): pantalla «Consultas avanzadas» (decisión 64), que busca, ordena
   // y relaciona los datos con las estructuras del sistema (árbol binario, trie, Shellsort, tablas hash y grafo).
   // Se repite hasta elegir 0 (volver) o hasta que se termine la entrada.
   void menuEstructuras(void);

   // Pide una cédula hasta que sea válida (Validador::validarCedula) y la devuelve.
   // Devuelve "" si se termina la entrada estándar.
   std::string leerCedula(void);

   // Devuelve la hora actual (solo horas y minutos) leída del reloj de la PC. No le pregunta nada al usuario
   // (decisión 46): para probar otra hora se cambia la hora de Windows.
   // Devuelve un Hora* NUEVO que quien llama debe liberar.
   Hora* obtenerHoraActual(void);

   // Devuelve la fecha actual leída del reloj de la PC, como texto "AAAA-MM-DD". No le pregunta nada al
   // usuario (decisión 46).
   std::string obtenerFechaActual(void);

   // Agregado en la ampliación (decisión 51; ajustado en la 54): pregunta «¿Abrir en ventana? (s/n)»; Teclado solo
   // deja escribir s o n y Enter confirma (decisión 63). Devuelve true con s. Fuera de Windows no pregunta nada y devuelve false.
   bool preguntarVentana(void);

   // Agregado en el hito 20 (decisión 54): le pide al sistema los datos del árbol de profesores (claves,
   // niveles y padres), se los pasa a la ventana y libera los arreglos al cerrarse la ventana.
   // Paso 48: recibe la cédula que se buscó; le pide al árbol el camino de esa búsqueda para que la ventana
   // lo resalte (el arreglo del camino también es de este método y se libera al cerrarse la ventana).
   void abrirArbolEnVentana(std::string cedulaBuscada);

   // Agregado en el paso 45: le pide al trie de cédulas los nodos de su dibujo (dígitos, claves, niveles y
   // padres), se los pasa a la ventana y libera los arreglos al cerrarse la ventana.
   void abrirTrieEnVentana(void);

   // Agregado en el hito 20 (decisión 54): arma el grafo con las franjas actuales, copia sus nombres y
   // aristas, y desde el paso 39 también el grupo DFS de cada vértice y la tabla de niveles BFS desde cada
   // vértice; se los pasa a la ventana y libera todo al cerrarse la ventana.
   void abrirGrafoEnVentana(void);

   // Agregado en el paso 42 (decisión 64): devuelve la fecha y la hora del reloj como "2026-12-20 · 07:15",
   // para la primera línea de cada pantalla.
   std::string textoFechaHora(void);

   // Agregado en el paso 42 (decisión 64): línea de estado de «Registro de asistencia» según la fecha del reloj:
   // "Hoy: día laborable", "Hoy: feriado (nombre)" o "Hoy: fin de semana".
   std::string estadoDelDia(void);

   // Agregado en el paso 42 (decisión 64): muestra las 7 franjas con sus ventanas de entrada y salida y lee el
   // número (1 a 7) con Teclado. Devuelve el número, o -1 si se terminó la entrada.
   int elegirFranja(void);

   SistemaAsistencia* sistema;   // sistema con los profesores y asistencias (el menú es su dueño)
   VentanaGrafica* ventana;      // ventana gráfica y modo de dibujo según la tarjeta (el menú es su dueño)
   ArchivoRegistros* registros;  // lectura y escritura de registros.txt (el menú es su dueño)


};

#endif
