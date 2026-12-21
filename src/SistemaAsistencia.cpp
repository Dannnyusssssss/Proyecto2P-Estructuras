/***********************************************************************
 * Module:  SistemaAsistencia.cpp
 * Author:  gdann
 * Modified: martes, 3 de noviembre de 2026 10:28:38
 * Purpose: Implementation of the class SistemaAsistencia
 ***********************************************************************/

// Archivo: SistemaAsistencia.cpp
// Contiene la implementación de la clase SistemaAsistencia.

#include "Profesor.h"
#include "Asistencia.h"
#include "SistemaAsistencia.h"
#include "Validador.h"
#include "Feriados.h"
#include "Ordenamiento.h"
#include <iostream>
#include <sstream>   // paso 47: armar números con formato sin tocar std::cout
#include <iomanip>   // paso 47: setw, setfill y setprecision

////////////////////////////////////////////////////////////////////////
// Name:       SistemaAsistencia::SistemaAsistencia()
// Purpose:    Implementation of SistemaAsistencia::SistemaAsistencia()
// Return:     
////////////////////////////////////////////////////////////////////////

// Crea las dos listas vacías con new; el sistema es su dueño.
// También crea vacíos los índices de búsqueda: el árbol de profesores (decisión 34) y el
// trie de cédulas (decisión 35), el hash abierto de asistencias y el hash cerrado de aulas,
// ambos con 11 casillas (decisión 37).
SistemaAsistencia::SistemaAsistencia()
   : profesores(new ListaDoble<Profesor>()), asistencias(new ListaDoble<Asistencia>()),
     arbolProfesores(new ArbolBinario<Profesor>()), trieCedulas(new Trie<Profesor>()),
     hashAsistencias(new TablaHashAbierta<Asistencia>(11)), hashAulas(new TablaHashCerrada(11))
{
}

////////////////////////////////////////////////////////////////////////
// Name:       SistemaAsistencia::~SistemaAsistencia()
// Purpose:    Implementation of SistemaAsistencia::~SistemaAsistencia()
// Return:     
////////////////////////////////////////////////////////////////////////

// Al borrar cada lista, su destructor libera los objetos que contiene:
// los profesores liberan sus franjas, y las franjas y asistencias liberan sus horas.
SistemaAsistencia::~SistemaAsistencia()
{
   // Primero se liberan los índices (decisión 32): solo liberan sus nodos y guardan punteros a
   // objetos de las listas. Si se borraran después, los profesores ya no existirían
   delete arbolProfesores;
   arbolProfesores = nullptr;
   delete trieCedulas;
   trieCedulas = nullptr;
   delete hashAsistencias;
   hashAsistencias = nullptr;
   delete hashAulas;
   hashAulas = nullptr;

   // Después las listas, que sí son dueñas de los objetos
   delete asistencias;
   delete profesores;
   asistencias = nullptr;
   profesores = nullptr;
}

////////////////////////////////////////////////////////////////////////
// Name:       SistemaAsistencia::agregarProfesor(Profesor* pro)
// Purpose:    Implementation of SistemaAsistencia::agregarProfesor()
// Parameters:
// - pro
// Return:     bool
////////////////////////////////////////////////////////////////////////

// Valida los datos del profesor y lo guarda si todo es correcto.
// Si devuelve false NO se libera pro: quien llamó sigue siendo su dueño (decisión 4).
bool SistemaAsistencia::agregarProfesor(Profesor* pro)
{
   // Sin profesor no hay nada que agregar
   if (pro == nullptr)
   {
      return false;
   }

   // La cédula debe ser ecuatoriana y real (formato, provincia, tercer dígito y verificador)
   if (!Validador::validarCedula(pro->getCedula()))
   {
      return false;
   }

   // Nombre y apellido: solo letras (con tildes y ñ) separadas por un espacio
   if (!Validador::validarNombre(pro->getNombre()) || !Validador::validarNombre(pro->getApellido()))
   {
      return false;
   }

   // No se permiten cédulas duplicadas
   if (profesores->buscar(pro->getCedula()) != nullptr)
   {
      return false;
   }

   // Desde aquí la lista de profesores es dueña del objeto
   profesores->insertarFinal(pro);

   // Sincronía de índices (decisión 33): como el profesor fue aceptado, también se indexa en el
   // árbol. El árbol solo guarda el puntero; la dueña sigue siendo la lista
   arbolProfesores->insertar(pro);
   // Y en el trie de cédulas (decisión 35), también sin pasarle la propiedad
   trieCedulas->insertar(pro);
   return true;
}

////////////////////////////////////////////////////////////////////////
// Name:       SistemaAsistencia::agregarFranja(std::string cedula, FranjaHoraria* fra)
// Purpose:    Implementation of SistemaAsistencia::agregarFranja()
// Parameters:
// - cedula
// - fra
// Return:     bool
////////////////////////////////////////////////////////////////////////

// Busca al profesor, valida el aula y delega en el profesor las reglas de la franja.
// Si devuelve false NO se libera fra: quien llamó sigue siendo su dueño (decisión 4).
bool SistemaAsistencia::agregarFranja(std::string cedula, FranjaHoraria* fra)
{
   // Sin franja no hay nada que agregar
   if (fra == nullptr)
   {
      return false;
   }

   // La franja solo se puede asignar a un profesor registrado
   Profesor* profesor = profesores->buscar(cedula);
   if (profesor == nullptr)
   {
      return false;
   }

   // Paso 38b: el aula se guarda siempre en mayúsculas ("a-101" -> "A-101"), así se muestra igual en
   // los listados venga del menú o de registros.txt. Se hace aquí porque todas las franjas pasan por este
   // método. Si la franja se rechaza más abajo, quien llamó la recibe con el aula ya en mayúsculas, lo cual
   // no cambia nada (es la misma aula, decisión 25)
   fra->setAula(Validador::enMayusculas(fra->getAula()));

   // Paso 42: el aula ya en mayúsculas debe tener el formato fijo A-101 (una letra, un guion y 3 dígitos).
   // Se valida después de pasarla a mayúsculas para que "a-101" siga siendo la misma aula que "A-101"
   if (!Validador::validarAula(fra->getAula()))
   {
      return false;
   }

   // NRC (decisión 59): una franja sin NRC (vacío) se acepta, como las cargadas de líneas antiguas.
   // Si tiene, debe ser de 5 dígitos y no pertenecer a otro profesor; el mismo profesor sí puede
   // repetirlo en otra franja (la misma materia en otro horario)
   if (!fra->getNrc().empty())
   {
      if (!Validador::validarNRC(fra->getNrc()))
      {
         return false;   // formato inválido: quien llamó conserva fra (decisión 4)
      }
      std::string duenoNrc;   // nrcAsignado deja aquí la cédula del profesor que ya usa ese NRC
      if (nrcAsignado(fra->getNrc(), duenoNrc) && duenoNrc != cedula)
      {
         return false;   // el NRC es de otro profesor: quien llamó conserva fra (decisión 4)
      }
   }

   // Aula ocupada (decisión 25): un aula no puede tener a dos profesores distintos en la
   // misma franja. Se revisa aquí porque el sistema es el único que ve a todos los profesores
   int inicioNueva = fra->getHoraInicio()->getTotalMinutos();   // inicio de la franja nueva en minutos
   for (int i = 0; i < profesores->getTamanio(); i++)
   {
      Profesor* otro = profesores->obtener(i);   // solo se consulta: la lista sigue siendo su dueña

      // El mismo profesor no se compara: si repite la franja, ya la rechaza Profesor::agregarFranja
      if (otro->getCedula() == cedula)
      {
         continue;
      }

      // Se recorren las franjas del otro profesor sin modificarlas
      ListaDoble<FranjaHoraria>* franjasOtro = otro->getFranjas();
      for (int j = 0; j < franjasOtro->getTamanio(); j++)
      {
         FranjaHoraria* existente = franjasOtro->obtener(j);

         // Misma hora de inicio = misma franja (las 7 franjas fijas se identifican por su inicio)
         bool mismaFranja = existente->getHoraInicio()->getTotalMinutos() == inicioNueva;

         // Si coinciden franja y aula, el aula ya está ocupada: se rechaza sin liberar fra,
         // porque quien llamó sigue siendo su dueño (decisión 4)
         if (mismaFranja && mismaAula(existente->getAula(), fra->getAula()))
         {
            return false;
         }
      }
   }

   // El profesor comprueba que sea predefinida, de su cédula, no duplicada y sin cruces.
   // Si la acepta, el profesor pasa a ser dueño de la franja
   bool aceptada = profesor->agregarFranja(fra);

   // Sincronía de índices (decisión 33): solo si se aceptó, se anota en el hash cerrado que esa
   // aula (en mayúsculas) está ocupada en esa franja por este profesor. Se guardan copias de los
   // textos, así que no importa que la franja ahora sea del profesor.
   // Si se rechazó, no se toca ningún índice
   if (aceptada)
   {
      hashAulas->insertar(Validador::enMayusculas(fra->getAula()) + "#" + fra->getHoraInicio()->toString(), cedula);
   }
   return aceptada;
}

////////////////////////////////////////////////////////////////////////
// Name:       SistemaAsistencia::registrarEntrada(std::string cedula, std::string fecha, Hora* hora)
// Purpose:    Implementation of SistemaAsistencia::registrarEntrada()
// Parameters:
// - cedula
// - fecha
// - hora
// Return:     bool
////////////////////////////////////////////////////////////////////////

// Registra la entrada si la hora cae en la ventana de entrada de alguna franja del profesor
// y todavía no existe la asistencia de esa franja y esa fecha.
// Devuelve false sin crear nada si la fecha cae en sábado, domingo o feriado nacional.
bool SistemaAsistencia::registrarEntrada(std::string cedula, std::string fecha, Hora* hora)
{
   // La fecha debe ser AAAA-MM-DD y existir en el calendario; sin hora no hay nada que comparar
   if (!Validador::validarFecha(fecha) || hora == nullptr)
   {
      return false;
   }

   // Sábados y domingos no hay clases: se rechaza antes de buscar o crear cualquier asistencia,
   // así el rechazo no deja nada a medias. La fecha llega como parámetro (no se lee el reloj)
   if (Validador::esFinDeSemana(fecha))
   {
      return false;
   }

   // Decisión 58: en un feriado nacional tampoco hay clases. Mismo lugar que el fin de semana,
   // antes de crear nada, así el rechazo no deja ninguna asistencia a medias
   if (Feriados::esFeriado(fecha))
   {
      return false;
   }

   // El profesor debe estar registrado
   Profesor* profesor = profesores->buscar(cedula);
   if (profesor == nullptr)
   {
      return false;
   }

   // Debe existir una franja cuya ventana de entrada [inicio, inicio + 10] contenga la hora.
   // Si no hay ninguna, el profesor llegó tarde, temprano o no tiene clase a esa hora:
   // el registro se rechaza (no se marca atrasado)
   FranjaHoraria* franja = profesor->buscarFranjaParaEntrada(hora);
   if (franja == nullptr)
   {
      return false;
   }

   // Se crea la asistencia de esa franja y fecha (guarda su propia copia de la hora de inicio)
   Asistencia* nueva = new Asistencia(cedula, fecha, franja->getHoraInicio());

   // Solo puede haber una asistencia por cédula + fecha + franja: si la clave ya existe,
   // la entrada ya se registró antes. Como la nueva no se guardará, se libera aquí
   if (asistencias->buscar(nueva->getClave()) != nullptr)
   {
      delete nueva;
      return false;
   }

   // Se registra la entrada (estado 0 -> 1) y la lista pasa a ser dueña de la asistencia.
   // hora no se libera: la asistencia guardó una copia y la original es de quien llamó
   nueva->registrarEntrada(hora);
   asistencias->insertarFinal(nueva);

   // Sincronía de índices (decisión 33): la asistencia nueva también se indexa en el hash
   // abierto. El hash solo guarda el puntero; la dueña sigue siendo la lista de asistencias
   hashAsistencias->insertar(nueva);
   return true;
}

////////////////////////////////////////////////////////////////////////
// Name:       SistemaAsistencia::registrarSalida(std::string cedula, std::string fecha, Hora* hora)
// Purpose:    Implementation of SistemaAsistencia::registrarSalida()
// Parameters:
// - cedula
// - fecha
// - hora
// Return:     bool
////////////////////////////////////////////////////////////////////////

// Registra la salida si la hora cae en la ventana de salida de alguna franja del profesor
// y en esa franja y fecha ya se registró la entrada.
// Devuelve false sin modificar nada si la fecha cae en sábado, domingo o feriado nacional.
bool SistemaAsistencia::registrarSalida(std::string cedula, std::string fecha, Hora* hora)
{
   // La fecha debe ser AAAA-MM-DD y existir en el calendario; sin hora no hay nada que comparar
   if (!Validador::validarFecha(fecha) || hora == nullptr)
   {
      return false;
   }

   // Sábados y domingos no hay clases: se rechaza antes de buscar la asistencia,
   // así ninguna asistencia cambia de estado. La fecha llega como parámetro (no se lee el reloj)
   if (Validador::esFinDeSemana(fecha))
   {
      return false;
   }

   // Decisión 58: en un feriado nacional tampoco se registra la salida; ninguna asistencia cambia
   if (Feriados::esFeriado(fecha))
   {
      return false;
   }

   // El profesor debe estar registrado
   Profesor* profesor = profesores->buscar(cedula);
   if (profesor == nullptr)
   {
      return false;
   }

   // Debe existir una franja cuya ventana de salida [final, final + 10] contenga la hora.
   // Con franjas consecutivas (7-9 y 9-11), a las 09:05 esta es la franja 7-9
   FranjaHoraria* franja = profesor->buscarFranjaParaSalida(hora);
   if (franja == nullptr)
   {
      return false;
   }

   // Para obtener la clave se usa una asistencia temporal, así el formato de la clave
   // se define en un solo lugar (Asistencia::getClave). Se libera enseguida
   Asistencia* consulta = new Asistencia(cedula, fecha, franja->getHoraInicio());
   std::string clave = consulta->getClave();
   delete consulta;

   // No se puede registrar salida sin una entrada previa en esa franja y fecha
   Asistencia* asistencia = asistencias->buscar(clave);
   if (asistencia == nullptr)
   {
      return false;
   }

   // Solo se registra la salida si está en estado 1; si ya está completa se rechaza
   if (!asistencia->tieneEntrada())
   {
      return false;
   }

   // Estado 1 -> 2. hora no se libera: la asistencia guarda una copia
   asistencia->registrarSalida(hora);
   return true;
}

////////////////////////////////////////////////////////////////////////
// Name:       SistemaAsistencia::mostrarAsistencias()
// Purpose:    Implementation of SistemaAsistencia::mostrarAsistencias()
// Return:     void
////////////////////////////////////////////////////////////////////////

// Muestra todas las asistencias ordenadas por fecha y hora de inicio. fechaActual y horaActual
// (paso 47) solo se pasan a cada asistencia para que diga si su salida está pendiente.
void SistemaAsistencia::mostrarAsistencias(std::string fechaActual, Hora* horaActual) const
{
   if (asistencias->estaVacia())
   {
      std::cout << "No hay asistencias registradas." << std::endl;
      return;
   }

   // Decisión 61: se muestran ordenadas por fecha y hora de inicio de la franja. Se copia cada puntero en un
   // arreglo dinámico (la lista sigue siendo la dueña de las asistencias), Shellsort ordena el arreglo y,
   // después de mostrarlas, se libera solo el arreglo, nunca las asistencias (índice sin dueño, decisión 32)
   int total = asistencias->getTamanio();
   Asistencia** arreglo = new Asistencia*[total];
   for (int i = 0; i < total; i++)
   {
      *(arreglo + i) = asistencias->obtener(i);
   }
   Ordenamiento::shellsort(arreglo, total);
   for (int i = 0; i < total; i++)
   {
      (*(arreglo + i))->mostrar(fechaActual, horaActual);   // con el reloj que trajo Menu (paso 47)
   }
   delete[] arreglo;   // solo el arreglo de punteros
}

////////////////////////////////////////////////////////////////////////
// Name:       SistemaAsistencia::mostrarAsistenciaProfesor(std::string cedula)
// Purpose:    Implementation of SistemaAsistencia::mostrarAsistenciaProfesor()
// Parameters:
// - cedula
// Return:     void
////////////////////////////////////////////////////////////////////////

// Recorre las asistencias y muestra solo las de esa cédula. fechaActual y horaActual, como en
// mostrarAsistencias (paso 47).
void SistemaAsistencia::mostrarAsistenciaProfesor(std::string cedula, std::string fechaActual,
                                                  Hora* horaActual) const
{
   // Decisión 61: primero se juntan en un arreglo dinámico solo las asistencias de esa cédula, después Shellsort
   // las ordena por fecha y hora de inicio de la franja, y al final se libera el arreglo (no las asistencias).
   // Se recorre con getTamanio() y obtener(i), métodos de la interfaz IListaDoble
   // (getCabeza/getCola existen solo para las pruebas de la lista, decisión 16)
   Asistencia** arreglo = new Asistencia*[asistencias->getTamanio()];   // a lo sumo todas son de esa cédula
   int cantidad = 0;   // cuántas son de esa cédula
   for (int i = 0; i < asistencias->getTamanio(); i++)
   {
      Asistencia* asistencia = asistencias->obtener(i);
      if (asistencia->getCedulaProfesor() == cedula)
      {
         *(arreglo + cantidad) = asistencia;   // solo se guarda el puntero
         cantidad++;
      }
   }
   Ordenamiento::shellsort(arreglo, cantidad);
   for (int i = 0; i < cantidad; i++)
   {
      (*(arreglo + i))->mostrar(fechaActual, horaActual);   // con el reloj que trajo Menu (paso 47)
   }
   bool encontro = cantidad > 0;   // indica si se mostró al menos una asistencia
   delete[] arreglo;               // solo el arreglo de punteros

   if (!encontro)
   {
      std::cout << "No hay asistencias registradas para la cédula " << cedula << "." << std::endl;
   }
}

// Agregado al modelo (decisión 10, aprobada en la Fase 11).
// Muestra cada profesor registrado; Profesor::mostrar() incluye sus franjas con sangría,
// lo que ayuda al administrador a ver las cédulas antes de asignar una franja.
void SistemaAsistencia::mostrarProfesores(void) const
{
   if (profesores->estaVacia())
   {
      std::cout << "No hay profesores registrados." << std::endl;
      return;
   }
   profesores->mostrarTodos();
}

// Agregado al modelo (decisión 28).
// Indica si hay un profesor registrado con esa cédula. Recibe la cédula y devuelve true si existe;
// con la cédula vacía devuelve false. Solo consulta: no crea, no modifica ni libera nada.
bool SistemaAsistencia::existeProfesor(std::string cedula) const
{
   // Una cédula vacía nunca corresponde a un profesor (agregarProfesor exige una cédula válida)
   if (cedula.empty())
   {
      return false;
   }

   // Decisión 34: se busca en el árbol binario en lugar de recorrer la lista. En cada nodo se
   // baja a un solo lado, así no se revisan todos los profesores. La clave del árbol es la cédula.
   // buscar devuelve el puntero al profesor (que sigue siendo de la lista) o nullptr si no está;
   // aquí solo se compara el puntero, no se guarda ni se libera
   return arbolProfesores->buscar(cedula) != nullptr;
}

// Agregado en la ampliación (decisión 34).
// Busca la cédula en el árbol y devuelve en comparaciones cuántos nodos revisó.
// Devuelve true si la encontró. Solo consulta.
bool SistemaAsistencia::buscarEnArbol(std::string cedula, int& comparaciones) const
{
   // El árbol cuenta las comparaciones (0 si está vacío) y devuelve nullptr si no la encuentra
   return arbolProfesores->buscar(cedula, comparaciones) != nullptr;
}

// Agregado en la ampliación (decisión 34).
// Dibuja el árbol con ramas y muestra los tres recorridos, cada uno en su línea.
void SistemaAsistencia::mostrarArbol(bool ramasUnicode) const
{
   if (arbolProfesores->estaVacio())
   {
      std::cout << "No hay profesores registrados." << std::endl;
      return;
   }
   std::cout << "Árbol binario de búsqueda de profesores (por cédula):" << std::endl;
   arbolProfesores->imprimir(ramasUnicode);
   std::cout << "Preorden:  " << arbolProfesores->preorden() << std::endl;
   std::cout << "Inorden:   " << arbolProfesores->inorden() << std::endl;
   std::cout << "Postorden: " << arbolProfesores->postorden() << std::endl;
}

// Agregado en la ampliación (decisión 51).
// Devuelve el puntero como const: quien lo recibe puede recorrer el árbol, pero no modificarlo.
const ArbolBinario<Profesor>* SistemaAsistencia::getArbolProfesores(void) const
{
   return arbolProfesores;
}

// Agregado en el paso 45.
// Devuelve el puntero como const: quien lo recibe puede recorrer el trie, pero no modificarlo.
const Trie<Profesor>* SistemaAsistencia::getTrieCedulas(void) const
{
   return trieCedulas;
}

// Agregado en la ampliación (decisión 35).
// Dibuja el trie y luego lista las cédulas ordenadas con el radix del trie.
void SistemaAsistencia::mostrarTrie(bool ramasUnicode) const
{
   int total = trieCedulas->getCantidad();
   if (total == 0)
   {
      std::cout << "No hay profesores registrados." << std::endl;
      return;
   }
   std::cout << "Trie de cédulas (un nivel por dígito):" << std::endl;
   trieCedulas->imprimir(ramasUnicode);

   // Arreglo dinámico de punteros donde el trie deja los profesores ordenados.
   // El arreglo es del sistema; los profesores siguen siendo de la lista
   Profesor** ordenados = new Profesor*[total];
   int n = 0;
   trieCedulas->ordenar(ordenados, n);

   std::cout << "Cédulas ordenadas (radix):";
   for (int i = 0; i < n; i++)
   {
      std::cout << " " << (*(ordenados + i))->getCedula();   // casilla i con aritmética de punteros
   }
   std::cout << std::endl;

   // Se libera solo el arreglo (delete[] porque se creó con new[]), nunca los profesores
   delete[] ordenados;
}

// Agregado en la ampliación (decisión 36).
// Búsqueda secuencial: revisa los profesores uno por uno, desde el primero registrado, hasta
// encontrar la cédula o acabar la lista. En el peor caso compara con todos (orden n).
bool SistemaAsistencia::buscarSecuencial(std::string cedula, int& comparaciones) const
{
   comparaciones = 0;
   // Se recorre con getTamanio() y obtener(i), métodos de la interfaz de la lista
   for (int i = 0; i < profesores->getTamanio(); i++)
   {
      comparaciones++;   // se compara la cédula buscada con la del profesor i
      if (profesores->obtener(i)->getCedula() == cedula)
      {
         return true;   // encontrada: no hace falta seguir
      }
   }
   // Se revisó toda la lista sin encontrarla
   return false;
}

// Agregado en la ampliación (decisión 36).
// Búsqueda binaria: necesita los datos ordenados, así que primero el trie entrega los profesores
// ordenados por cédula (radix). Luego en cada paso compara con el elemento del medio y descarta
// la mitad donde no puede estar (orden log n).
bool SistemaAsistencia::buscarBinaria(std::string cedula, int& comparaciones) const
{
   comparaciones = 0;
   int total = trieCedulas->getCantidad();
   if (total == 0)
   {
      return false;   // sin profesores no hay nada que buscar
   }

   // Arreglo dinámico temporal con los profesores ordenados. El arreglo es de este método;
   // los profesores siguen siendo de la lista
   Profesor** ordenados = new Profesor*[total];
   int n = 0;
   trieCedulas->ordenar(ordenados, n);

   // Límites de la parte del arreglo donde todavía puede estar la cédula
   int bajo = 0;         // primera posición posible
   int alto = n - 1;     // última posición posible
   bool encontrado = false;

   // Mientras la parte no esté vacía
   while (bajo <= alto)
   {
      // Medio calculado así en vez de (bajo + alto) / 2 para no desbordar con números grandes
      int medio = bajo + (alto - bajo) / 2;
      std::string cedulaMedio = (*(ordenados + medio))->getCedula();   // casilla medio del arreglo
      comparaciones++;   // se compara la cédula buscada con la del medio

      if (cedula == cedulaMedio)
      {
         encontrado = true;   // está justo en el medio
         break;
      }
      else if (cedula < cedulaMedio)
      {
         alto = medio - 1;    // es menor: solo puede estar en la mitad izquierda
      }
      else
      {
         bajo = medio + 1;    // es mayor: solo puede estar en la mitad derecha
      }
   }

   // Se libera solo el arreglo temporal (delete[] por haberlo creado con new[]), nunca los profesores
   delete[] ordenados;
   return encontrado;
}

// Agregado en la ampliación (decisión 37).
// Arma la clave con el mismo formato que Asistencia::getClave y la busca en el hash abierto:
// solo se revisa la cadena de una cubeta, no todas las asistencias.
bool SistemaAsistencia::existeAsistencia(std::string cedula, std::string fecha, std::string horaInicio) const
{
   std::string clave = cedula + "-" + fecha + "-" + horaInicio;   // ej. 1710034065-2026-11-10-07:00
   return hashAsistencias->buscar(clave) != nullptr;
}

// Agregado en la ampliación (decisión 37; formato del paso 47).
// Muestra un resumen de la tabla y luego cada casilla (cubeta) con su cadena, una asistencia por línea.
// Todas las líneas entran en 72 columnas: la más larga es la del resumen (unas 65).
void SistemaAsistencia::mostrarHashAsistencias(void) const
{
   if (hashAsistencias->getCantidad() == 0)
   {
      std::cout << "No hay asistencias registradas." << std::endl;
      return;
   }

   // El factor de carga se arma aparte con 2 decimales, para no cambiar el formato de std::cout
   std::ostringstream factor;
   factor << std::fixed << std::setprecision(2) << hashAsistencias->factorCarga();

   // Resumen: tamaño de la tabla, cuántas asistencias guarda y cuánto se llenó
   int masLlena = hashAsistencias->cubetaMasLlena();   // hay al menos una asistencia: nunca es -1
   int enMasLlena = hashAsistencias->contarEnCubeta(masLlena);
   std::cout << "Hash abierto de asistencias (encadenamiento)" << std::endl;
   std::cout << "Capacidad: " << hashAsistencias->getCapacidad() << " casillas · Asistencias: "
             << hashAsistencias->getCantidad() << " · Factor de carga: " << factor.str() << std::endl;
   std::cout << "Casilla más llena: " << numeroCasilla(masLlena) << " ("
             << enMasLlena << (enMasLlena == 1 ? " asistencia" : " asistencias") << ")" << std::endl;
   std::cout << std::endl;

   // Un bloque por casilla: su número y cuántas tiene, y debajo cada asistencia de su cadena
   for (int i = 0; i < hashAsistencias->getCapacidad(); i++)
   {
      int total = hashAsistencias->contarEnCubeta(i);
      if (total == 0)
      {
         std::cout << "Casilla " << numeroCasilla(i) << " (vacía)" << std::endl;   // vacía: una sola línea
         continue;
      }
      std::cout << "Casilla " << numeroCasilla(i) << " (" << total
                << (total == 1 ? " asistencia" : " asistencias") << ")" << std::endl;
      // En el orden de la cadena: la cabeza es la última que se insertó en esa casilla
      for (int k = 0; k < total; k++)
      {
         Asistencia* asistencia = hashAsistencias->obtenerDeCubeta(i, k);
         std::string inicio = (asistencia->getHoraInicioFranja() != nullptr)
                                 ? asistencia->getHoraInicioFranja()->toString() : "--:--";
         std::cout << "  " << asistencia->getCedulaProfesor() << " · " << asistencia->getFecha()
                   << " · " << inicio << std::endl;
      }
   }
}

// Agregado en el paso 47.
// Arma el número con al menos dos cifras ("03"), para que las casillas queden alineadas.
std::string SistemaAsistencia::numeroCasilla(int posicion) const
{
   std::ostringstream texto;
   texto << std::setw(2) << std::setfill('0') << posicion;   // stream propio: std::cout no cambia
   return texto.str();
}

// Agregado en la ampliación (decisión 37).
// Arma la clave AULA#HH:MM con el aula en mayúsculas y la busca en el hash cerrado.
bool SistemaAsistencia::aulaOcupada(std::string aula, std::string horaInicio, std::string& cedula) const
{
   // buscar solo cambia cedula si encuentra la clave
   return hashAulas->buscar(Validador::enMayusculas(aula) + "#" + horaInicio, cedula);
}

// Agregado en la ampliación (decisión 37).
// Muestra los datos generales de la tabla y luego sus casillas.
void SistemaAsistencia::mostrarHashAulas(void) const
{
   if (hashAulas->getCantidad() == 0)
   {
      std::cout << "No hay franjas asignadas." << std::endl;
      return;
   }
   std::cout << "Hash cerrado de aulas ocupadas (direccionamiento abierto, sondeo lineal)" << std::endl;
   std::cout << "Aulas ocupadas: " << hashAulas->getCantidad()
             << " | Casillas: " << hashAulas->getCapacidad()
             << " | Factor de carga: " << hashAulas->factorCarga() << std::endl;
   // Explicación para quien lee la tabla (paso 34b)
   std::cout << "Cada aula a una hora se guarda en la casilla que calcula la función hash; "
                "si está ocupada, pasa a la siguiente libre (sondeo lineal)" << std::endl;
   hashAulas->mostrar();
}

// Agregado en la ampliación (decisión 38; NRC en el paso 39, decisión 60).
// Todo sale de los datos del sistema: no se inventa ningún vértice ni conexión.
void SistemaAsistencia::construirGrafo(Grafo* grafo) const
{
   for (int i = 0; i < profesores->getTamanio(); i++)
   {
      Profesor* profesor = profesores->obtener(i);
      std::string cedula = profesor->getCedula();
      grafo->agregarVertice(cedula);   // aunque no tenga franjas: queda como vértice aislado

      ListaDoble<FranjaHoraria>* franjas = profesor->getFranjas();
      for (int j = 0; j < franjas->getTamanio(); j++)
      {
         // En mayúsculas, para que A-101 y a-101 sean el mismo vértice (decisión 25). Con el formato fijo
         // A-101 (paso 42) un aula empieza siempre con una letra, así que nunca coincide con una cédula
         std::string aula = Validador::enMayusculas(franjas->obtener(j)->getAula());
         grafo->agregarVertice(aula);   // si ya existe, no se repite

         // Decisión 60: la franja une profesor -> NRC -> aula. El vértice lleva "NRC " delante y un espacio,
         // que ninguna cédula ni aula puede tener (validarAula no acepta espacios), así nunca se confunden
         std::string nrc = franjas->obtener(j)->getNrc();
         if (!nrc.empty())
         {
            std::string verticeNrc = "NRC " + nrc;
            grafo->agregarVertice(verticeNrc);            // un mismo NRC en varias franjas es un solo vértice
            grafo->agregarArista(cedula, verticeNrc);     // el profesor dicta ese NRC
            grafo->agregarArista(verticeNrc, aula);       // ese NRC se dicta en esa aula
         }
         else
         {
            // Franja sin NRC (cargada de una línea antigua): no hay vértice NRC, así que el profesor se une
            // directo con el aula para no perder la conexión
            grafo->agregarArista(cedula, aula);
         }
      }
   }
}

// Agregado en la ampliación (decisión 38).
// Arma el grafo, lo muestra y lo libera.
void SistemaAsistencia::mostrarGrafo(bool ramasUnicode) const
{
   if (profesores->estaVacia())
   {
      std::cout << "No hay profesores registrados." << std::endl;
      return;
   }
   Grafo* grafo = new Grafo();
   construirGrafo(grafo);
   // Paso 47: la explicación va en dos líneas cortas para entrar en 72 columnas
   std::cout << "Matriz de adyacencia: 1 = conectados, · = sin conexión." << std::endl;
   std::cout << "Se conectan profesor y NRC, NRC y aula (o profesor y aula sin NRC)." << std::endl;
   grafo->mostrarMatriz();
   std::cout << "Grafo de profesores, NRC y aulas (cada vértice con sus conexiones):" << std::endl;
   grafo->imprimir(ramasUnicode);
   std::cout << "Grupos que no comparten NRC ni aulas: " << grafo->contarGrupos() << std::endl;
   delete grafo;
}

// Agregado en la ampliación (decisión 38).
// verticeDe reconoce un NRC y pasa las aulas a mayúsculas (una cédula no tiene letras).
std::string SistemaAsistencia::bfsGrafo(std::string origen) const
{
   Grafo* grafo = new Grafo();
   construirGrafo(grafo);
   std::string texto = grafo->bfs(verticeDe(grafo, origen));
   delete grafo;
   return texto;
}

// Agregado en la ampliación (decisión 38).
std::string SistemaAsistencia::dfsGrafo(std::string origen) const
{
   Grafo* grafo = new Grafo();
   construirGrafo(grafo);
   std::string texto = grafo->dfs(verticeDe(grafo, origen));
   delete grafo;
   return texto;
}

// Agregado en la ampliación (decisión 38).
std::string SistemaAsistencia::caminoGrafo(std::string origen, std::string destino) const
{
   Grafo* grafo = new Grafo();
   construirGrafo(grafo);
   std::string texto = grafo->camino(verticeDe(grafo, origen), verticeDe(grafo, destino));
   delete grafo;
   return texto;
}

// Agregado en la ampliación (decisión 38).
int SistemaAsistencia::gruposGrafo(void) const
{
   Grafo* grafo = new Grafo();
   construirGrafo(grafo);
   int grupos = grafo->contarGrupos();
   delete grafo;
   return grupos;
}

// Agregado en la ampliación (decisión 50).
// Busca al profesor en el árbol y mira si su lista de franjas tiene elementos.
bool SistemaAsistencia::tieneFranjas(std::string cedula) const
{
   Profesor* profesor = arbolProfesores->buscar(cedula);   // sigue siendo de la lista: no se libera
   return profesor != nullptr && !profesor->getFranjas()->estaVacia();
}

// Agregado en el paso 37b (decisión 62).
// Busca al profesor en el árbol y luego la franja en su lista por la clave cedula-HH:MM (sección 4),
// la misma con la que Profesor::agregarFranja reconoce una franja duplicada.
bool SistemaAsistencia::tieneFranja(std::string cedula, std::string horaInicio) const
{
   Profesor* profesor = arbolProfesores->buscar(cedula);   // sigue siendo de la lista: no se libera
   if (profesor == nullptr)
   {
      return false;   // sin profesor no hay franjas que revisar
   }
   // buscar devuelve nullptr si la clave no está; la franja sigue siendo del profesor
   return profesor->getFranjas()->buscar(cedula + "-" + horaInicio) != nullptr;
}

// Agregado en el hito 20 (decisiones 59 y 62).
// Recorre los profesores y sus franjas, igual que la comprobación del aula (decisión 25), y se detiene
// en la primera franja con ese NRC. Un NRC tiene un solo profesor, así que no hace falta seguir.
bool SistemaAsistencia::nrcAsignado(std::string nrc, std::string& cedula) const
{
   // Las franjas sin NRC no pertenecen a nadie: un NRC vacío nunca está asignado
   if (nrc.empty())
   {
      return false;
   }
   for (int i = 0; i < profesores->getTamanio(); i++)
   {
      Profesor* profesor = profesores->obtener(i);   // solo se consulta: la lista sigue siendo su dueña
      ListaDoble<FranjaHoraria>* franjas = profesor->getFranjas();
      for (int j = 0; j < franjas->getTamanio(); j++)
      {
         if (franjas->obtener(j)->getNrc() == nrc)
         {
            cedula = profesor->getCedula();   // se informa quién lo tiene
            return true;
         }
      }
   }
   return false;   // nadie lo tiene: cedula queda como estaba
}

// Agregado en la ampliación (decisión 50).
// Usa la misma regla que registrarEntrada (Profesor::buscarFranjaParaEntrada), así el motivo que
// muestra el menú no puede contradecir a la regla que aplica el sistema.
bool SistemaAsistencia::ventanaEntradaAbierta(std::string cedula, Hora* hora, std::string& horaInicio) const
{
   Profesor* profesor = arbolProfesores->buscar(cedula);
   if (profesor == nullptr)
   {
      return false;
   }
   FranjaHoraria* franja = profesor->buscarFranjaParaEntrada(hora);   // nullptr si ninguna está abierta
   if (franja == nullptr)
   {
      return false;
   }
   horaInicio = franja->getHoraInicio()->toString();   // la franja se identifica por su hora de inicio
   return true;
}

// Agregado en la ampliación (decisión 50).
// Igual que ventanaEntradaAbierta, con la regla que usa registrarSalida.
bool SistemaAsistencia::ventanaSalidaAbierta(std::string cedula, Hora* hora, std::string& horaInicio) const
{
   Profesor* profesor = arbolProfesores->buscar(cedula);
   if (profesor == nullptr)
   {
      return false;
   }
   FranjaHoraria* franja = profesor->buscarFranjaParaSalida(hora);
   if (franja == nullptr)
   {
      return false;
   }
   // Aunque sea la ventana de salida, la franja se sigue identificando por su hora de inicio
   horaInicio = franja->getHoraInicio()->toString();
   return true;
}

// Agregado en la ampliación (decisión 50).
// Busca la asistencia por su clave en el hash abierto y consulta su estado.
bool SistemaAsistencia::asistenciaCompleta(std::string cedula, std::string fecha, std::string horaInicio) const
{
   Asistencia* asistencia = hashAsistencias->buscar(cedula + "-" + fecha + "-" + horaInicio);
   return asistencia != nullptr && asistencia->estaCompleta();   // estado 2: entrada y salida
}

// Agregado en la ampliación (decisión 50).
// Revisa las franjas del profesor hasta encontrar una con entrada registrada y sin salida.
bool SistemaAsistencia::tieneSalidaPendiente(std::string cedula, std::string fecha) const
{
   Profesor* profesor = arbolProfesores->buscar(cedula);
   if (profesor == nullptr)
   {
      return false;
   }

   ListaDoble<FranjaHoraria>* franjas = profesor->getFranjas();
   for (int i = 0; i < franjas->getTamanio(); i++)
   {
      std::string inicio = franjas->obtener(i)->getHoraInicio()->toString();
      // Una asistencia solo existe si se registró la entrada; si no está completa, falta la salida
      if (existeAsistencia(cedula, fecha, inicio) && !asistenciaCompleta(cedula, fecha, inicio))
      {
         return true;
      }
   }
   return false;
}

// Agregado en la ampliación (decisión 50).
// Recorre las franjas del profesor y se queda con la ventana más temprana que todavía sirva.
std::string SistemaAsistencia::proximaVentana(std::string cedula, std::string fecha, Hora* hora, bool entrada) const
{
   Profesor* profesor = arbolProfesores->buscar(cedula);
   // Sin profesor, sin hora, en fin de semana o en feriado nacional (decisión 58) no hay ninguna ventana que ofrecer
   if (profesor == nullptr || hora == nullptr || Validador::esFinDeSemana(fecha) || Feriados::esFeriado(fecha))
   {
      return "";
   }

   std::string texto;         // ventana elegida ("" mientras no haya ninguna)
   int mejorInicio = 0;       // minutos en que empieza la ventana elegida
   ListaDoble<FranjaHoraria>* franjas = profesor->getFranjas();
   for (int i = 0; i < franjas->getTamanio(); i++)
   {
      FranjaHoraria* franja = franjas->obtener(i);
      std::string inicioFranja = franja->getHoraInicio()->toString();

      // ¿Esta franja todavía necesita el registro que se busca?
      bool tieneEntrada = existeAsistencia(cedula, fecha, inicioFranja);
      bool sirve = entrada ? !tieneEntrada
                           : (tieneEntrada && !asistenciaCompleta(cedula, fecha, inicioFranja));
      if (!sirve)
      {
         continue;
      }

      // La ventana de entrada empieza con la clase; la de salida, cuando la clase termina
      Hora* desde = entrada ? franja->getHoraInicio() : franja->getHoraFinal();
      Hora* hasta = desde->sumarMinutos(10);   // objeto nuevo: se libera al final de la vuelta

      // Se descarta si ya se cerró; entre las demás gana la que empieza antes
      // (las franjas están en orden de asignación, no de horario)
      if (hora->esMenorIgual(hasta) && (texto.empty() || desde->getTotalMinutos() < mejorInicio))
      {
         texto = desde->toString() + " - " + hasta->toString();
         mejorInicio = desde->getTotalMinutos();
      }
      delete hasta;
   }
   return texto;
}

// Método privado auxiliar (decisión 25).
// Compara dos aulas letra por letra sin distinguir mayúsculas: "A-101" y "a-101" son la misma.
// No usa <cctype> (regla 8): pasa cada letra a mayúscula a mano. Basta con las letras de la
// 'a' a la 'z' porque validarAula solo acepta letras sin tildes, números y guion.
bool SistemaAsistencia::mismaAula(std::string a, std::string b) const
{
   // Si tienen distinta cantidad de caracteres no pueden ser la misma aula
   if (a.length() != b.length())
   {
      return false;
   }

   // Se compara posición por posición
   for (std::string::size_type i = 0; i < a.length(); i++)
   {
      char letraA = a[i];   // carácter de la primera aula
      char letraB = b[i];   // carácter de la segunda aula

      // Si es minúscula, se pasa a mayúscula restando la distancia entre 'a' y 'A'
      // (en ASCII las minúsculas están 32 posiciones después de las mayúsculas)
      if (letraA >= 'a' && letraA <= 'z')
      {
         letraA = letraA - ('a' - 'A');
      }
      if (letraB >= 'a' && letraB <= 'z')
      {
         letraB = letraB - ('a' - 'A');
      }

      // Números, guiones y mayúsculas no cambian; si un carácter difiere, son aulas distintas
      if (letraA != letraB)
      {
         return false;
      }
   }

   // Todos los caracteres coincidieron: es la misma aula
   return true;
}

// Método privado auxiliar (paso 39).
// Primero prueba el NRC y, si no existe ese vértice (por ejemplo, un aula llamada "12345"), el texto tal cual.
std::string SistemaAsistencia::verticeDe(const Grafo* grafo, std::string texto) const
{
   if (Validador::validarNRC(texto) && grafo->indiceDe("NRC " + texto) != -1)
   {
      return "NRC " + texto;
   }
   return Validador::enMayusculas(texto);   // "nrc 12345" también queda como "NRC 12345"
}

// Agregado en el paso 42 (decisión 64).
// Muestra las asistencias tal como están en la lista: en el orden en que se registraron.
void SistemaAsistencia::mostrarAsistenciasRegistro(std::string fechaActual, Hora* horaActual) const
{
   if (asistencias->estaVacia())
   {
      std::cout << "No hay asistencias registradas." << std::endl;
      return;
   }
   // Paso 47: se recorre con obtener(i) (de la cabeza a la cola, como mostrarTodos) para poder pasarle a
   // cada asistencia el reloj que trajo Menu; mostrarTodos solo sabe llamar a mostrar() sin datos
   for (int i = 0; i < asistencias->getTamanio(); i++)
   {
      asistencias->obtener(i)->mostrar(fechaActual, horaActual);
   }
}

// Agregado en el paso 42 (decisión 64).
// Copia los punteros a un arreglo, lo ordena con Shellsort para contar las comparaciones y libera solo el
// arreglo (índice sin dueño, decisión 32). La lista y las asistencias no cambian.
int SistemaAsistencia::comparacionesShellsort(void) const
{
   int total = asistencias->getTamanio();
   if (total < 2)
   {
      return 0;   // con una o ninguna no hay nada que comparar
   }
   Asistencia** arreglo = new Asistencia*[total];
   for (int i = 0; i < total; i++)
   {
      *(arreglo + i) = asistencias->obtener(i);
   }
   int comparaciones = Ordenamiento::shellsort(arreglo, total);
   delete[] arreglo;   // solo el arreglo de punteros
   return comparaciones;
}

// Agregado en el paso 42 (decisión 64): profesores registrados.
int SistemaAsistencia::getCantidadProfesores(void) const
{
   return profesores->getTamanio();
}

// Agregado en el paso 42 (decisión 64): suma las franjas de cada profesor.
int SistemaAsistencia::getCantidadClases(void) const
{
   int total = 0;
   for (int i = 0; i < profesores->getTamanio(); i++)
   {
      total += profesores->obtener(i)->getFranjas()->getTamanio();
   }
   return total;
}

// Agregado en el paso 42 (decisión 64): asistencias registradas (cada una es una franja en una fecha).
int SistemaAsistencia::getCantidadAsistencias(void) const
{
   return asistencias->getTamanio();
}

// Agregado en el paso 42 (decisión 64): ocupación del hash cerrado de aulas.
void SistemaAsistencia::ocupacionAulas(int& ocupadas, int& capacidad) const
{
   ocupadas = hashAulas->getCantidad();
   capacidad = hashAulas->getCapacidad();
}
