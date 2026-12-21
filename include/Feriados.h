// Archivo: Feriados.h
// Contiene la declaración de la clase Feriados, que calcula los feriados nacionales de Ecuador
// (hito 20, decisión 57).

#if !defined(__Proyecto_Feriados_h)
#define __Proyecto_Feriados_h

#include <string>

// Clase Feriados
// Responsabilidad: saber qué fechas son feriado nacional de Ecuador en su fecha de ley. Los 8 feriados fijos
// salen del art. 65 del Código del Trabajo; Carnaval y Viernes Santo se calculan desde la Pascua de cada año.
// No valida formatos (eso es de Validador, al que llama para saber si una fecha existe) ni guarda datos:
// solo tiene métodos static, sin atributos, igual que Validador.
class Feriados
{
public:
   // Devuelve la fecha del domingo de Pascua de ese año como "AAAA-MM-DD", calculada con el algoritmo
   // gregoriano de cómputo de Pascua. Devuelve "" si el año está fuera de 1583 a 9999 (antes de 1583 no
   // regía el calendario gregoriano y después de 9999 el año no cabe en el formato).
   static std::string fechaPascua(int anio);

   // Devuelve true si la fecha "AAAA-MM-DD" es un feriado nacional de Ecuador en su fecha de ley:
   // uno de los 8 fijos, Carnaval (lunes y martes) o Viernes Santo. Fecha inválida → false.
   static bool esFeriado(std::string fecha);

   // Devuelve el nombre del feriado nacional de esa fecha (por ejemplo "Navidad" o "Carnaval"), o "" si no
   // es feriado o si la fecha es inválida.
   static std::string nombreFeriado(std::string fecha);

private:
   // Devuelve la fecha "AAAA-MM-DD" que queda dias días antes de fecha (que debe ser válida),
   // pasando de mes y de año cuando hace falta y contando los años bisiestos.
   // Con dias menor o igual que 0 devuelve la misma fecha.
   static std::string restarDias(std::string fecha, int dias);
};

#endif
