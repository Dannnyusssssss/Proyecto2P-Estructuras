/***********************************************************************
 * Module:  Menu.cpp
 * Author:  gdann
 * Modified: martes, 3 de noviembre de 2026 11:22:21
 * Purpose: Implementation of the class Menu
 ***********************************************************************/

// Archivo: Menu.cpp
// Contiene la implementación de la clase Menu.
// Los nombres y apellidos se leen por líneas completas con std::getline y se validan al presionar Enter.
// La cédula, el NRC, el aula, los vértices del grafo, las opciones y las respuestas s/n se leen con Teclado, que
// no deja escribir teclas inválidas (decisión 63).
// Los colores los pone Pantalla: verde para lo que salió bien y rojo para rechazos y errores (decisión 64).
// La fecha y la hora de cada registro no se escriben: salen del reloj de la PC (decisión 46).
// Las pantallas siguen el estilo A (decisión 64): Pantalla arma los textos y este archivo decide el flujo.

#include "SistemaAsistencia.h"
#include "Menu.h"
#include "Validador.h"
#include "Feriados.h"
#include "Teclado.h"
#include "Pantalla.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <cstdlib>   // para system(): solo configura la consola en Windows (decisión 23)

////////////////////////////////////////////////////////////////////////
// Name:       Menu::Menu()
// Purpose:    Implementation of Menu::Menu()
// Return:     
////////////////////////////////////////////////////////////////////////

// Crea el sistema con new; el menú es su dueño.
// La ventana gráfica y el archivo de registros también se crean con new (el menú es su dueño).
// La tarjeta no se consulta aquí ni se lee registros.txt: las dos cosas se hacen en iniciar().
Menu::Menu() : sistema(new SistemaAsistencia()), ventana(new VentanaGrafica()),
               registros(new ArchivoRegistros("registros.txt"))
{
}

////////////////////////////////////////////////////////////////////////
// Name:       Menu::~Menu()
// Purpose:    Implementation of Menu::~Menu()
// Return:     
////////////////////////////////////////////////////////////////////////

// Al liberar el sistema se liberan en cascada sus listas y todo lo que contienen.
Menu::~Menu()
{
   delete sistema;
   sistema = nullptr;
   delete ventana;   // la ventana no tiene datos propios que liberar: solo se libera el objeto
   ventana = nullptr;
   delete registros;   // tampoco el archivo: se abre y se cierra en cada operación
   registros = nullptr;
}

////////////////////////////////////////////////////////////////////////
// Name:       Menu::iniciar()
// Purpose:    Implementation of Menu::iniciar()
// Return:     void
////////////////////////////////////////////////////////////////////////

// Bucle de la pantalla de inicio (decisión 64): se repite hasta elegir 0 o hasta que se termine la entrada.
void Menu::iniciar(void)
{
   // Solo se compila en Windows: en otros sistemas el comando chcp no existe
#ifdef _WIN32
   // chcp 65001 cambia la página de códigos de la consola a UTF-8,
   // para que las tildes y la ñ lleguen bien al programa.
   // "> nul" oculta el mensaje "Página de códigos activa: 65001".
   system("chcp 65001 > nul");
#endif

   // Decisión 64: colores de la consola (secuencias ANSI). Pantalla los enciende solo si la salida es una
   // consola; con la entrada y la salida redirigidas a archivos, el texto sale sin códigos de color
   Pantalla::activarColores();

   // Decisiones 52 y 54: la ventana lee la tarjeta gráfica una sola vez y con ella elige el modo de dibujo;
   // el menú solo muestra el resultado
   std::string tarjeta = ventana->detectarTarjeta();
   std::cout << "Tarjeta gráfica: " << (tarjeta.empty() ? "no detectada" : tarjeta)
             << " (modo " << (ventana->getModoAvanzado() ? "avanzado" : "básico") << ")" << std::endl;

   // Decisiones 42 y 55: antes de mostrar el menú se recuperan las operaciones guardadas en registros.txt.
   // ArchivoRegistros las repite con los métodos del sistema y muestra los avisos y el resumen
   registros->cargar(sistema);

   // Opciones de la pantalla de inicio (decisión 64). Son textos de la interfaz, no datos del sistema
   std::string nombres[3] = {"Administración", "Registro de asistencia", "Consultas avanzadas"};
   while (true)
   {
      // Línea de estado: se calcula del sistema cada vez que se muestra la pantalla (nada quemado)
      std::string estado = Pantalla::contar(sistema->getCantidadProfesores(), "profesor", "profesores") + " · " +
                           Pantalla::contar(sistema->getCantidadClases(), "clase", "clases") + " · " +
                           Pantalla::contar(sistema->getCantidadAsistencias(), "asistencia", "asistencias");
      std::cout << std::endl
                << Pantalla::menu(textoFechaHora(), "INICIO", estado, nombres, 3, "Salir");

      // Decisión 63: solo se puede escribir una tecla del 0 al 3 y Enter la confirma.
      // -1 significa que se terminó la entrada (fin de archivo o Ctrl+C): no hay nada más que leer
      int opcion = Teclado::leerOpcion(0, 3);
      if (opcion == -1)
      {
         return;
      }
      if (opcion == 1)
      {
         menuAdministrador();
      }
      else if (opcion == 2)
      {
         menuProfesor();
      }
      else if (opcion == 3)
      {
         menuEstructuras();
      }
      else   // opcion == 0: Teclado no deja elegir nada fuera del 0 al 3
      {
         std::cout << "Hasta pronto." << std::endl;
         return;
      }
   }
}

////////////////////////////////////////////////////////////////////////
// Name:       Menu::menuAdministrador()
// Purpose:    Implementation of Menu::menuAdministrador()
// Return:     void
////////////////////////////////////////////////////////////////////////

// Bucle de la pantalla de administración (decisión 64): se repite hasta elegir 0 (volver).
void Menu::menuAdministrador(void)
{
   std::string nombres[5] = {"Registrar profesor", "Ver profesores y sus clases", "Asignar clase",
                             "Ver todas las asistencias", "Ver asistencias de un profesor"};
   while (true)
   {
      // Línea de estado: profesores y clases del sistema en este momento
      std::string estado = Pantalla::contar(sistema->getCantidadProfesores(), "profesor", "profesores") + " · " +
                           Pantalla::contar(sistema->getCantidadClases(), "clase", "clases");
      std::cout << std::endl
                << Pantalla::menu(textoFechaHora(), "ADMINISTRACIÓN", estado, nombres, 5, "Volver");

      // Decisión 63: una tecla del 0 al 5, confirmada con Enter
      int opcion = Teclado::leerOpcion(0, 5);
      if (opcion == -1)
      {
         return;   // se terminó la entrada
      }

      if (opcion == 0)
      {
         return;
      }
      else if (opcion == 1)
      {
         // --- Registrar profesor ---
         std::cout << std::endl << Pantalla::titulo("Registrar profesor");
         std::string cedula = leerCedula();   // ya validada con el algoritmo de módulo 10
         if (cedula.empty())
         {
            return;   // se terminó la entrada
         }

         // Decisión 62: la cédula repetida se revisa apenas se escribe, antes de pedir el nombre y el apellido.
         // Si ya existe, se avisa y se vuelve al menú de administración sin pedir nada más
         if (sistema->existeProfesor(cedula))
         {
            std::cout << Pantalla::mensaje("No se puede registrar el profesor.", "Ya existe un profesor con esa cédula.");
            continue;   // todavía no se creó ningún Profesor, así que no hay nada que liberar
         }

         // Nombre: se repite hasta que pase el Validador (solo letras, tildes y ñ, y que parezca real: decisión 65).
         // Si se rechaza, motivoNombre dice qué regla falló ("«Juuuan» tiene una letra repetida 3 veces seguidas")
         std::string nombre;
         while (true)
         {
            std::cout << Pantalla::pregunta("Nombre");
            if (!std::getline(std::cin, nombre))
            {
               return;
            }
            std::string motivo = Validador::motivoNombre(nombre);   // "" si es válido
            if (motivo.empty())
            {
               break;
            }
            std::cout << Pantalla::error("Nombre no válido: " + motivo + ".") << std::endl;
         }
         // Decisión 65: ya validado, se guarda con mayúscula inicial en cada palabra ("maría josé" -> "María José").
         // Así se muestra y así se escribe en registros.txt
         nombre = Validador::normalizarNombre(nombre);

         // Apellido: mismas reglas que el nombre
         std::string apellido;
         while (true)
         {
            std::cout << Pantalla::pregunta("Apellido");
            if (!std::getline(std::cin, apellido))
            {
               return;
            }
            std::string motivo = Validador::motivoNombre(apellido);
            if (motivo.empty())
            {
               break;
            }
            std::cout << Pantalla::error("Apellido no válido: " + motivo + ".") << std::endl;
         }
         apellido = Validador::normalizarNombre(apellido);

         // Los datos ya se validaron y la cédula no estaba repetida al leerla; agregarProfesor lo
         // vuelve a comprobar por dentro como protección (decisión 62)
         Profesor* profesor = new Profesor(cedula, nombre, apellido);
         if (sistema->agregarProfesor(profesor))
         {
            std::cout << Pantalla::exito("Profesor registrado: " + nombre + " " + apellido + " (" + cedula + ").") << std::endl;
            // Solo las operaciones exitosas se guardan en registros.txt (decisiones 42 y 55)
            if (!registros->guardarProfesor(cedula, nombre, apellido))
            {
               // No se pudo escribir (archivo bloqueado, disco lleno o número máximo): el sistema ya la tiene en memoria
               std::cout << Pantalla::error("Aviso: no se pudo guardar en registros.txt; la operación queda solo en memoria.")
                         << std::endl;
            }
         }
         else
         {
            std::cout << Pantalla::mensaje("No se puede registrar el profesor.", "Ya existe un profesor con esa cédula.");
            delete profesor;   // rechazado: el menú sigue siendo su dueño y lo libera (decisión 4)
         }
      }
      else if (opcion == 2)
      {
         // --- Ver profesores (con sus franjas) ---
         std::cout << std::endl
                   << Pantalla::titulo("Profesores registrados y sus clases (" +
                                       Pantalla::contar(sistema->getCantidadProfesores(), "profesor", "profesores") +
                                       ")");
         sistema->mostrarProfesores();
      }
      else if (opcion == 3)
      {
         // --- Asignar clase (decisión 12: se elige una de las 7 franjas predefinidas) ---
         std::cout << std::endl << Pantalla::titulo("Asignar clase: franja, aula y NRC");
         std::string cedula = leerCedula();
         if (cedula.empty())
         {
            return;
         }

         // Decisión 29: apenas se tiene una cédula con formato válido, se comprueba que el profesor
         // esté registrado. Si no lo está, no tiene sentido pedir la franja ni el aula
         if (!sistema->existeProfesor(cedula))
         {
            // Mismo motivo que en el registro de asistencia (decisión 28)
            std::cout << Pantalla::mensaje("No se puede asignar la clase.", "El profesor no está registrado.");
            // continue repite el bucle del menú de administración (return volvería al inicio).
            // Todavía no se creó ninguna FranjaHoraria ni Hora*, así que no hay nada que liberar
            continue;
         }

         // Número de franja (decisiones 12 y 63): lista de las 7 franjas y una tecla del 1 al 7
         int numero = elegirFranja();
         if (numero == -1)
         {
            return;   // se terminó la entrada
         }

         // Hora de inicio del bloque elegido: la franja n empieza a las 7 + 2*(n-1) horas
         int horaInicio = 7 + 2 * (numero - 1);
         std::ostringstream inicio;   // la misma hora como texto HH:MM ("07:00"), para consultar y guardar
         inicio << std::setw(2) << std::setfill('0') << horaInicio << ":00";
         std::ostringstream horario;  // "07:00 - 09:00", para los mensajes
         horario << inicio.str() << " - " << std::setw(2) << std::setfill('0') << (horaInicio + 2) << ":00";

         // Decisión 62: apenas se elige la franja se revisa que el profesor no la tenga ya,
         // antes de pedir el aula. Si la tiene, se avisa y se vuelve al menú de administración
         if (sistema->tieneFranja(cedula, inicio.str()))
         {
            std::cout << Pantalla::mensaje("No se puede asignar la clase.",
                                           "El profesor ya tiene la franja " + horario.str() + ".");
            continue;   // todavía no se creó ninguna FranjaHoraria ni Hora*
         }

         // Aula (paso 42): una letra, un guion y 3 dígitos. Teclado pasa la letra a mayúscula, escribe el guion
         // solo y no confirma hasta tener los 3 dígitos, así que el aula llega completa y en mayúsculas
         std::cout << Pantalla::pregunta("Aula (ej. A-101)");
         std::string aula = Teclado::leerAula();
         if (aula.empty())
         {
            return;   // se terminó la entrada
         }
         // Protección: con Teclado siempre pasa, pero el formato lo decide Validador (regla 9)
         if (!Validador::validarAula(aula))
         {
            std::cout << Pantalla::error("Aula inválida: una letra, un guion y 3 dígitos (ej. A-101).") << std::endl;
            continue;   // todavía no se creó ninguna FranjaHoraria ni Hora*
         }

         // Decisión 62: apenas se escribe el aula se revisa que no esté ocupada en esa franja
         // (sin distinguir mayúsculas, decisión 25). Como el profesor no tiene esa franja (se revisó
         // arriba), quien la ocupa es otro profesor; se muestra su cédula
         std::string ocupante;   // aulaOcupada deja aquí la cédula de quien la tiene
         if (sistema->aulaOcupada(aula, inicio.str(), ocupante))
         {
            std::cout << Pantalla::mensaje("No se puede asignar la clase.",
                                           "El aula " + aula + " ya está ocupada a las " + inicio.str() +
                                           " por el profesor " + ocupante + ".");
            continue;   // todavía no se creó ninguna FranjaHoraria ni Hora*
         }

         // NRC (decisión 59): obligatorio en el menú, 5 dígitos. Decisión 63: Teclado solo deja escribir dígitos,
         // no más de 5, y Enter no confirma hasta tenerlos todos, así que no puede quedar vacío ni incompleto.
         // Vacío solo se acepta al cargar líneas antiguas de registros.txt
         std::cout << Pantalla::pregunta("NRC (5 dígitos)");
         std::string nrc = Teclado::leerDigitos(5);
         if (nrc.empty())
         {
            return;   // se terminó la entrada
         }
         // Protección: con Teclado siempre pasa, pero el formato lo decide Validador (regla 9)
         if (!Validador::validarNRC(nrc))
         {
            std::cout << Pantalla::error("NRC inválido: escriba exactamente 5 dígitos.") << std::endl;
            continue;
         }

         // Decisión 62: apenas se escribe el NRC se revisa que no sea de otro profesor. Si es de este
         // mismo profesor se acepta (puede dictar la misma clase en otra franja)
         std::string duenoNrc;   // nrcAsignado deja aquí la cédula de quien ya usa ese NRC
         if (sistema->nrcAsignado(nrc, duenoNrc) && duenoNrc != cedula)
         {
            std::cout << Pantalla::mensaje("No se puede asignar la clase.",
                                           "El NRC " + nrc + " ya pertenece al profesor " + duenoNrc + ".");
            continue;   // todavía no se creó ninguna FranjaHoraria ni Hora*
         }

         // El menú crea la franja con las horas del bloque elegido; la franja se queda con ambas horas
         FranjaHoraria* franja = new FranjaHoraria(new Hora(horaInicio, 0), new Hora(horaInicio + 2, 0),
                                                   aula, cedula, nrc);
         if (sistema->agregarFranja(cedula, franja))
         {
            std::cout << Pantalla::exito("Clase asignada: " + horario.str() + " · Aula " + aula + " · NRC " + nrc + ".")
                      << std::endl;   // el profesor es el dueño de la franja
            // Se guarda la hora de inicio del bloque con dos dígitos ("07:00") y el aula en mayúsculas.
            // No se usa la variable franja: ahora es del profesor y solo hacen falta estos datos
            if (!registros->guardarClase(sistema, cedula, inicio.str(), aula, nrc))
            {
               // No se pudo escribir (archivo bloqueado, disco lleno o número máximo): el sistema ya la tiene en memoria
               std::cout << Pantalla::error("Aviso: no se pudo guardar en registros.txt; la operación queda solo en memoria.")
                         << std::endl;
            }
         }
         else
         {
            // No debería ocurrir: el profesor, la franja repetida, el aula ocupada y el NRC ya se revisaron al
            // leer cada dato (decisión 62). agregarFranja repite todas las reglas por dentro como protección
            std::cout << Pantalla::mensaje("No se puede asignar la clase.",
                                           "Verifique que el profesor no tenga ya esa franja y que el aula no esté "
                                           "ocupada en ese horario por otro profesor.");
            delete franja;   // rechazada: el menú la libera, junto con sus dos horas (decisión 4)
         }
      }
      else if (opcion == 4)
      {
         // --- Ver todas las asistencias (ordenadas con Shellsort, decisión 61) ---
         std::cout << std::endl
                   << Pantalla::titulo("Todas las asistencias, por fecha y hora de inicio (" +
                                       Pantalla::contar(sistema->getCantidadAsistencias(), "asistencia",
                                                        "asistencias") + ")");
         // Paso 47: el reloj lo lee el menú y se lo pasa al sistema, para que cada salida que falta diga
         // "pendiente" (todavía se puede marcar) o "no la marcó" (su ventana ya pasó)
         Hora* ahora = obtenerHoraActual();   // objeto nuevo: el menú es su dueño
         sistema->mostrarAsistencias(obtenerFechaActual(), ahora);
         delete ahora;
      }
      else   // opcion == 5: Teclado no deja elegir nada fuera del 0 al 5
      {
         // --- Ver asistencias de un profesor ---
         std::cout << std::endl << Pantalla::titulo("Asistencias de un profesor");
         std::string cedula = leerCedula();
         if (cedula.empty())
         {
            return;
         }
         std::cout << std::endl
                   << Pantalla::titulo("Asistencias del profesor " + cedula + ", por fecha y hora de inicio");
         Hora* ahora = obtenerHoraActual();   // paso 47: reloj para las salidas que faltan; el menú la libera
         sistema->mostrarAsistenciaProfesor(cedula, obtenerFechaActual(), ahora);
         delete ahora;
      }
   }
}

////////////////////////////////////////////////////////////////////////
// Name:       Menu::menuProfesor()
// Purpose:    Implementation of Menu::menuProfesor()
// Return:     void
////////////////////////////////////////////////////////////////////////

// Pantalla «Registro de asistencia» (decisiones 28 y 64): primero pide la cédula y comprueba que el profesor
// esté registrado; si no lo está, vuelve al inicio sin mostrar las opciones. Si lo está, repite la pantalla
// hasta elegir 0 (volver), usando esa cédula en todas las opciones.
void Menu::menuProfesor(void)
{
   // Encabezado antes de pedir la cédula, para que se vea en qué sección se está y cómo está el día
   std::cout << std::endl
             << Pantalla::encabezado(textoFechaHora(), "REGISTRO DE ASISTENCIA", estadoDelDia());

   // La cédula se pide una sola vez, antes de mostrar las opciones.
   // leerCedula repite la petición hasta que el formato sea válido (Validador::validarCedula)
   std::string cedula = leerCedula();
   if (cedula.empty())
   {
      return;   // se terminó la entrada: no hay nada más que leer
   }

   // Si la cédula es válida pero nadie la registró, no tiene sentido mostrar las opciones:
   // se avisa y se vuelve al inicio sin pedir nada más
   if (!sistema->existeProfesor(cedula))
   {
      std::cout << Pantalla::mensaje("No se puede entrar al registro de asistencia.", "El profesor no está registrado.");
      return;
   }

   // A partir de aquí la variable local cedula identifica al profesor mientras esté dentro
   // de la sección: las opciones 1, 2 y 3 la usan sin volver a pedirla. Al elegir 0 se sale
   // y la variable desaparece, así que la próxima vez se vuelve a pedir la cédula.
   // No se guarda como atributo de Menu porque solo importa durante esta visita
   std::string nombres[3] = {"Marcar entrada", "Marcar salida", "Ver mis asistencias"};
   while (true)
   {
      // La sección lleva la cédula para que el profesor vea con qué cédula está marcando
      std::cout << std::endl
                << Pantalla::menu(textoFechaHora(), "REGISTRO DE ASISTENCIA · " + cedula, estadoDelDia(),
                                  nombres, 3, "Volver");

      // Decisión 63: una tecla del 0 al 3, confirmada con Enter
      int opcion = Teclado::leerOpcion(0, 3);
      if (opcion == -1)
      {
         return;   // se terminó la entrada
      }

      if (opcion == 0)
      {
         return;
      }
      else if (opcion == 1 || opcion == 2)
      {
         // --- Marcar entrada (1) o salida (2): mismos datos, distinta regla ---
         // La cédula ya se pidió y comprobó al entrar. La fecha y la hora no se piden:
         // salen del reloj de la PC, como en un sistema de asistencia real (decisión 46)
         bool esEntrada = (opcion == 1);
         std::string fecha = obtenerFechaActual();   // fecha de hoy según el reloj de la PC
         Hora* hora = obtenerHoraActual();   // objeto nuevo: el menú es su dueño y lo libera al final

         // Se muestran antes de registrar, para que el profesor sepa con qué datos se evalúa su registro
         std::cout << std::endl
                   << Pantalla::titulo(std::string(esEntrada ? "Marcar entrada" : "Marcar salida") +
                                       " · Fecha: " + fecha + " · Hora: " + hora->toString());

         // Primera barrera (decisión 50): se busca el motivo concreto por el que el registro no se podría
         // hacer, incluido el fin de semana. Si hay uno, se muestra y no se intenta registrar.
         // El sistema repite todas las reglas en registrarEntrada y registrarSalida como protección
         std::string motivo = motivoRechazo(sistema, cedula, fecha, hora, esEntrada);
         std::string rechazo = esEntrada ? "Entrada rechazada." : "Salida rechazada.";

         // Decisión 58: en un feriado nacional se muestra el aviso con su nombre, tal cual, y no se intenta
         // registrar. Si además es fin de semana, manda el aviso del fin de semana (va antes en el orden de
         // causas), por eso se comprueba que no lo sea
         std::string feriado = Feriados::nombreFeriado(fecha);
         if (!feriado.empty() && !Validador::esFinDeSemana(fecha))
         {
            std::cout << Pantalla::mensaje(rechazo, "Hoy es feriado nacional: " + feriado +
                                                    ". No se puede registrar asistencia.");
         }
         else if (!motivo.empty())
         {
            // motivoRechazo arma el motivo para ir después de dos puntos (en minúscula); aquí va en su propia
            // línea, así que la primera letra pasa a mayúscula
            std::cout << Pantalla::mensaje(rechazo, Validador::enMayusculas(motivo.substr(0, 1)) + motivo.substr(1));
         }
         // El sistema solo consulta la hora (la asistencia guarda su propia copia)
         else if (esEntrada ? sistema->registrarEntrada(cedula, fecha, hora)
                            : sistema->registrarSalida(cedula, fecha, hora))
         {
            std::cout << Pantalla::exito(std::string(esEntrada ? "Entrada" : "Salida") + " registrada: " + fecha +
                                         " a las " + hora->toString() + ".") << std::endl;
            // Se guarda en registros.txt antes de liberar la hora (decisiones 42 y 55)
            if (!registros->guardarAsistencia(sistema, esEntrada, cedula, fecha, hora->toString()))
            {
               // No se pudo escribir (archivo bloqueado, disco lleno o número máximo): el sistema ya la tiene en memoria
               std::cout << Pantalla::error("Aviso: no se pudo guardar en registros.txt; la operación queda solo en memoria.")
                         << std::endl;
            }
         }
         else
         {
            // No debería ocurrir: el menú y el sistema usan las mismas reglas. Se avisa igual para
            // no dejar al profesor creyendo que su registro quedó guardado
            std::cout << Pantalla::mensaje(rechazo, "Lo impiden las reglas del sistema.");
         }

         delete hora;   // el menú creó la hora con obtenerHoraActual y ya no la necesita
      }
      else   // opcion == 3: Teclado no deja elegir nada fuera del 0 al 3
      {
         // --- Ver mis asistencias ---
         // Usa la cédula guardada al entrar, sin volver a pedirla
         std::cout << std::endl
                   << Pantalla::titulo("Asistencias del profesor " + cedula + ", por fecha y hora de inicio");
         Hora* ahora = obtenerHoraActual();   // paso 47: reloj para las salidas que faltan; el menú la libera
         sistema->mostrarAsistenciaProfesor(cedula, obtenerFechaActual(), ahora);
         delete ahora;
      }
   }
}

// Agregado en la ampliación (decisión 51; ajustado en la 54).
// Pregunta una sola vez: Teclado solo deja escribir s o n y Enter la confirma (decisión 63).
bool Menu::preguntarVentana(void)
{
#ifdef _WIN32
   std::cout << Pantalla::pregunta("¿Abrir en ventana? (s/n)");
   // true para s o S; false para n o N y también si se terminó la entrada
   return Teclado::leerSiNo();
#else
   return false;   // fuera de Windows no hay ventana: el dibujo queda solo en la consola
#endif
}

// Agregado en el paso 42 (decisión 64).
// Fecha y hora del reloj para la primera línea de cada pantalla: "2026-12-20 · 07:15".
std::string Menu::textoFechaHora(void)
{
   Hora* hora = obtenerHoraActual();   // objeto nuevo: este método es su dueño
   std::string texto = obtenerFechaActual() + " · " + hora->toString();
   delete hora;
   return texto;
}

// Agregado en el paso 42 (decisión 64).
// Línea de estado de «Registro de asistencia»: qué tipo de día es hoy según el reloj. El fin de semana va
// primero, igual que en el orden de causas de rechazo (decisiones 50 y 58).
std::string Menu::estadoDelDia(void)
{
   std::string fecha = obtenerFechaActual();
   if (Validador::esFinDeSemana(fecha))
   {
      return "Hoy: fin de semana";
   }
   std::string feriado = Feriados::nombreFeriado(fecha);
   if (!feriado.empty())
   {
      return "Hoy: feriado (" + feriado + ")";
   }
   return "Hoy: día laborable";
}

// Agregado en el paso 42 (decisión 64).
// Muestra las 7 franjas ("1  07:00 - 09:00") y lee el número con Teclado (1 a 7).
// La franja n empieza a las 7 + 2*(n-1) horas (sección 1).
int Menu::elegirFranja(void)
{
   std::cout << std::endl << Pantalla::titulo("Franjas horarias");
   for (int n = 1; n <= 7; n++)
   {
      int inicio = 7 + 2 * (n - 1);
      std::ostringstream horario;   // "07:00 - 09:00": setw y setfill ponen el cero a la izquierda
      horario << std::setw(2) << std::setfill('0') << inicio << ":00 - "
              << std::setw(2) << std::setfill('0') << (inicio + 2) << ":00";
      std::cout << Pantalla::opcion(n, horario.str());
   }
   std::cout << Pantalla::separador() << Pantalla::pregunta("Franja (1-7)");
   return Teclado::leerOpcion(1, 7);   // -1 si se terminó la entrada
}

// Agregado en el hito 20 (decisión 54).
// Los arreglos son de este método: se crean del tamaño del árbol, los llena el árbol y se liberan
// cuando la ventana ya se cerró (mostrarArbol no vuelve antes).
void Menu::abrirArbolEnVentana(std::string cedulaBuscada)
{
   const ArbolBinario<Profesor>* arbol = sistema->getArbolProfesores();
   int total = arbol->getTamanio();
   std::string* claves = new std::string[total];
   int* niveles = new int[total];
   int* padres = new int[total];
   arbol->obtenerNodos(claves, niveles, padres);

   // Paso 48: el camino de la búsqueda. Nunca es más largo que la altura del árbol (un nodo por nivel)
   std::string* camino = new std::string[arbol->getAltura()];
   int totalCamino = arbol->obtenerCamino(cedulaBuscada, camino);

   ventana->mostrarArbol(claves, niveles, padres, total, arbol->getAltura(), camino, totalCamino, cedulaBuscada);

   delete[] claves;
   delete[] niveles;
   delete[] padres;
   delete[] camino;   // delete[] porque se creó con new[]
}

// Agregado en el paso 45.
// Igual que abrirArbolEnVentana: los arreglos son de este método, del tamaño del dibujo del trie, y se liberan
// cuando la ventana ya se cerró (mostrarTrie no vuelve antes).
void Menu::abrirTrieEnVentana(void)
{
   const Trie<Profesor>* trie = sistema->getTrieCedulas();
   int total = trie->contarNodos();
   std::string* etiquetas = new std::string[total];
   std::string* claves = new std::string[total];
   int* niveles = new int[total];
   int* padres = new int[total];
   trie->obtenerNodos(etiquetas, claves, niveles, padres);

   // Paso 46: la ventana ubica cada nodo con su padre; los niveles solo los pide obtenerNodos
   ventana->mostrarTrie(etiquetas, claves, padres, total);

   delete[] etiquetas;
   delete[] claves;
   delete[] niveles;
   delete[] padres;
}

// Agregado en el hito 20 (decisión 54).
// El grafo se arma en el momento con las franjas actuales; el menú es dueño del grafo y de los arreglos
// y los libera cuando la ventana ya se cerró.
void Menu::abrirGrafoEnVentana(void)
{
   Grafo* grafo = new Grafo();
   sistema->construirGrafo(grafo);
   int totalVertices = grafo->getCantidad();
   int totalAristas = grafo->contarAristas();
   std::string* nombres = new std::string[totalVertices];
   int* origenes = new int[totalAristas];
   int* destinos = new int[totalAristas];
   grafo->obtenerNombres(nombres);
   grafo->obtenerAristas(origenes, destinos);

   // Paso 39: datos para la ventana interactiva, ya calculados por el grafo (la ventana no recorre nada).
   // grupos: el grupo de cada vértice según el DFS, para pintar cada grupo de un color.
   // niveles: una fila por vértice con el nivel BFS de todos los demás desde él (-1 si no se alcanza),
   // así al hacer clic en cualquier vértice la ventana ya tiene lo que debe resaltar
   int* grupos = new int[totalVertices];
   grafo->obtenerGrupos(grupos);
   int** niveles = new int*[totalVertices];
   for (int i = 0; i < totalVertices; i++)
   {
      *(niveles + i) = new int[totalVertices];
      grafo->obtenerNiveles(i, *(niveles + i));
   }

   ventana->mostrarGrafo(nombres, totalVertices, origenes, destinos, totalAristas, grupos, niveles);

   // La ventana ya se cerró: se liberan los arreglos de este método (cada fila antes que el arreglo de filas)
   for (int i = 0; i < totalVertices; i++)
   {
      delete[] *(niveles + i);
   }
   delete[] niveles;
   delete[] grupos;
   delete[] nombres;
   delete[] origenes;
   delete[] destinos;
   delete grafo;
}

////////////////////////////////////////////////////////////////////////
// Name:       Menu::motivoRechazo(const SistemaAsistencia* sistema, std::string cedula, std::string fecha, Hora* hora, bool entrada)
// Purpose:    Agregado en la ampliación (decisión 50)
// Parameters:
// - sistema
// - cedula
// - fecha
// - hora
// - entrada
// Return:     std::string
////////////////////////////////////////////////////////////////////////

// Revisa las causas de rechazo en orden y se queda con la primera que se cumpla.
std::string Menu::motivoRechazo(const SistemaAsistencia* sistema, std::string cedula, std::string fecha,
                                Hora* hora, bool entrada)
{
   // Causa 1 - Profesor: sin profesor ni franjas no hay nada más que revisar ni ventana que ofrecer
   if (!sistema->existeProfesor(cedula))
   {
      return "el profesor no está registrado.";
   }

   // Causa 2 - Fin de semana: ningún día de sábado o domingo tiene ventanas
   if (Validador::esFinDeSemana(fecha))
   {
      return "no se puede registrar asistencia en sábado ni domingo.";
   }

   // Causa 2b - Feriado nacional (decisión 58): justo después del fin de semana, igual que en el sistema
   std::string feriado = Feriados::nombreFeriado(fecha);
   if (!feriado.empty())
   {
      return "hoy es feriado nacional: " + feriado + ". No se puede registrar asistencia.";
   }

   if (!sistema->tieneFranjas(cedula))
   {
      return "el profesor no tiene franjas asignadas.";
   }

   // Causas 3 en adelante: dependen de la franja que tenga la ventana abierta a esta hora
   std::string motivo;
   std::string franja;   // hora de inicio de esa franja
   if (entrada)
   {
      if (!sistema->ventanaEntradaAbierta(cedula, hora, franja))
      {
         motivo = "a las " + hora->toString() + " no tiene ninguna ventana de entrada abierta "
                  "(se abre al empezar la clase y dura 10 minutos).";
      }
      else if (sistema->existeAsistencia(cedula, fecha, franja))
      {
         motivo = "ya registró la entrada de la franja de las " + franja + ".";
      }
   }
   else if (sistema->ventanaSalidaAbierta(cedula, hora, franja))
   {
      // Hay una clase que acaba de terminar: debe tener entrada y no tener salida
      if (!sistema->existeAsistencia(cedula, fecha, franja))
      {
         motivo = "no registró la entrada de la franja de las " + franja + ", así que no puede registrar su salida.";
      }
      else if (sistema->asistenciaCompleta(cedula, fecha, franja))
      {
         motivo = "ya registró la salida de la franja de las " + franja + ".";
      }
   }
   else if (!sistema->tieneSalidaPendiente(cedula, fecha))
   {
      // Ninguna clase termina ahora y tampoco hay una entrada que espere su salida
      motivo = "no tiene ninguna entrada registrada que esté esperando su salida.";
   }
   else
   {
      motivo = "a las " + hora->toString() + " no tiene ninguna ventana de salida abierta "
               "(se abre al terminar la clase y dura 10 minutos).";
   }

   if (motivo.empty())
   {
      return "";   // ninguna causa se cumple: el registro se puede hacer
   }

   // Se agrega la próxima ventana: primero del mismo tipo de registro y, si no queda ninguna, del otro
   // (quien pidió una salida sin tener entrada lo que necesita saber es cuándo puede registrar la entrada)
   bool tipo = entrada;
   std::string ventana = sistema->proximaVentana(cedula, fecha, hora, tipo);
   if (ventana.empty())
   {
      tipo = !entrada;
      ventana = sistema->proximaVentana(cedula, fecha, hora, tipo);
   }
   if (!ventana.empty())
   {
      motivo += std::string(" Próxima ventana de hoy: ") + (tipo ? "entrada" : "salida") + " de " + ventana + ".";
   }
   return motivo;
}

// Agregado en la ampliación (método privado); pantallas del paso 42 (decisión 64).
// Pantalla «Consultas avanzadas» (decisión 48): cada opción busca, ordena o relaciona los datos con una de las
// estructuras del sistema. Solo consulta al sistema; no crea ni libera objetos del dominio.
void Menu::menuEstructuras(void)
{
   std::string nombres[7] = {"Buscar profesor por cédula", "Cédulas en orden", "Comparar métodos de búsqueda",
                             "Asistencias en orden", "Tabla de asistencias", "Ocupación de aulas",
                             "Relación profesores, NRC y aulas"};
   // Paso 44: la técnica de cada opción, a la derecha y en gris. Solo en este menú
   std::string tecnicas[7] = {"árbol binario", "trie y radix", "secuencial y binaria", "Shellsort", "hash abierto",
                              "hash cerrado", "grafo"};
   while (true)
   {
      // Línea de estado: tamaño del árbol de profesores y ocupación del hash cerrado de aulas
      int ocupadas = 0;
      int capacidad = 0;
      sistema->ocupacionAulas(ocupadas, capacidad);
      std::string estado = "Árbol: " +
                           Pantalla::contar(sistema->getArbolProfesores()->getTamanio(), "nodo", "nodos") +
                           ", altura " + std::to_string(sistema->getArbolProfesores()->getAltura()) +
                           " · Aulas: " + std::to_string(ocupadas) + " de " + std::to_string(capacidad);
      // Paso 48: sin la palabra «casillas» la línea entra en 72 columnas (con «casillas» llegaba a 73); aun con
      // 3 cifras en cada número, el estado mide 47 y la sección 19: 19 + 2 espacios + 47 = 68
      std::cout << std::endl
                << Pantalla::menu(textoFechaHora(), "CONSULTAS AVANZADAS", estado, nombres, 7, "Volver", tecnicas);

      // Decisión 63: una tecla del 0 al 7, confirmada con Enter
      int opcion = Teclado::leerOpcion(0, 7);
      if (opcion == -1)
      {
         return;   // se terminó la entrada
      }

      if (opcion == 0)
      {
         return;
      }
      else if (opcion == 1)
      {
         // --- Buscar profesor por cédula en el árbol binario, y sus recorridos ---
         std::cout << std::endl << Pantalla::titulo("Buscar profesor por cédula en el árbol binario de búsqueda");
         if (sistema->getArbolProfesores()->estaVacio())
         {
            std::cout << "No hay profesores registrados." << std::endl;
            continue;   // sin árbol no hay nada que buscar ni dibujar
         }
         std::string cedula = leerCedula();   // validada con el algoritmo de módulo 10
         if (cedula.empty())
         {
            return;   // se terminó la entrada
         }
         int comparaciones = 0;
         bool encontrado = sistema->buscarEnArbol(cedula, comparaciones);
         std::cout << "Cédula " << cedula << ": " << (encontrado ? "registrada" : "no registrada") << " ("
                   << Pantalla::contar(comparaciones, "comparación", "comparaciones") << " en el árbol)."
                   << std::endl << std::endl;
         // El sistema dibuja el árbol y muestra preorden, inorden y postorden.
         // Las ramas son Unicode en modo avanzado y ASCII en modo básico (decisión 52)
         sistema->mostrarArbol(ventana->getModoAvanzado());
         if (preguntarVentana())
         {
            abrirArbolEnVentana(cedula);   // paso 48: la ventana resalta el camino de esta búsqueda
         }
      }
      else if (opcion == 2)
      {
         // --- Trie: el sistema lo dibuja y muestra las cédulas ordenadas con radix ---
         std::cout << std::endl << Pantalla::titulo("Cédulas en orden con el trie (ordenamiento radix)");
         sistema->mostrarTrie(ventana->getModoAvanzado());
         // Paso 45: como el árbol y el grafo, el trie se puede abrir en una ventana. Sin profesores no hay trie
         if (sistema->getTrieCedulas()->getCantidad() > 0 && preguntarVentana())
         {
            abrirTrieEnVentana();
         }
      }
      else if (opcion == 3)
      {
         // --- Comparar búsquedas: la misma cédula con las tres técnicas ---
         std::cout << std::endl << Pantalla::titulo("Comparar métodos de búsqueda");
         std::string cedula = leerCedula();
         if (cedula.empty())
         {
            return;   // se terminó la entrada
         }

         // Cada búsqueda deja en su variable cuántas comparaciones hizo
         int compSecuencial = 0;
         int compBinaria = 0;
         int compArbol = 0;
         bool porSecuencial = sistema->buscarSecuencial(cedula, compSecuencial);
         bool porBinaria = sistema->buscarBinaria(cedula, compBinaria);
         bool porArbol = sistema->buscarEnArbol(cedula, compArbol);

         // Las tres deben coincidir en si la encontraron; lo que cambia es el número de comparaciones
         std::cout << std::endl
                   << Pantalla::titulo("Búsqueda de la cédula " + cedula + ": comparaciones de cada método");
         std::cout << Pantalla::dosLados("  Secuencial (recorre la lista)",
                                         std::string(porSecuencial ? "encontrada" : "no encontrada") + " · " +
                                         Pantalla::contar(compSecuencial, "comparación", "comparaciones"));
         std::cout << Pantalla::dosLados("  Binaria (cédulas ordenadas)",
                                         std::string(porBinaria ? "encontrada" : "no encontrada") + " · " +
                                         Pantalla::contar(compBinaria, "comparación", "comparaciones"));
         std::cout << Pantalla::dosLados("  Árbol binario de búsqueda",
                                         std::string(porArbol ? "encontrada" : "no encontrada") + " · " +
                                         Pantalla::contar(compArbol, "comparación", "comparaciones"));
      }
      else if (opcion == 4)
      {
         // --- Asistencias en orden (decisión 64): antes y después de Shellsort, con sus comparaciones ---
         int comparaciones = sistema->comparacionesShellsort();   // ordena una copia: la lista no cambia
         std::cout << std::endl
                   << Pantalla::titulo("Asistencias ordenadas con Shellsort por fecha y hora de inicio (" +
                                       Pantalla::contar(comparaciones, "comparación", "comparaciones") + ")");
         if (sistema->getCantidadAsistencias() == 0)
         {
            std::cout << "No hay asistencias registradas." << std::endl;
            continue;
         }
         // Paso 47: el mismo reloj para las dos listas, así una salida no cambia de texto entre una y otra
         std::string hoy = obtenerFechaActual();
         Hora* ahora = obtenerHoraActual();   // objeto nuevo: el menú es su dueño
         std::cout << "Antes (en el orden en que se registraron):" << std::endl;
         sistema->mostrarAsistenciasRegistro(hoy, ahora);
         std::cout << std::endl << "Después (por fecha y hora de inicio de la franja):" << std::endl;
         sistema->mostrarAsistencias(hoy, ahora);
         delete ahora;
      }
      else if (opcion == 5)
      {
         // --- Hash abierto: el sistema muestra cada cubeta con su cadena de asistencias ---
         std::cout << std::endl << Pantalla::titulo("Tabla de asistencias (hash abierto por encadenamiento)");
         sistema->mostrarHashAsistencias();
      }
      else if (opcion == 6)
      {
         // --- Hash cerrado: se muestra la tabla y se puede consultar un aula en una franja ---
         std::cout << std::endl << Pantalla::titulo("Ocupación de aulas (hash cerrado con sondeo lineal)");
         sistema->mostrarHashAulas();

         // El aula ya no se puede dejar vacía para volver (Teclado no confirma un aula incompleta), así que
         // primero se pregunta si se quiere consultar una; con n (o si se terminó la entrada) se vuelve al menú
         std::cout << Pantalla::pregunta("¿Consultar un aula? (s/n)");
         if (!Teclado::leerSiNo())
         {
            continue;   // si se terminó la entrada, la próxima lectura del menú lo detecta y sale
         }
         // Aula (paso 42): una letra, un guion y 3 dígitos, en mayúsculas
         std::cout << Pantalla::pregunta("Aula (ej. A-101)");
         std::string aula = Teclado::leerAula();
         if (aula.empty())
         {
            return;   // se terminó la entrada
         }

         // Número de franja (decisión 63): la misma lista que al asignar una clase
         int numero = elegirFranja();
         if (numero == -1)
         {
            return;   // se terminó la entrada
         }

         // La franja n empieza a las 7 + 2*(n-1) horas; se arma el texto HH:00 con cero a la izquierda
         int inicio = 7 + 2 * (numero - 1);
         std::ostringstream horaTexto;
         horaTexto << std::setw(2) << std::setfill('0') << inicio << ":00";

         // El sistema busca AULA#HH:MM en el hash cerrado (sin distinguir mayúsculas)
         std::string cedula;
         std::cout << std::endl << Pantalla::titulo("Aula " + aula + " a las " + horaTexto.str());
         if (sistema->aulaOcupada(aula, horaTexto.str(), cedula))
         {
            std::cout << "Ocupada por el profesor con cédula " << cedula << "." << std::endl;
         }
         else
         {
            std::cout << "Libre." << std::endl;
         }
      }
      else   // opcion == 7: Teclado no deja elegir nada fuera del 0 al 7
      {
         // --- Grafo: matriz, conexiones y búsquedas desde una cédula, un NRC o un aula (decisión 60) ---
         std::cout << std::endl
                   << Pantalla::titulo("Relación profesores, NRC y aulas (grafo con matriz de adyacencia)");
         sistema->mostrarGrafo(ventana->getModoAvanzado());

         // Sin profesores no hay grafo: no se ofrece la ventana ni se pide un vértice
         if (sistema->gruposGrafo() == 0)
         {
            continue;
         }
         if (preguntarVentana())
         {
            abrirGrafoEnVentana();
         }

         // Vértice de inicio: se repite hasta que exista en el grafo; Enter vacío vuelve al menú.
         // Paso 44: Teclado solo deja escribir una cédula, un NRC o un aula con su formato (la primera tecla decide).
         // bfsGrafo devuelve "" cuando el vértice no existe, así que también sirve para comprobarlo
         std::string origen;
         std::string porNiveles;
         while (true)
         {
            std::cout << Pantalla::pregunta("Cédula, NRC o aula de inicio (Enter para volver)");
            // "" es Enter vacío o fin de la entrada: en los dos casos se vuelve, y el menú sale si se terminó
            origen = Teclado::leerVertice();
            if (origen.empty())
            {
               break;
            }
            porNiveles = sistema->bfsGrafo(origen);
            if (!porNiveles.empty())
            {
               break;
            }
            std::cout << Pantalla::error("Esa cédula, NRC o aula no está en el grafo.") << std::endl;
         }
         if (origen.empty())
         {
            continue;
         }
         std::cout << std::endl << Pantalla::titulo("Recorridos del grafo desde " + origen);
         std::cout << "Anchura (BFS): " << porNiveles << std::endl;
         std::cout << "Profundidad (DFS): " << sistema->dfsGrafo(origen) << std::endl;

         // Destino opcional: muestra cómo se conectan los dos vértices
         std::string destino;
         std::cout << Pantalla::pregunta("Cédula, NRC o aula de destino para ver el camino (Enter para omitir)");
         destino = Teclado::leerVertice();   // mismo filtro que el inicio; "" omite el camino
         if (!destino.empty())
         {
            std::string camino = sistema->caminoGrafo(origen, destino);
            if (camino.empty())
            {
               std::cout << Pantalla::mensaje("No hay camino.", "El destino no existe o está en otro grupo.");
            }
            else
            {
               std::cout << "Camino: " << camino << std::endl;
            }
         }
      }
   }
}

////////////////////////////////////////////////////////////////////////
// Name:       Menu::leerCedula()
// Purpose:    Implementation of Menu::leerCedula()
// Return:     std::string
////////////////////////////////////////////////////////////////////////

// Pide la cédula hasta que el Validador la acepte como cédula ecuatoriana real.
// Decisión 63: Teclado solo deja escribir 10 dígitos; el Validador revisa después la provincia, el tercer
// dígito y el dígito verificador, que no se pueden saber tecla por tecla.
std::string Menu::leerCedula(void)
{
   while (true)
   {
      std::cout << Pantalla::pregunta("Cédula (10 dígitos)");
      std::string cedula = Teclado::leerDigitos(10);
      if (cedula.empty())
      {
         return "";   // se terminó la entrada: "" le indica a quien llama que debe salir
      }
      if (Validador::validarCedula(cedula))
      {
         return cedula;
      }
      std::cout << Pantalla::error("Cédula inválida: debe tener 10 dígitos, una provincia válida y el dígito "
                                   "verificador correcto.") << std::endl;
   }
}

////////////////////////////////////////////////////////////////////////
// Name:       Menu::obtenerHoraActual()
// Purpose:    Implementation of Menu::obtenerHoraActual()
// Return:     Hora*
////////////////////////////////////////////////////////////////////////

// Devuelve la hora actual leída del reloj de la PC, sin preguntar nada al usuario (decisión 46).
Hora* Menu::obtenerHoraActual(void)
{
   // time() da los segundos transcurridos desde 1970 y localtime() los convierte a la
   // hora local, con las horas y los minutos por separado
   std::time_t ahora = std::time(nullptr);
   std::tm* local = std::localtime(&ahora);   // apunta a memoria interna de la librería: no se libera

   // Solo se usan horas y minutos, porque las ventanas de 10 minutos no cuentan segundos
   return new Hora(local->tm_hour, local->tm_min);   // quien llama la libera
}

////////////////////////////////////////////////////////////////////////
// Name:       Menu::obtenerFechaActual()
// Purpose:    Implementation of Menu::obtenerFechaActual()
// Return:     std::string
////////////////////////////////////////////////////////////////////////

// Devuelve la fecha actual leída del reloj de la PC, sin preguntar nada al usuario (decisión 46).
std::string Menu::obtenerFechaActual(void)
{
   std::time_t ahora = std::time(nullptr);    // segundos desde 1970
   std::tm* local = std::localtime(&ahora);   // fecha y hora locales; no se libera

   // put_time arma el texto AAAA-MM-DD que usa el resto del sistema
   // (%Y = año de 4 dígitos, %m = mes y %d = día, ambos con cero a la izquierda)
   std::ostringstream salida;
   salida << std::put_time(local, "%Y-%m-%d");
   return salida.str();
}
