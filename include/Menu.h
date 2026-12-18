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

protected:
private:
   // Menú del administrador: registrar profesores, asignar franjas y consultar.
   void menuAdministrador(void);

   // Menú del profesor: registrar entrada, registrar salida y ver sus asistencias.
   void menuProfesor(void);

   // Agregado en la ampliación (método privado): submenú «Búsquedas y consultas»,
   // que muestra las estructuras de búsqueda del sistema (árbol binario, trie y tablas hash).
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

   SistemaAsistencia* sistema;   // sistema con los profesores y asistencias (el menú es su dueño)
   int ultimoNumeroRegistro;     // número de la última línea de registros.txt (0 si está vacío)


};

#endif
