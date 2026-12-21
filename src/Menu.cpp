/***********************************************************************
 * Module:  Menu.cpp
 * Author:  gdann
 * Modified: martes, 3 de noviembre de 2026 11:22:21
 * Purpose: Implementation of the class Menu
 ***********************************************************************/

// Archivo: Menu.cpp
// Contiene la implementación de la clase Menu.
// Toda la entrada se lee por líneas completas con std::getline, para que el Enter vacío
// se pueda detectar y no queden restos en el buffer.
// La fecha y la hora de cada registro no se escriben: salen del reloj de la PC (decisión 46).

#include "SistemaAsistencia.h"
#include "Menu.h"
#include "Validador.h"
#include "Feriados.h"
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

// Bucle del menú principal: se repite hasta elegir 0 o hasta que se termine la entrada.
void Menu::iniciar(void)
{
   // Solo se compila en Windows: en otros sistemas el comando chcp no existe
#ifdef _WIN32
   // chcp 65001 cambia la página de códigos de la consola a UTF-8,
   // para que las tildes y la ñ lleguen bien al programa.
   // "> nul" oculta el mensaje "Página de códigos activa: 65001".
   system("chcp 65001 > nul");
#endif

   // Decisiones 52 y 54: la ventana lee la tarjeta gráfica una sola vez y con ella elige el modo de dibujo;
   // el menú solo muestra el resultado
   std::string tarjeta = ventana->detectarTarjeta();
   std::cout << "Tarjeta gráfica: " << (tarjeta.empty() ? "no detectada" : tarjeta)
             << " (modo " << (ventana->getModoAvanzado() ? "avanzado" : "básico") << ")" << std::endl;

   // Decisiones 42 y 55: antes de mostrar el menú se recuperan las operaciones guardadas en registros.txt.
   // ArchivoRegistros las repite con los métodos del sistema y muestra los avisos y el resumen
   registros->cargar(sistema);

   std::string linea;
   while (true)
   {
      std::cout << std::endl;
      std::cout << "=== SISTEMA DE ASISTENCIA DOCENTE ===" << std::endl;
      std::cout << "1. Administrador" << std::endl;
      std::cout << "2. Profesor" << std::endl;
      std::cout << "3. Búsquedas y consultas" << std::endl;   // ampliación del segundo parcial
      std::cout << "0. Salir" << std::endl;
      std::cout << "Opción: ";

      // Si la entrada se terminó (fin de archivo o error), no hay nada más que leer
      if (!std::getline(std::cin, linea))
      {
         return;
      }

      // El Validador comprueba que sea un número de 1 o 2 dígitos; el rango se revisa aquí
      if (!Validador::validarOpcionMenu(linea))
      {
         std::cout << "Opción inválida: escriba solo el número de la opción." << std::endl;
         continue;
      }

      // stoi es seguro: la regex garantizó que son 1 o 2 dígitos
      int opcion = std::stoi(linea);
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
      else if (opcion == 0)
      {
         std::cout << "Hasta pronto." << std::endl;
         return;
      }
      else
      {
         std::cout << "Opción fuera de rango: elija 0, 1, 2 o 3." << std::endl;
      }
   }
}

////////////////////////////////////////////////////////////////////////
// Name:       Menu::menuAdministrador()
// Purpose:    Implementation of Menu::menuAdministrador()
// Return:     void
////////////////////////////////////////////////////////////////////////

// Bucle del menú de administrador: se repite hasta elegir 0 (volver).
void Menu::menuAdministrador(void)
{
   std::string linea;
   while (true)
   {
      std::cout << std::endl;
      std::cout << "--- ADMINISTRADOR ---" << std::endl;
      std::cout << "1. Registrar profesor" << std::endl;
      std::cout << "2. Asignar franja a un profesor" << std::endl;
      std::cout << "3. Ver todas las asistencias" << std::endl;
      std::cout << "4. Ver asistencias de un profesor" << std::endl;
      std::cout << "5. Ver profesores" << std::endl;
      std::cout << "0. Volver" << std::endl;
      std::cout << "Opción: ";

      if (!std::getline(std::cin, linea))
      {
         return;   // se terminó la entrada
      }
      if (!Validador::validarOpcionMenu(linea))
      {
         std::cout << "Opción inválida: escriba solo el número de la opción." << std::endl;
         continue;
      }
      int opcion = std::stoi(linea);

      if (opcion == 0)
      {
         return;
      }
      else if (opcion == 1)
      {
         // --- Registrar profesor ---
         std::string cedula = leerCedula();   // ya validada con el algoritmo de módulo 10
         if (cedula.empty())
         {
            return;   // se terminó la entrada
         }

         // Decisión 62: la cédula repetida se revisa apenas se escribe, antes de pedir el nombre y el apellido.
         // Si ya existe, se avisa y se vuelve al menú de administrador sin pedir nada más
         if (sistema->existeProfesor(cedula))
         {
            std::cout << "Ya existe un profesor con esa cédula." << std::endl;
            continue;   // todavía no se creó ningún Profesor, así que no hay nada que liberar
         }

         // Nombre: se repite hasta que pase el Validador (solo letras, tildes y ñ)
         std::string nombre;
         while (true)
         {
            std::cout << "Nombre: ";
            if (!std::getline(std::cin, nombre))
            {
               return;
            }
            if (Validador::validarNombre(nombre))
            {
               break;
            }
            std::cout << "Nombre inválido: use solo letras, separando las palabras con un espacio." << std::endl;
         }

         // Apellido: mismas reglas que el nombre
         std::string apellido;
         while (true)
         {
            std::cout << "Apellido: ";
            if (!std::getline(std::cin, apellido))
            {
               return;
            }
            if (Validador::validarNombre(apellido))
            {
               break;
            }
            std::cout << "Apellido inválido: use solo letras, separando las palabras con un espacio." << std::endl;
         }

         // Los datos ya se validaron y la cédula no estaba repetida al leerla; agregarProfesor lo
         // vuelve a comprobar por dentro como protección (decisión 62)
         Profesor* profesor = new Profesor(cedula, nombre, apellido);
         if (sistema->agregarProfesor(profesor))
         {
            std::cout << "Profesor registrado correctamente." << std::endl;   // el sistema es su dueño
            // Solo las operaciones exitosas se guardan en registros.txt (decisiones 42 y 55)
            if (!registros->guardarProfesor(cedula, nombre, apellido))
            {
               // No se pudo escribir (archivo bloqueado, disco lleno o número máximo): el sistema ya la tiene en memoria
               std::cout << "Aviso: no se pudo guardar en registros.txt; la operación queda solo en memoria." << std::endl;
            }
         }
         else
         {
            std::cout << "No se pudo registrar: ya existe un profesor con esa cédula." << std::endl;
            delete profesor;   // rechazado: el menú sigue siendo su dueño y lo libera (decisión 4)
         }
      }
      else if (opcion == 2)
      {
         // --- Asignar franja (decisión 12: se elige una de las 7 franjas predefinidas) ---
         std::string cedula = leerCedula();
         if (cedula.empty())
         {
            return;
         }

         // Decisión 29: apenas se tiene una cédula con formato válido, se comprueba que el profesor
         // esté registrado. Si no lo está, no tiene sentido pedir la franja ni el aula
         if (!sistema->existeProfesor(cedula))
         {
            // Mensaje específico, igual al del menú de profesor (decisión 28)
            std::cout << "El profesor no está registrado." << std::endl;
            // continue repite el bucle del menú de administrador (return volvería al principal).
            // Todavía no se creó ninguna FranjaHoraria ni Hora*, así que no hay nada que liberar
            continue;
         }

         // Lista numerada de las 7 franjas: la franja n empieza a las 7 + 2*(n-1) horas
         std::cout << "Franjas disponibles:" << std::endl;
         for (int n = 1; n <= 7; n++)
         {
            int inicio = 7 + 2 * (n - 1);
            std::cout << n << ". " << std::setw(2) << std::setfill('0') << inicio << ":00 - "
                      << std::setw(2) << std::setfill('0') << (inicio + 2) << ":00" << std::endl;
         }

         // Número de franja: debe pasar el Validador y estar entre 1 y 7
         int numero = 0;
         while (true)
         {
            std::cout << "Número de franja (1-7): ";
            if (!std::getline(std::cin, linea))
            {
               return;
            }
            if (Validador::validarOpcionMenu(linea))
            {
               numero = std::stoi(linea);
               if (numero >= 1 && numero <= 7)
               {
                  break;
               }
            }
            std::cout << "Número inválido: elija una franja del 1 al 7." << std::endl;
         }

         // Hora de inicio del bloque elegido: la franja n empieza a las 7 + 2*(n-1) horas
         int horaInicio = 7 + 2 * (numero - 1);
         std::ostringstream inicio;   // la misma hora como texto HH:MM ("07:00"), para consultar y guardar
         inicio << std::setw(2) << std::setfill('0') << horaInicio << ":00";

         // Decisión 62: apenas se elige la franja se revisa que el profesor no la tenga ya,
         // antes de pedir el aula. Si la tiene, se avisa y se vuelve al menú de administrador
         if (sistema->tieneFranja(cedula, inicio.str()))
         {
            std::cout << "El profesor ya tiene la franja " << inicio.str() << " - "
                      << std::setw(2) << std::setfill('0') << (horaInicio + 2) << ":00." << std::endl;
            continue;   // todavía no se creó ninguna FranjaHoraria ni Hora*
         }

         // Aula: letras o dígitos, con guiones entre ellos
         std::string aula;
         while (true)
         {
            std::cout << "Aula (ej. A-101): ";
            if (!std::getline(std::cin, aula))
            {
               return;
            }
            if (Validador::validarAula(aula))
            {
               break;
            }
            std::cout << "Aula inválida: use letras o números, con guiones solo entre ellos." << std::endl;
         }

         // Paso 38b: el aula se usa en mayúsculas desde aquí (mensajes, franja y registros.txt),
         // igual que la guarda el sistema: "a-101" se muestra como "A-101"
         aula = Validador::enMayusculas(aula);

         // Decisión 62: apenas se escribe el aula se revisa que no esté ocupada en esa franja
         // (sin distinguir mayúsculas, decisión 25). Como el profesor no tiene esa franja (se revisó
         // arriba), quien la ocupa es otro profesor; se muestra su cédula
         std::string ocupante;   // aulaOcupada deja aquí la cédula de quien la tiene
         if (sistema->aulaOcupada(aula, inicio.str(), ocupante))
         {
            std::cout << "El aula " << aula << " ya está ocupada a las " << inicio.str()
                      << " por el profesor " << ocupante << "." << std::endl;
            continue;   // todavía no se creó ninguna FranjaHoraria ni Hora*
         }

         // NRC (decisión 59): obligatorio en el menú, 5 dígitos. Es un error de formato, así que se repite
         // la petición (decisión 62). Vacío solo se acepta al cargar líneas antiguas de registros.txt
         std::string nrc;
         while (true)
         {
            std::cout << "NRC (5 dígitos): ";
            if (!std::getline(std::cin, nrc))
            {
               return;
            }
            if (Validador::validarNRC(nrc))
            {
               break;
            }
            // Enter sin escribir nada: se aclara que el NRC no se puede omitir
            if (nrc.empty())
            {
               std::cout << "El NRC es obligatorio: escriba exactamente 5 dígitos." << std::endl;
            }
            else
            {
               std::cout << "NRC inválido: escriba exactamente 5 dígitos." << std::endl;
            }
         }

         // Decisión 62: apenas se escribe el NRC se revisa que no sea de otro profesor. Si es de este
         // mismo profesor se acepta (puede dictar la misma clase en otra franja)
         std::string duenoNrc;   // nrcAsignado deja aquí la cédula de quien ya usa ese NRC
         if (sistema->nrcAsignado(nrc, duenoNrc) && duenoNrc != cedula)
         {
            std::cout << "El NRC " << nrc << " ya pertenece al profesor " << duenoNrc << "." << std::endl;
            continue;   // todavía no se creó ninguna FranjaHoraria ni Hora*
         }

         // El menú crea la franja con las horas del bloque elegido; la franja se queda con ambas horas
         FranjaHoraria* franja = new FranjaHoraria(new Hora(horaInicio, 0), new Hora(horaInicio + 2, 0),
                                                   aula, cedula, nrc);
         if (sistema->agregarFranja(cedula, franja))
         {
            std::cout << "Franja asignada correctamente." << std::endl;   // el profesor es su dueño
            // Se guarda la hora de inicio del bloque con dos dígitos ("07:00") y el aula tal como se escribió.
            // No se usa la variable franja: ahora es del profesor y solo hacen falta estos datos
            if (!registros->guardarClase(sistema, cedula, inicio.str(), aula, nrc))
            {
               // No se pudo escribir (archivo bloqueado, disco lleno o número máximo): el sistema ya la tiene en memoria
               std::cout << "Aviso: no se pudo guardar en registros.txt; la operación queda solo en memoria." << std::endl;
            }
         }
         else
         {
            // No debería ocurrir: el profesor, la franja repetida, el aula ocupada y el NRC ya se revisaron al
            // leer cada dato (decisión 62). agregarFranja repite todas las reglas por dentro como protección
            std::cout << "No se pudo asignar: verifique que el profesor no tenga ya esa franja "
                         "y que el aula no esté ocupada en ese horario por otro profesor." << std::endl;
            delete franja;   // rechazada: el menú la libera, junto con sus dos horas (decisión 4)
         }
      }
      else if (opcion == 3)
      {
         // --- Ver todas las asistencias ---
         sistema->mostrarAsistencias();
      }
      else if (opcion == 4)
      {
         // --- Ver asistencias de un profesor ---
         std::string cedula = leerCedula();
         if (cedula.empty())
         {
            return;
         }
         sistema->mostrarAsistenciaProfesor(cedula);
      }
      else if (opcion == 5)
      {
         // --- Ver profesores (con sus franjas) ---
         sistema->mostrarProfesores();
      }
      else
      {
         std::cout << "Opción fuera de rango: elija un número del 0 al 5." << std::endl;
      }
   }
}

////////////////////////////////////////////////////////////////////////
// Name:       Menu::menuProfesor()
// Purpose:    Implementation of Menu::menuProfesor()
// Return:     void
////////////////////////////////////////////////////////////////////////

// Menú de profesor (decisión 28): primero pide la cédula y comprueba que el profesor esté
// registrado; si no lo está, vuelve al menú principal sin mostrar el submenú. Si lo está,
// repite el submenú hasta elegir 0 (volver), usando esa cédula en todas las opciones.
void Menu::menuProfesor(void)
{
   // La cédula se pide una sola vez, antes de mostrar el submenú.
   // leerCedula repite la petición hasta que el formato sea válido (Validador::validarCedula)
   std::string cedula = leerCedula();
   if (cedula.empty())
   {
      return;   // se terminó la entrada: no hay nada más que leer
   }

   // Si la cédula es válida pero nadie la registró, no tiene sentido mostrar el submenú:
   // se avisa y se vuelve al menú principal sin pedir nada más
   if (!sistema->existeProfesor(cedula))
   {
      std::cout << "El profesor no está registrado." << std::endl;
      return;
   }

   // A partir de aquí la variable local cedula identifica al profesor mientras esté dentro
   // del submenú: las opciones 1, 2 y 3 la usan sin volver a pedirla. Al elegir 0 se sale
   // y la variable desaparece, así que la próxima vez se vuelve a pedir la cédula.
   // No se guarda como atributo de Menu porque solo importa durante esta visita al submenú
   std::string linea;
   while (true)
   {
      std::cout << std::endl;
      std::cout << "--- PROFESOR ---" << std::endl;
      std::cout << "1. Registrar entrada" << std::endl;
      std::cout << "2. Registrar salida" << std::endl;
      std::cout << "3. Ver mis asistencias" << std::endl;
      std::cout << "0. Volver" << std::endl;
      std::cout << "Opción: ";

      if (!std::getline(std::cin, linea))
      {
         return;   // se terminó la entrada
      }
      if (!Validador::validarOpcionMenu(linea))
      {
         std::cout << "Opción inválida: escriba solo el número de la opción." << std::endl;
         continue;
      }
      int opcion = std::stoi(linea);

      if (opcion == 0)
      {
         return;
      }
      else if (opcion == 1 || opcion == 2)
      {
         // --- Registrar entrada (1) o salida (2): mismos datos, distinta regla ---
         // La cédula ya se pidió y comprobó al entrar al submenú. La fecha y la hora no se piden:
         // salen del reloj de la PC, como en un sistema de asistencia real (decisión 46)
         std::string fecha = obtenerFechaActual();   // fecha de hoy según el reloj de la PC
         Hora* hora = obtenerHoraActual();   // objeto nuevo: el menú es su dueño y lo libera al final

         // Se muestran antes de registrar, para que el profesor sepa con qué datos se evalúa su registro
         std::cout << "Fecha: " << fecha << " · Hora: " << hora->toString() << std::endl;

         // Primera barrera (decisión 50): se busca el motivo concreto por el que el registro no se podría
         // hacer, incluido el fin de semana. Si hay uno, se muestra y no se intenta registrar.
         // El sistema repite todas las reglas en registrarEntrada y registrarSalida como protección
         bool esEntrada = (opcion == 1);
         std::string motivo = motivoRechazo(sistema, cedula, fecha, hora, esEntrada);

         // Decisión 58: en un feriado nacional se muestra el aviso con su nombre, tal cual, y no se intenta
         // registrar. Si además es fin de semana, manda el aviso del fin de semana (va antes en el orden de
         // causas), por eso se comprueba que no lo sea
         std::string feriado = Feriados::nombreFeriado(fecha);
         if (!feriado.empty() && !Validador::esFinDeSemana(fecha))
         {
            std::cout << "Hoy es feriado nacional: " << feriado << ". No se puede registrar asistencia." << std::endl;
         }
         else if (!motivo.empty())
         {
            std::cout << "Registro rechazado: " << motivo << std::endl;
         }
         // El sistema solo consulta la hora (la asistencia guarda su propia copia)
         else if (esEntrada ? sistema->registrarEntrada(cedula, fecha, hora)
                            : sistema->registrarSalida(cedula, fecha, hora))
         {
            std::cout << (esEntrada ? "Entrada" : "Salida") << " registrada: "
                      << fecha << " a las " << hora->toString() << "." << std::endl;
            // Se guarda en registros.txt antes de liberar la hora (decisiones 42 y 55)
            if (!registros->guardarAsistencia(sistema, esEntrada, cedula, fecha, hora->toString()))
            {
               // No se pudo escribir (archivo bloqueado, disco lleno o número máximo): el sistema ya la tiene en memoria
               std::cout << "Aviso: no se pudo guardar en registros.txt; la operación queda solo en memoria." << std::endl;
            }
         }
         else
         {
            // No debería ocurrir: el menú y el sistema usan las mismas reglas. Se avisa igual para
            // no dejar al profesor creyendo que su registro quedó guardado
            std::cout << "Registro rechazado por las reglas del sistema." << std::endl;
         }

         delete hora;   // el menú creó la hora con obtenerHoraActual y ya no la necesita
      }
      else if (opcion == 3)
      {
         // --- Ver mis asistencias ---
         // Usa la cédula guardada al entrar al submenú, sin volver a pedirla
         sistema->mostrarAsistenciaProfesor(cedula);
      }
      else
      {
         std::cout << "Opción fuera de rango: elija un número del 0 al 3." << std::endl;
      }
   }
}

// Agregado en la ampliación (decisión 51; ajustado en la 54).
// Repite la pregunta hasta recibir s o n.
bool Menu::preguntarVentana(void)
{
#ifdef _WIN32
   std::string respuesta;
   while (true)
   {
      std::cout << "¿Abrir en ventana? (s/n): ";
      if (!std::getline(std::cin, respuesta))
      {
         return false;   // se terminó la entrada
      }
      if (Validador::validarSiNo(respuesta))
      {
         break;
      }
      std::cout << "Respuesta inválida: escriba s o n." << std::endl;
   }
   return respuesta == "s" || respuesta == "S";
#else
   return false;   // fuera de Windows no hay ventana: el dibujo queda solo en la consola
#endif
}

// Agregado en el hito 20 (decisión 54).
// Los arreglos son de este método: se crean del tamaño del árbol, los llena el árbol y se liberan
// cuando la ventana ya se cerró (mostrarArbol no vuelve antes).
void Menu::abrirArbolEnVentana(void)
{
   const ArbolBinario<Profesor>* arbol = sistema->getArbolProfesores();
   int total = arbol->getTamanio();
   std::string* claves = new std::string[total];
   int* niveles = new int[total];
   int* padres = new int[total];
   arbol->obtenerNodos(claves, niveles, padres);

   ventana->mostrarArbol(claves, niveles, padres, total, arbol->getAltura());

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

// Agregado en la ampliación (método privado).
// Submenú «Búsquedas y consultas» (decisión 48): cada opción muestra una estructura de búsqueda del sistema.
// Solo consulta al sistema; no crea ni libera objetos del dominio.
void Menu::menuEstructuras(void)
{
   std::string linea;
   while (true)
   {
      std::cout << std::endl;
      std::cout << "--- BÚSQUEDAS Y CONSULTAS ---" << std::endl;
      std::cout << "1. Árbol binario: imprimir y recorridos" << std::endl;
      std::cout << "2. Trie de cédulas y ordenamiento radix" << std::endl;
      std::cout << "3. Buscar profesor: secuencial, binaria y árbol" << std::endl;
      std::cout << "4. Hash abierto de asistencias" << std::endl;
      std::cout << "5. Hash cerrado de aulas ocupadas" << std::endl;
      std::cout << "6. Grafo profesores-NRC-aulas: matriz y búsquedas" << std::endl;
      std::cout << "0. Volver" << std::endl;
      std::cout << "Opción: ";

      if (!std::getline(std::cin, linea))
      {
         return;   // se terminó la entrada
      }
      // El Validador comprueba que sea un número sin ceros a la izquierda; el rango se revisa abajo
      if (!Validador::validarOpcionMenu(linea))
      {
         std::cout << "Opción inválida: escriba solo el número de la opción." << std::endl;
         continue;
      }
      int opcion = std::stoi(linea);

      if (opcion == 0)
      {
         return;
      }
      else if (opcion == 1)
      {
         // --- Árbol binario: el sistema lo dibuja y muestra preorden, inorden y postorden ---
         // Las ramas son Unicode en modo avanzado y ASCII en modo básico (decisión 52)
         sistema->mostrarArbol(ventana->getModoAvanzado());
         // La ventana solo se ofrece si hay algo que dibujar
         if (!sistema->getArbolProfesores()->estaVacio() && preguntarVentana())
         {
            abrirArbolEnVentana();
         }
      }
      else if (opcion == 2)
      {
         // --- Trie: el sistema lo dibuja y muestra las cédulas ordenadas con radix ---
         sistema->mostrarTrie(ventana->getModoAvanzado());
      }
      else if (opcion == 3)
      {
         // --- Comparar búsquedas: la misma cédula con las tres técnicas ---
         std::string cedula = leerCedula();   // validada con el algoritmo de módulo 10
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
         std::cout << "Secuencial: " << (porSecuencial ? "encontrado" : "no encontrado")
                   << " (" << compSecuencial << " comparaciones) | "
                   << "Binaria: " << (porBinaria ? "encontrado" : "no encontrado")
                   << " (" << compBinaria << " comparaciones) | "
                   << "Árbol: " << (porArbol ? "encontrado" : "no encontrado")
                   << " (" << compArbol << " comparaciones)" << std::endl;
      }
      else if (opcion == 4)
      {
         // --- Hash abierto: el sistema muestra cada cubeta con su cadena de asistencias ---
         sistema->mostrarHashAsistencias();
      }
      else if (opcion == 5)
      {
         // --- Hash cerrado: se muestra la tabla y se puede consultar un aula en una franja ---
         sistema->mostrarHashAulas();

         // Aula a consultar; Enter vacío vuelve al submenú sin consultar nada
         std::string aula;
         bool volver = false;
         while (true)
         {
            std::cout << "Aula a consultar (Enter para volver): ";
            if (!std::getline(std::cin, aula))
            {
               return;   // se terminó la entrada
            }
            if (aula.empty())
            {
               volver = true;
               break;
            }
            if (Validador::validarAula(aula))
            {
               break;
            }
            std::cout << "Aula inválida: use letras o números, con guiones solo entre ellos." << std::endl;
         }
         if (volver)
         {
            continue;
         }
         // Paso 38b: el aula se muestra en mayúsculas en la respuesta ("a-101" -> "A-101")
         aula = Validador::enMayusculas(aula);

         // Número de franja: debe pasar el Validador y estar entre 1 y 7 (igual que al asignar)
         int numero = 0;
         while (true)
         {
            std::cout << "Número de franja (1-7): ";
            if (!std::getline(std::cin, linea))
            {
               return;
            }
            if (Validador::validarOpcionMenu(linea))
            {
               numero = std::stoi(linea);
               if (numero >= 1 && numero <= 7)
               {
                  break;
               }
            }
            std::cout << "Número inválido: elija una franja del 1 al 7." << std::endl;
         }

         // La franja n empieza a las 7 + 2*(n-1) horas; se arma el texto HH:00 con cero a la izquierda
         int inicio = 7 + 2 * (numero - 1);
         std::ostringstream horaTexto;
         horaTexto << std::setw(2) << std::setfill('0') << inicio << ":00";

         // El sistema busca AULA#HH:MM en el hash cerrado (sin distinguir mayúsculas)
         std::string cedula;
         if (sistema->aulaOcupada(aula, horaTexto.str(), cedula))
         {
            std::cout << "El aula " << aula << " está ocupada a las " << horaTexto.str()
                      << " por el profesor con cédula " << cedula << "." << std::endl;
         }
         else
         {
            std::cout << "El aula " << aula << " está libre a las " << horaTexto.str() << "." << std::endl;
         }
      }
      else if (opcion == 6)
      {
         // --- Grafo: matriz, conexiones y búsquedas desde una cédula, un NRC o un aula (decisión 60) ---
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

         // Vértice de inicio: se repite hasta que exista en el grafo; Enter vacío vuelve al submenú.
         // bfsGrafo devuelve "" cuando el vértice no existe, así que también sirve para comprobarlo
         std::string origen;
         std::string porNiveles;
         while (true)
         {
            std::cout << "Cédula, NRC o aula de inicio (Enter para volver): ";
            if (!std::getline(std::cin, origen))
            {
               return;   // se terminó la entrada
            }
            if (origen.empty())
            {
               break;
            }
            porNiveles = sistema->bfsGrafo(origen);
            if (!porNiveles.empty())
            {
               break;
            }
            std::cout << "Esa cédula, NRC o aula no está en el grafo." << std::endl;
         }
         if (origen.empty())
         {
            continue;
         }
         std::cout << "Anchura (BFS): " << porNiveles << std::endl;
         std::cout << "Profundidad (DFS): " << sistema->dfsGrafo(origen) << std::endl;

         // Destino opcional: muestra cómo se conectan los dos vértices
         std::string destino;
         std::cout << "Cédula, NRC o aula de destino para ver el camino (Enter para omitir): ";
         if (!std::getline(std::cin, destino))
         {
            return;
         }
         if (!destino.empty())
         {
            std::string camino = sistema->caminoGrafo(origen, destino);
            if (camino.empty())
            {
               std::cout << "No hay camino: el destino no existe o está en otro grupo." << std::endl;
            }
            else
            {
               std::cout << "Camino: " << camino << std::endl;
            }
         }
      }
      else
      {
         std::cout << "Opción fuera de rango: elija un número del 0 al 6." << std::endl;
      }
   }
}

////////////////////////////////////////////////////////////////////////
// Name:       Menu::leerCedula()
// Purpose:    Implementation of Menu::leerCedula()
// Return:     std::string
////////////////////////////////////////////////////////////////////////

// Pide la cédula hasta que el Validador la acepte como cédula ecuatoriana real.
std::string Menu::leerCedula(void)
{
   std::string cedula;
   while (true)
   {
      std::cout << "Cédula (10 dígitos): ";
      if (!std::getline(std::cin, cedula))
      {
         return "";   // se terminó la entrada: "" le indica a quien llama que debe salir
      }
      if (Validador::validarCedula(cedula))
      {
         return cedula;
      }
      std::cout << "Cédula inválida: debe tener 10 dígitos, una provincia válida y el dígito verificador correcto."
                << std::endl;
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
