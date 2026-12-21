// Archivo: Ordenamiento.cpp
// Contiene la implementación de la clase Ordenamiento (Shellsort de asistencias, decisión 61).

#include "Ordenamiento.h"
#include "Asistencia.h"
#include "Hora.h"

// Shellsort con la secuencia de saltos original de Shell: la mitad del anterior hasta llegar a 1.
int Ordenamiento::shellsort(Asistencia** arreglo, int n)
{
   int comparaciones = 0;
   if (arreglo == nullptr || n < 2)
   {
      return comparaciones;   // vacío o de un elemento: ya está ordenado
   }

   // Cada vuelta usa un salto más pequeño; la última, con salto 1, deja todo en orden
   for (int salto = n / 2; salto > 0; salto = salto / 2)
   {
      // Inserción por saltos: cada elemento se compara con los que están salto posiciones antes que él
      for (int i = salto; i < n; i++)
      {
         Asistencia* actual = *(arreglo + i);   // el que se va a ubicar (solo se mueve el puntero)
         int j = i;
         // Mientras el de salto posiciones atrás deba ir después de actual, se corre hacia adelante
         while (j >= salto)
         {
            comparaciones++;
            if (!vaAntes(actual, *(arreglo + j - salto)))
            {
               break;   // ya está en su lugar respecto de ese grupo
            }
            *(arreglo + j) = *(arreglo + j - salto);   // el mayor avanza salto posiciones
            j = j - salto;
         }
         *(arreglo + j) = actual;   // hueco que quedó libre: ahí va actual
      }
   }
   return comparaciones;
}

// Fecha, luego hora de inicio de la franja y por último cédula.
bool Ordenamiento::vaAntes(const Asistencia* a, const Asistencia* b)
{
   // 1. Fecha: con el formato AAAA-MM-DD el texto menor es la fecha más antigua ("2026-11-09" < "2026-11-10")
   if (a->getFecha() != b->getFecha())
   {
      return a->getFecha() < b->getFecha();
   }

   // 2. Hora de inicio de la franja, en minutos desde medianoche; sin hora cuenta como -1 (va primero)
   int minutosA = (a->getHoraInicioFranja() != nullptr) ? a->getHoraInicioFranja()->getTotalMinutos() : -1;
   int minutosB = (b->getHoraInicioFranja() != nullptr) ? b->getHoraInicioFranja()->getTotalMinutos() : -1;
   if (minutosA != minutosB)
   {
      return minutosA < minutosB;
   }

   // 3. Misma fecha y franja: dos profesores distintos; la cédula menor va primero
   return a->getCedulaProfesor() < b->getCedulaProfesor();
}
