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
#include <iostream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <cstdlib>   // para system(); solo se usa para configurar la consola en Windows
#include <fstream>   // para leer y escribir registros.txt (decisión 42); solo se usa en este archivo

////////////////////////////////////////////////////////////////////////
// Name:       Menu::Menu()
// Purpose:    Implementation of Menu::Menu()
// Return:     
////////////////////////////////////////////////////////////////////////

// Crea el sistema con new; el menú es su dueño.
// Todavía no se leyó registros.txt, así que la numeración empieza en 0.
Menu::Menu() : sistema(new SistemaAsistencia()), ultimoNumeroRegistro(0)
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

   // Decisión 42: antes de mostrar el menú se recuperan las operaciones guardadas en registros.txt
   cargarRegistros();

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

         // Los datos ya se validaron, así que la única razón de rechazo es una cédula repetida
         Profesor* profesor = new Profesor(cedula, nombre, apellido);
         if (sistema->agregarProfesor(profesor))
         {
            std::cout << "Profesor registrado correctamente." << std::endl;   // el sistema es su dueño
            // Solo las operaciones exitosas se guardan en registros.txt (decisión 42)
            guardarRegistro("PROFESOR", "cedula=" + cedula + " | nombre=" + nombre + " | apellido=" + apellido);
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

         // El menú crea la franja con las horas del bloque elegido; la franja se queda con ambas horas
         int horaInicio = 7 + 2 * (numero - 1);
         FranjaHoraria* franja = new FranjaHoraria(new Hora(horaInicio, 0), new Hora(horaInicio + 2, 0),
                                                   aula, cedula);
         if (sistema->agregarFranja(cedula, franja))
         {
            std::cout << "Franja asignada correctamente." << std::endl;   // el profesor es su dueño
            // Se guarda la hora de inicio del bloque con dos dígitos ("07:00") y el aula tal como se escribió.
            // No se usa la variable franja: ahora es del profesor y solo hacen falta estos datos
            std::ostringstream inicio;
            inicio << std::setw(2) << std::setfill('0') << horaInicio << ":00";
            guardarRegistro("FRANJA", "cedula=" + cedula + " | inicio=" + inicio.str() + " | aula=" + aula);
         }
         else
         {
            // La franja es predefinida, el aula es válida y el profesor existe (se comprobó al leer
            // la cédula): quedan la franja repetida o el aula ocupada en ese horario por otro
            // profesor (decisión 25). agregarFranja igual revisa por dentro que el profesor exista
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
         std::string fecha = leerFecha();
         Hora* hora = leerHora();   // objeto nuevo: el menú es su dueño y lo libera al final

         // Se muestran antes de registrar, para que el profesor sepa con qué datos se evalúa su registro
         std::cout << "Fecha: " << fecha << " · Hora: " << hora->toString() << std::endl;

         // Primera barrera contra los fines de semana, con la fecha del reloj: se avisa con un mensaje
         // específico y se vuelve al menú.
         // El sistema repite esta comprobación en registrarEntrada y registrarSalida como protección
         if (Validador::esFinDeSemana(fecha))
         {
            std::cout << "No se puede registrar asistencia en sábado ni domingo." << std::endl;
            delete hora;   // la hora ya se creó: se libera antes de volver al menú
            continue;
         }

         // El sistema solo consulta la hora (la asistencia guarda su propia copia)
         bool registrado = (opcion == 1)
                         ? sistema->registrarEntrada(cedula, fecha, hora)
                         : sistema->registrarSalida(cedula, fecha, hora);

         if (registrado)
         {
            std::cout << ((opcion == 1) ? "Entrada" : "Salida") << " registrada: "
                      << fecha << " a las " << hora->toString() << "." << std::endl;
            // Se guarda en registros.txt antes de liberar la hora (decisión 42)
            guardarRegistro((opcion == 1) ? "ENTRADA" : "SALIDA",
                            "cedula=" + cedula + " | fecha=" + fecha + " | hora=" + hora->toString());
         }
         else if (opcion == 1)
         {
            // La cédula ya se validó y la fecha y la hora son del reloj: el rechazo es por una regla de negocio
            std::cout << "Registro rechazado: verifique que el profesor esté registrado, que tenga una franja "
                         "que empiece a esa hora, que esté dentro de los 10 minutos de inicio y que no haya "
                         "registrado ya esta entrada." << std::endl;
         }
         else
         {
            std::cout << "Registro rechazado: verifique que el profesor esté registrado, que esté dentro de "
                         "los 10 minutos después del fin de su franja, que haya registrado la entrada de esa "
                         "franja en esa fecha y que no haya registrado ya la salida." << std::endl;
         }

         delete hora;   // el menú creó la hora con leerHora y ya no la necesita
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
         sistema->mostrarArbol();
      }
      else if (opcion == 2)
      {
         // --- Trie: el sistema lo dibuja y muestra las cédulas ordenadas con radix ---
         sistema->mostrarTrie();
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
      else
      {
         std::cout << "Opción fuera de rango: elija un número del 0 al 5." << std::endl;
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
// Name:       Menu::leerHora()
// Purpose:    Implementation of Menu::leerHora()
// Return:     Hora*
////////////////////////////////////////////////////////////////////////

// Toma la hora actual del reloj de la PC, sin preguntar nada al usuario (decisión 46).
Hora* Menu::leerHora(void)
{
   // time() da los segundos transcurridos desde 1970 y localtime() los convierte a la
   // hora local, con las horas y los minutos por separado
   std::time_t ahora = std::time(nullptr);
   std::tm* local = std::localtime(&ahora);   // apunta a memoria interna de la librería: no se libera

   // Solo se usan horas y minutos, porque las ventanas de 10 minutos no cuentan segundos
   return new Hora(local->tm_hour, local->tm_min);   // quien llama la libera
}

////////////////////////////////////////////////////////////////////////
// Name:       Menu::leerFecha()
// Purpose:    Implementation of Menu::leerFecha()
// Return:     std::string
////////////////////////////////////////////////////////////////////////

// Toma la fecha actual del reloj de la PC, sin preguntar nada al usuario (decisión 46).
std::string Menu::leerFecha(void)
{
   std::time_t ahora = std::time(nullptr);    // segundos desde 1970
   std::tm* local = std::localtime(&ahora);   // fecha y hora locales; no se libera

   // put_time arma el texto AAAA-MM-DD que usa el resto del sistema
   // (%Y = año de 4 dígitos, %m = mes y %d = día, ambos con cero a la izquierda)
   std::ostringstream salida;
   salida << std::put_time(local, "%Y-%m-%d");
   return salida.str();
}

////////////////////////////////////////////////////////////////////////
// Name:       Menu::guardarRegistro(std::string tipo, std::string datos)
// Purpose:    Agregado en la ampliación (decisión 42)
// Parameters:
// - tipo
// - datos
// Return:     void
////////////////////////////////////////////////////////////////////////

// Agrega una línea numerada al final de registros.txt.
void Menu::guardarRegistro(std::string tipo, std::string datos)
{
   // Se averigua si el archivo ya existe intentando abrirlo para leer; el bloque cierra
   // el ifstream al terminar, antes de abrir el mismo archivo para escribir
   bool existe = false;
   {
      std::ifstream prueba("registros.txt");
      existe = prueba.is_open();
   }

   // std::ios::app escribe siempre al final: las líneas anteriores no se tocan.
   // Si el archivo no existe, lo crea
   std::ofstream archivo("registros.txt", std::ios::app);
   if (!archivo.is_open())
   {
      std::cout << "Aviso: no se pudo abrir registros.txt; la operación queda solo en memoria." << std::endl;
      return;
   }

   // Un archivo nuevo empieza con las dos líneas de comentario que explican el formato
   if (!existe)
   {
      archivo << "# Registros del sistema de asistencia docente\n";
      archivo << "# Cada línea es una operación: número | tipo | datos. No editar a mano.\n";
   }

   // Número de la nueva línea con cuatro dígitos y ceros a la izquierda: 1 -> "0001"
   int numero = ultimoNumeroRegistro + 1;

   // El Validador acepta como máximo 6 dígitos: una línea con un número mayor se guardaría,
   // pero se ignoraría al volver a abrir el programa. Es mejor avisar ahora que perderla en silencio
   if (numero > 999999)
   {
      std::cout << "Aviso: registros.txt llegó al número máximo de línea (999999); "
                   "la operación queda solo en memoria." << std::endl;
      return;
   }

   std::ostringstream numeroTexto;
   numeroTexto << std::setw(4) << std::setfill('0') << numero;

   // El tipo se rellena con espacios hasta 8 letras (lo que mide "PROFESOR")
   // para que las columnas queden alineadas y el archivo se lea con facilidad
   std::string tipoAlineado = tipo;
   while (tipoAlineado.size() < 8)
   {
      tipoAlineado += ' ';
   }

   archivo << numeroTexto.str() << " | " << tipoAlineado << " | " << datos << "\n";

   // Lo escrito con << queda primero en un buffer en memoria; flush lo entrega al sistema en este momento.
   // Sin flush, un disco lleno recién fallaría al cerrar el archivo, después de la comprobación de abajo
   archivo.flush();

   // Si la escritura falló (disco lleno, archivo de solo lectura) se avisa y no se gasta el número
   if (!archivo)
   {
      std::cout << "Aviso: no se pudo escribir en registros.txt; la operación queda solo en memoria." << std::endl;
      return;
   }
   ultimoNumeroRegistro = numero;   // la línea quedó escrita: la siguiente usará el número que sigue
}

////////////////////////////////////////////////////////////////////////
// Name:       Menu::cargarRegistros()
// Purpose:    Agregado en la ampliación (decisión 42)
// Return:     void
////////////////////////////////////////////////////////////////////////

// Lee registros.txt y vuelve a aplicar cada operación con los métodos normales del sistema.
void Menu::cargarRegistros(void)
{
   std::ifstream archivo("registros.txt");
   // Si no existe (primera vez que se usa el programa), el sistema simplemente empieza vacío
   if (!archivo.is_open())
   {
      return;
   }

   std::string linea;
   int numeroFisico = 0;   // línea del archivo, contando los comentarios (para los avisos)
   int cargadas = 0;       // operaciones que el sistema aceptó
   int ignoradas = 0;      // líneas con formato roto, rechazadas o con número fuera de orden

   while (std::getline(archivo, linea))
   {
      numeroFisico++;

      // Si el archivo se editó con un programa que usa fin de línea de Windows, getline deja un '\r' al final
      if (!linea.empty() && linea[linea.size() - 1] == '\r')
      {
         linea.erase(linea.size() - 1);
      }

      // Las líneas vacías y los comentarios (empiezan con #) no son operaciones
      if (linea.empty() || linea[0] == '#')
      {
         continue;
      }

      // La forma de la línea y cada dato se revisan con regex en el Validador
      if (!Validador::validarLineaRegistro(linea))
      {
         std::cout << "registros.txt, línea " << numeroFisico << ": formato inválido, se ignora." << std::endl;
         ignoradas++;
         continue;
      }

      // stoi es seguro: la regex garantizó que la línea empieza con 4 a 6 dígitos, que caben en un int
      int numero = std::stoi(linea.substr(0, linea.find(' ')));

      // Un número que no avanza (repetido o fuera de orden) indica que la línea se copió o se editó a mano
      if (numero <= ultimoNumeroRegistro)
      {
         std::cout << "registros.txt, línea " << numeroFisico << ": número " << numero
                   << " repetido o fuera de orden, se ignora." << std::endl;
         ignoradas++;
         continue;
      }

      // Un salto en la numeración significa que se borraron líneas: se informa cuáles faltan
      if (numero > ultimoNumeroRegistro + 1)
      {
         if (numero == ultimoNumeroRegistro + 2)
         {
            std::cout << "registros.txt: falta la línea número " << (ultimoNumeroRegistro + 1) << "." << std::endl;
         }
         else
         {
            std::cout << "registros.txt: faltan las líneas número " << (ultimoNumeroRegistro + 1)
                      << " a " << (numero - 1) << "." << std::endl;
         }
      }
      // Desde aquí la numeración continúa a partir de esta línea, se acepte o no la operación
      ultimoNumeroRegistro = numero;

      std::string cedula = valorCampo(linea, "cedula");
      bool aceptada = false;

      // El tipo se reconoce por el texto " | TIPO": ningún dato puede contener "|" (lo impide el Validador)
      if (linea.find(" | PROFESOR") != std::string::npos)
      {
         // Igual que en el menú: si el sistema lo rechaza, el menú sigue siendo dueño y lo libera (decisión 4)
         Profesor* profesor = new Profesor(cedula, valorCampo(linea, "nombre"), valorCampo(linea, "apellido"));
         aceptada = sistema->agregarProfesor(profesor);
         if (!aceptada)
         {
            delete profesor;
         }
      }
      else if (linea.find(" | FRANJA") != std::string::npos)
      {
         // La hora de inicio es "HH:00" (lo garantizó la regex); la franja dura 2 horas
         int horaInicio = std::stoi(valorCampo(linea, "inicio").substr(0, 2));
         FranjaHoraria* franja = new FranjaHoraria(new Hora(horaInicio, 0), new Hora(horaInicio + 2, 0),
                                                   valorCampo(linea, "aula"), cedula);
         aceptada = sistema->agregarFranja(cedula, franja);
         if (!aceptada)
         {
            delete franja;   // rechazada: se libera junto con sus dos horas (decisión 4)
         }
      }
      else
      {
         // ENTRADA o SALIDA: el sistema solo consulta la hora, así que el menú la libera después
         Hora* hora = new Hora(valorCampo(linea, "hora"));
         std::string fecha = valorCampo(linea, "fecha");
         if (linea.find(" | ENTRADA") != std::string::npos)
         {
            aceptada = sistema->registrarEntrada(cedula, fecha, hora);
         }
         else
         {
            aceptada = sistema->registrarSalida(cedula, fecha, hora);
         }
         delete hora;
      }

      // Una línea bien escrita puede romper una regla (por ejemplo, un profesor repetido a mano)
      if (aceptada)
      {
         cargadas++;
      }
      else
      {
         std::cout << "registros.txt, línea " << numeroFisico
                   << ": rechazada por las reglas del sistema, se ignora." << std::endl;
         ignoradas++;
      }
   }

   // Resumen de la carga, para que el usuario sepa que sus datos se recuperaron
   std::cout << "Se cargaron " << cargadas << " operaciones de registros.txt";
   if (ignoradas > 0)
   {
      std::cout << " (" << ignoradas << " ignoradas)";
   }
   std::cout << "." << std::endl;
}

////////////////////////////////////////////////////////////////////////
// Name:       Menu::valorCampo(std::string linea, std::string campo)
// Purpose:    Agregado en la ampliación (decisión 42)
// Parameters:
// - linea
// - campo
// Return:     std::string
////////////////////////////////////////////////////////////////////////

// Saca el valor de un campo de una línea ya validada: en "... | aula=A-101 | ..." el campo "aula" da "A-101".
std::string Menu::valorCampo(std::string linea, std::string campo) const
{
   // Se busca con "| " delante para no confundir, por ejemplo, "nombre=" con otra palabra que termine igual
   std::string marca = "| " + campo + "=";
   std::size_t inicio = linea.find(marca);
   if (inicio == std::string::npos)
   {
      return "";   // la línea no tiene ese campo
   }
   inicio += marca.size();   // el valor empieza justo después del "="

   // El valor termina en el siguiente separador " |" o, si es el último campo, al final de la línea
   std::size_t fin = linea.find(" |", inicio);
   if (fin == std::string::npos)
   {
      return linea.substr(inicio);
   }
   return linea.substr(inicio, fin - inicio);
}
