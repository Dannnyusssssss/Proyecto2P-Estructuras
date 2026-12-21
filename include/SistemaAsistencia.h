/***********************************************************************
 * Module:  SistemaAsistencia.h
 * Author:  gdann
 * Modified: martes, 3 de noviembre de 2026 10:28:38
 * Purpose: Declaration of the class SistemaAsistencia
 ***********************************************************************/

// Archivo: SistemaAsistencia.h
// Contiene la declaración de la clase SistemaAsistencia, que aplica las reglas de negocio
// del registro de asistencia docente.

#if !defined(__Proyecto_SistemaAsistencia_h)
#define __Proyecto_SistemaAsistencia_h

class Profesor;
class Asistencia;

#include "Profesor.h"
#include "FranjaHoraria.h"
#include "Hora.h"
#include "Asistencia.h"
#include "ListaDoble.h"
#include "ArbolBinario.h"
#include "Trie.h"
#include "TablaHashAbierta.h"
#include "TablaHashCerrada.h"
#include "Grafo.h"
#include <string>

// Clase SistemaAsistencia
// Controlador del sistema: guarda los profesores y las asistencias, valida los datos con el
// Validador y aplica todas las reglas de negocio (cédulas únicas, ventanas de 10 minutos,
// una asistencia por cédula + fecha + franja, no hay salida sin entrada).
// NUNCA consulta el reloj: la fecha y la hora llegan siempre como parámetros, para que las
// pruebas puedan usar cualquier hora.
// Es dueña de sus dos listas (y, a través de ellas, de todos los profesores y asistencias).
class SistemaAsistencia
{
public:
   // Crea el sistema con las listas de profesores y asistencias vacías.
   SistemaAsistencia();

   // Libera las dos listas, que a su vez liberan cada profesor (con sus franjas) y cada asistencia.
   ~SistemaAsistencia();

   // Copia bloqueada: una copia compartiría las mismas listas y al destruirse
   // ambos sistemas se haría delete dos veces de la misma memoria.
   SistemaAsistencia(const SistemaAsistencia&) = delete;
   SistemaAsistencia& operator=(const SistemaAsistencia&) = delete;

   // Agrega el profesor. Rechaza (devuelve false) si pro es nullptr, si la cédula no es válida,
   // si el nombre o el apellido no son válidos, o si ya existe un profesor con esa cédula.
   // Propiedad de la memoria: si devuelve true, el sistema pasa a ser dueño del profesor;
   // si devuelve false, quien llamó conserva el profesor y debe liberarlo.
   bool agregarProfesor(Profesor* pro);

   // Agrega la franja al profesor con esa cédula. Rechaza (devuelve false) si fra es nullptr,
   // si no existe el profesor, si el aula no es válida, si esa aula ya está ocupada en ese
   // horario por otro profesor (sin distinguir mayúsculas: A-101 y a-101 son la misma aula)
   // o si el profesor rechaza la franja (no predefinida, de otra cédula, duplicada o cruzada).
   // Propiedad de la memoria: si devuelve true, el profesor pasa a ser dueño de la franja;
   // si devuelve false, quien llamó conserva la franja y debe liberarla.
   bool agregarFranja(std::string cedula, FranjaHoraria* fra);

   // Registra la entrada del profesor en la fecha y hora indicadas. Rechaza (devuelve false) si
   // la fecha no es válida, hora es nullptr, no existe el profesor, ninguna franja suya tiene la
   // ventana de entrada abierta a esa hora, o ya existe la asistencia de esa franja y fecha.
   // Solo consulta hora: no la libera (la asistencia guarda su propia copia).
   bool registrarEntrada(std::string cedula, std::string fecha, Hora* hora);

   // Registra la salida del profesor en la fecha y hora indicadas. Rechaza (devuelve false) si
   // la fecha no es válida, hora es nullptr, no existe el profesor, ninguna franja suya tiene la
   // ventana de salida abierta a esa hora, no hubo entrada en esa franja y fecha, o la asistencia
   // ya estaba completa. Solo consulta hora: no la libera.
   bool registrarSalida(std::string cedula, std::string fecha, Hora* hora);

   // Muestra todas las asistencias, o "No hay asistencias registradas." si no hay ninguna.
   // Desde el paso 40 (decisión 61) salen ordenadas por fecha y hora de inicio de la franja (Shellsort).
   // Paso 47: fechaActual y horaActual son el reloj que lee Menu (el sistema no lo lee); con ellos, una
   // salida que falta dice "pendiente" o "no la marcó" (ver Asistencia::mostrar). horaActual solo se
   // consulta. Sin ellos (por defecto) la salida que falta sale como "--:--".
   void mostrarAsistencias(std::string fechaActual = "", Hora* horaActual = nullptr) const;

   // Muestra las asistencias de esa cédula, o un mensaje si no tiene ninguna.
   // Desde el paso 40 (decisión 61) salen ordenadas por fecha y hora de inicio de la franja (Shellsort).
   // Paso 47: fechaActual y horaActual, igual que en mostrarAsistencias.
   void mostrarAsistenciaProfesor(std::string cedula, std::string fechaActual = "",
                                  Hora* horaActual = nullptr) const;

   // Agregado en el paso 42 (decisión 64): muestra las asistencias en el orden en que se registraron (el de la
   // lista), o "No hay asistencias registradas.". Es el «antes» de la consulta «Asistencias en orden».
   // Paso 47: fechaActual y horaActual, igual que en mostrarAsistencias.
   void mostrarAsistenciasRegistro(std::string fechaActual = "", Hora* horaActual = nullptr) const;

   // Agregado en el paso 42 (decisión 64): devuelve cuántas comparaciones hace Shellsort para ordenar todas las
   // asistencias por fecha y hora (0 si hay una o ninguna). Ordena una copia de los punteros: la lista no cambia.
   int comparacionesShellsort(void) const;

   // Agregados en el paso 42 (decisión 64), para la línea de estado de los menús: cuántos profesores hay
   // registrados, cuántas clases (franjas) tienen asignadas entre todos y cuántas asistencias se registraron.
   int getCantidadProfesores(void) const;
   int getCantidadClases(void) const;
   int getCantidadAsistencias(void) const;

   // Agregado en el paso 42 (decisión 64): deja en ocupadas las casillas ocupadas del hash cerrado de aulas y en
   // capacidad su número total de casillas (crece con el rehash).
   void ocupacionAulas(int& ocupadas, int& capacidad) const;

   // Agregado al modelo (decisión 10, aprobada en la Fase 11): muestra cada profesor con
   // sus franjas, o "No hay profesores registrados." si no hay ninguno.
   void mostrarProfesores(void) const;

   // Agregado al modelo (decisión 28): devuelve true solo si hay un profesor registrado con esa
   // cédula. Con la cédula vacía devuelve false. No modifica nada: el menú lo usa para comprobar
   // al profesor apenas escribe su cédula, antes de mostrarle el submenú.
   bool existeProfesor(std::string cedula) const;

   // Agregado en la ampliación (decisión 34): busca la cédula en el árbol binario de profesores.
   // Devuelve true si la encontró y deja en comparaciones cuántos nodos comparó (0 si no hay
   // profesores). Solo consulta: no modifica nada.
   bool buscarEnArbol(std::string cedula, int& comparaciones) const;

   // Agregado en la ampliación (decisión 34): dibuja el árbol de profesores en la consola y
   // muestra sus recorridos preorden, inorden y postorden. Si no hay profesores lo avisa.
   // ramasUnicode elige entre ├── y los caracteres ASCII (decisión 52).
   void mostrarArbol(bool ramasUnicode = true) const;

   // Agregado en la ampliación (decisión 51): devuelve el árbol de profesores solo para consultarlo
   // (el menú lo dibuja en la ventana). El sistema sigue siendo su dueño: no liberarlo.
   const ArbolBinario<Profesor>* getArbolProfesores(void) const;

   // Agregado en el paso 45: devuelve el trie de cédulas como const, para que el menú saque sus nodos y se los
   // pase a la ventana (igual que getArbolProfesores). Quien lo recibe no debe liberarlo.
   const Trie<Profesor>* getTrieCedulas(void) const;

   // Agregado en la ampliación (decisión 35): dibuja el trie de cédulas y muestra la línea
   // «Cédulas ordenadas (radix): ...» obtenida al recorrer el trie. Si no hay profesores lo avisa.
   // ramasUnicode elige entre ├── y los caracteres ASCII (decisión 52).
   void mostrarTrie(bool ramasUnicode = true) const;

   // Agregado en la ampliación (decisión 36): búsqueda secuencial de la cédula en la lista de
   // profesores, en orden de registro. Devuelve true si la encontró y deja en comparaciones
   // cuántos profesores comparó (0 si no hay ninguno). Solo consulta.
   bool buscarSecuencial(std::string cedula, int& comparaciones) const;

   // Agregado en la ampliación (decisión 36): búsqueda binaria iterativa de la cédula sobre el
   // arreglo de profesores ordenado por el trie (radix). Devuelve true si la encontró y deja en
   // comparaciones cuántos elementos comparó (0 si no hay ninguno). Solo consulta.
   bool buscarBinaria(std::string cedula, int& comparaciones) const;

   // Agregado en la ampliación (decisión 37): indica si ya existe la asistencia de esa cédula,
   // fecha (AAAA-MM-DD) y franja (hora de inicio HH:MM), buscando su clave
   // cedula-fecha-HH:MM en el hash abierto. Solo consulta.
   bool existeAsistencia(std::string cedula, std::string fecha, std::string horaInicio) const;

   // Agregado en la ampliación (decisión 37): muestra el hash abierto de asistencias con sus
   // cubetas y cadenas, o un mensaje si no hay asistencias.
   // Formato del paso 47 (entra en 72 columnas): un resumen (casillas, asistencias, factor de carga con
   // 2 decimales y casilla más llena) y luego cada casilla en su bloque, "Casilla 03 (2 asistencias)" con
   // una línea corta por asistencia ("  cédula · fecha · hora de inicio"), o "Casilla 05 (vacía)".
   void mostrarHashAsistencias(void) const;

   // Agregado en la ampliación (decisión 37): indica si el aula está ocupada en la franja que
   // empieza a horaInicio (HH:MM), buscando "AULA#HH:MM" en el hash cerrado (sin distinguir
   // mayúsculas). Si está ocupada devuelve true y deja en cedula la del profesor; si no, devuelve
   // false y no cambia cedula. Solo consulta.
   bool aulaOcupada(std::string aula, std::string horaInicio, std::string& cedula) const;

   // Agregado en la ampliación (decisión 37): muestra el hash cerrado de aulas ocupadas, o un
   // mensaje si no hay franjas asignadas.
   void mostrarHashAulas(void) const;

   // --- Grafo de profesores, NRC y aulas (decisiones 38, 53 y 60) ---
   // El grafo no se guarda: cada consulta lo arma con las franjas de ese momento y lo libera.
   // Las aulas se buscan sin distinguir mayúsculas. Un NRC se busca escribiendo sus 5 dígitos
   // ("12345") o el nombre de su vértice ("NRC 12345").

   // Muestra la matriz de adyacencia, el grafo con ramas y cuántos grupos separados hay, o un mensaje
   // si no hay profesores. ramasUnicode elige entre ├── y los caracteres ASCII.
   void mostrarGrafo(bool ramasUnicode = true) const;

   // Llena el grafo recibido (vacío) con un vértice por profesor, por NRC ("NRC 12345") y por aula. Cada
   // franja con NRC da las aristas profesor–NRC y NRC–aula; una franja sin NRC (líneas antiguas) no crea
   // vértice NRC y une directamente al profesor con el aula (decisión 60). Nada se inventa: todo sale de
   // las franjas. Quien llama es dueño del grafo. El menú lo usa para dibujarlo en la ventana.
   void construirGrafo(Grafo* grafo) const;

   // Recorrido en anchura desde una cédula, un NRC o un aula: nombres separados por ", ", o "" si no existe.
   // Desde un aula muestra a quién afecta cerrarla: sus NRC, sus profesores y lo que se conecta con ellos.
   std::string bfsGrafo(std::string origen) const;

   // Recorrido en profundidad desde una cédula, un NRC o un aula, con el mismo formato.
   std::string dfsGrafo(std::string origen) const;

   // Camino más corto entre dos cédulas, NRC o aulas ("a -> b -> c"), o "" si no hay.
   std::string caminoGrafo(std::string origen, std::string destino) const;

   // Devuelve cuántos grupos de profesores, NRC y aulas no comparten nada entre sí.
   int gruposGrafo(void) const;

   // --- Consultas para explicar un rechazo (decisión 50) ---
   // El menú las usa en orden para saber cuál regla falló. Ninguna modifica nada ni lee el reloj:
   // la fecha y la hora llegan como parámetros. Con una cédula no registrada devuelven false o "".

   // Devuelve true si el profesor tiene al menos una franja asignada.
   bool tieneFranjas(std::string cedula) const;

   // Agregado en el paso 37b (decisión 62): devuelve true si el profesor ya tiene la franja que empieza
   // a horaInicio (HH:MM). Con una cédula no registrada o una hora que no es de ninguna franja suya
   // devuelve false. Solo consulta: el menú la usa para avisar apenas se elige la franja.
   bool tieneFranja(std::string cedula, std::string horaInicio) const;

   // Agregado en el hito 20 (decisiones 59 y 62): indica si algún profesor ya tiene una franja con ese
   // NRC. Si lo tiene devuelve true y deja en cedula la de ese profesor; si no, devuelve false y no cambia
   // cedula. Con un NRC vacío devuelve false (las franjas sin NRC no cuentan). Solo consulta: el menú la
   // usa para avisar apenas se escribe el NRC, y agregarFranja para rechazar el de otro profesor.
   bool nrcAsignado(std::string nrc, std::string& cedula) const;

   // Devuelve true si a esa hora está abierta la ventana de entrada de una franja del profesor y deja
   // en horaInicio el inicio de esa franja (HH:MM). Si no, devuelve false y no cambia horaInicio.
   bool ventanaEntradaAbierta(std::string cedula, Hora* hora, std::string& horaInicio) const;

   // Igual que la anterior, pero con la ventana de salida (los 10 minutos después del final).
   bool ventanaSalidaAbierta(std::string cedula, Hora* hora, std::string& horaInicio) const;

   // Devuelve true si la asistencia de esa cédula, fecha y franja ya tiene entrada y salida.
   bool asistenciaCompleta(std::string cedula, std::string fecha, std::string horaInicio) const;

   // Devuelve true si en esa fecha hay alguna franja con entrada registrada y sin salida.
   bool tieneSalidaPendiente(std::string cedula, std::string fecha) const;

   // Devuelve la próxima ventana de ese día que el profesor todavía puede usar ("09:00 - 09:10"), o ""
   // si no queda ninguna. Con entrada == true busca ventanas de entrada sin registrar; con false, ventanas
   // de salida de franjas con entrada y sin salida. Incluye una ventana que ya esté abierta a esa hora.
   std::string proximaVentana(std::string cedula, std::string fecha, Hora* hora, bool entrada) const;

protected:
private:
   ListaDoble<Profesor>* profesores;      // profesores registrados (el sistema es dueño de la lista)
   ListaDoble<Asistencia>* asistencias;   // asistencias registradas (el sistema es dueño de la lista)

   // Índice de la ampliación (decisiones 32 y 34): árbol binario de búsqueda de los profesores
   // por cédula. El sistema es dueño del árbol, pero el árbol NO es dueño de los profesores:
   // solo guarda punteros a los que están en la lista profesores
   ArbolBinario<Profesor>* arbolProfesores;

   // Índice de la ampliación (decisiones 32 y 35): trie de dígitos con las cédulas de los
   // profesores; recorrerlo en orden es el ordenamiento radix. Tampoco es dueño de los profesores
   Trie<Profesor>* trieCedulas;

   // Índice de la ampliación (decisiones 32 y 37): hash abierto (encadenamiento) de las
   // asistencias por su clave. Tampoco es dueño de las asistencias: son de la lista asistencias
   TablaHashAbierta<Asistencia>* hashAsistencias;

   // Índice de la ampliación (decisión 37): hash cerrado (direccionamiento abierto) que guarda
   // "AULA#HH:MM" -> cédula por cada franja asignada. Solo guarda copias de textos
   TablaHashCerrada* hashAulas;

   // Método privado auxiliar (decisión 25): compara dos nombres de aula sin distinguir
   // mayúsculas de minúsculas. Recibe las dos aulas y devuelve true si son la misma
   // ("A-101" y "a-101" -> true). Solo convierte letras de la 'a' a la 'z', lo cual basta
   // porque Validador::validarAula solo acepta letras sin tildes, números y guion.
   bool mismaAula(std::string a, std::string b) const;

   // Método privado auxiliar (paso 39): convierte lo que escribió el usuario en el nombre de un vértice del
   // grafo. Cinco dígitos son un NRC ("12345" -> "NRC 12345") si ese vértice existe; si no, se toma como
   // cédula o aula, en mayúsculas ("a-101" -> "A-101"). Solo consulta el grafo recibido.
   std::string verticeDe(const Grafo* grafo, std::string texto) const;

   // Método privado auxiliar (paso 47): devuelve el número de una casilla del hash con al menos dos cifras
   // (3 -> "03", 12 -> "12"), para alinear los bloques de mostrarHashAsistencias.
   std::string numeroCasilla(int posicion) const;


};

#endif
