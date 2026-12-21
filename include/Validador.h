/***********************************************************************
 * Module:  Validador.h
 * Author:  gdann
 * Modified: martes, 3 de noviembre de 2026 9:47:10
 * Purpose: Declaration of the class Validador
 ***********************************************************************/

// Archivo: Validador.h
// Contiene la declaración de la clase Validador, que centraliza todas las
// validaciones de datos de entrada del sistema mediante expresiones regulares.

#if !defined(__Proyecto_Validador_h)
#define __Proyecto_Validador_h

#include <string>

// Clase Validador
// Responsable única de validar los textos que ingresa el usuario (cédula, nombre,
// hora, fecha, aula y opción de menú). Ninguna otra clase arma expresiones regulares.
// Solo tiene métodos static y ningún atributo: no guarda estado, se usa sin crear objetos.
class Validador
{
public:
   // Devuelve true si la cédula es ecuatoriana y real: 10 dígitos, provincia 01-24 o 30,
   // tercer dígito menor que 6 y dígito verificador correcto (módulo 10).
   // Devuelve false con cualquier otro texto, incluido el vacío.
   static bool validarCedula(std::string cedula);

   // Devuelve true si el nombre (o apellido) tiene solo letras, incluidas tildes, ñ y ü,
   // en una o más palabras separadas por un solo espacio, y si cada palabra parece real (decisión 65,
   // ver motivoNombre). Devuelve false si está vacío, solo tiene espacios, contiene números o símbolos, o
   // alguna palabra no cumple las reglas del idioma.
   static bool validarNombre(std::string nombre);

   // Agregado en el paso 43 (decisión 65): devuelve "" si el nombre es válido, o el motivo del rechazo para
   // mostrarlo al usuario. Primero revisa el formato (solo letras y un espacio entre palabras) y luego cada
   // palabra, en este orden: entre 2 y 20 letras; al menos una vocal (con o sin tilde, o ü); ninguna letra
   // repetida 3 veces seguidas; no más de 4 consonantes seguidas; ningún grupo de 1 a 3 letras repetido 3 veces
   // seguidas ("sasasa"). No usa listas de nombres: solo reglas del idioma. No distingue mayúsculas.
   // Ejemplo: motivoNombre("Juuuan") -> "«Juuuan» tiene una letra repetida 3 veces seguidas".
   static std::string motivoNombre(std::string nombre);

   // Agregado en el paso 43 (decisión 65): devuelve el nombre con la primera letra de cada palabra en mayúscula
   // y el resto en minúscula, también con tildes, ñ y ü ("mARÍA josé" -> "María José", "ñañez" -> "Ñañez").
   // Paso 44: "de", "del", "la", "las" y "los" quedan en minúscula salvo al inicio ("de la cruz" -> "De la Cruz").
   // Supone que el nombre ya pasó validarNombre; los espacios no cambian.
   static std::string normalizarNombre(std::string nombre);

   // Devuelve true si el texto es una hora "HH:MM" de 24 horas (00:00 a 23:59).
   // Devuelve false si falta el cero a la izquierda o la hora o los minutos están fuera de rango.
   static bool validarHora(std::string horaIngresada);

   // Devuelve true si el texto es una fecha "AAAA-MM-DD" con mes 01-12 y día válido para ese mes.
   // El 29 de febrero solo se acepta en años bisiestos.
   // Devuelve false con cualquier otro formato, fecha inexistente o texto vacío.
   static bool validarFecha(std::string fecha);

   // Devuelve true si el aula tiene el formato fijo del paso 42: una letra mayúscula, un guion y 3 dígitos
   // (ej. "A-101"). Devuelve false con cualquier otro texto, incluidas las minúsculas y el vacío.
   static bool validarAula(std::string aula);

   // Agregado en el hito 20 (decisión 59): devuelve true si el NRC (número de registro de la clase)
   // tiene exactamente 5 dígitos (ej. "12345"). Devuelve false con 4 o 6 dígitos, letras, espacios o vacío.
   static bool validarNRC(std::string nrc);

   // Agregado en la decisión 37 (en SistemaAsistencia); movido aquí antes del paso 40: devuelve una copia
   // del aula con las letras de la 'a' a la 'z' pasadas a mayúscula ("lab3" -> "LAB3"). Números y guiones no
   // cambian. Las aulas se guardan y se muestran así (A-101, nunca a-101): SistemaAsistencia::agregarFranja
   // normaliza el aula de cada franja que acepta y el menú la normaliza apenas se escribe. Conversión manual,
   // sin <cctype> (regla 8). Basta con la 'a' a la 'z' porque validarAula solo acepta letras sin tildes.
   static std::string enMayusculas(std::string aula);

   // Devuelve true si la opción es un número de uno o dos dígitos, sin signo.
   // Que el número exista en el menú lo comprueba el Menu, no esta clase.
   static bool validarOpcionMenu(std::string opcion);

   // Agregado en la ampliación (decisión 51): devuelve true si la respuesta a una pregunta de sí o no
   // es una sola letra "s" o "n", en minúscula o mayúscula.
   static bool validarSiNo(std::string respuesta);

   // Devuelve true si la fecha "AAAA-MM-DD" es válida y cae en sábado o domingo.
   // Si la fecha no pasa validarFecha, devuelve false: quien llama debe validarla antes.
   // Se usa para impedir el registro de asistencia en fines de semana.
   static bool esFinDeSemana(std::string fecha);

   // Agregado en la ampliación (decisiones 42 y 56): devuelve true si la línea tiene el formato de
   // registros.txt: "0001 | TIPO | campo=valor | ...", con TIPO NUEVO PROFESOR, ASIGNAR CLASE, MARCAR ENTRADA o
   // MARCAR SALIDA (formato nuevo; ASIGNAR CLASE puede terminar en "| nrc=12345") o PROFESOR, FRANJA, ENTRADA o SALIDA (formato anterior), y sus campos en orden. El número tiene de 4 a 6 dígitos. Cada valor se revisa con el validador que le corresponde.
   // Devuelve false con cualquier otro formato, un tipo desconocido, un dato inválido o una línea vacía.
   static bool validarLineaRegistro(std::string linea);

protected:
private:
   // Agregado en el paso 43: revisa una sola palabra, ya en minúsculas, con las 5 reglas de la decisión 65.
   // Devuelve "" si la cumple, o el motivo sin la palabra ("tiene menos de 2 letras", "no tiene vocales"...).
   static std::string motivoPalabra(std::string palabra);

   // Agregado en el paso 43: devuelve una copia del texto con las letras pasadas a mayúscula (true) o a minúscula
   // (false): de la A a la Z y también Á, É, Í, Ó, Ú, Ñ y Ü (2 bytes en UTF-8). Lo demás no cambia.
   static std::string convertirLetras(std::string texto, bool aMayusculas);

};

#endif
