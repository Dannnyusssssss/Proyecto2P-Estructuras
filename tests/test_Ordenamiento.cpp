// Archivo: test_Ordenamiento.cpp
// Pruebas de unidad de la clase Ordenamiento (Shellsort de asistencias, decisión 61).

#include "doctest.h"
#include "Ordenamiento.h"
#include "Asistencia.h"
#include "Hora.h"
#include <string>

// Clase auxiliar de prueba: crea asistencias y revisa el orden de un arreglo.
class AyudaOrden
{
public:
   // Crea la asistencia de esa cédula, fecha y franja "HH:MM" (la asistencia guarda su propia copia de la hora).
   static Asistencia* crear(std::string cedula, std::string fecha, std::string inicio)
   {
      Hora* hora = new Hora(inicio);
      Asistencia* asistencia = new Asistencia(cedula, fecha, hora);
      delete hora;
      return asistencia;
   }

   // Devuelve las claves del arreglo unidas con " | ", para comparar el orden de una sola vez.
   static std::string claves(Asistencia** arreglo, int n)
   {
      std::string texto;
      for (int i = 0; i < n; i++)
      {
         if (i > 0)
         {
            texto += " | ";
         }
         texto += (*(arreglo + i))->getClave();
      }
      return texto;
   }

   // Libera las asistencias y el arreglo. En el programa esto no lo hace Ordenamiento: aquí la prueba es la
   // dueña de todo lo que creó.
   static void liberar(Asistencia** arreglo, int n)
   {
      for (int i = 0; i < n; i++)
      {
         delete *(arreglo + i);
      }
      delete[] arreglo;
   }
};

// Verifica que con un arreglo vacío (y con uno nulo) no haga nada ni compare.
TEST_CASE("Ordenamiento_shellsort_vacio")
{
   Asistencia** arreglo = new Asistencia*[1];
   CHECK(Ordenamiento::shellsort(arreglo, 0) == 0);
   CHECK(Ordenamiento::shellsort(nullptr, 5) == 0);
   delete[] arreglo;
}

// Verifica que un arreglo de un elemento quede igual y sin comparaciones.
TEST_CASE("Ordenamiento_shellsort_unElemento")
{
   Asistencia** arreglo = new Asistencia*[1];
   *(arreglo + 0) = AyudaOrden::crear("1710034065", "2026-11-10", "07:00");
   Asistencia* original = *(arreglo + 0);
   CHECK(Ordenamiento::shellsort(arreglo, 1) == 0);
   CHECK(*(arreglo + 0) == original);
   AyudaOrden::liberar(arreglo, 1);
}

// Verifica que un arreglo ya ordenado no cambie y que, en cada salto, cada elemento se compare una sola vez
// (5 elementos: salto 2 -> 3 comparaciones, salto 1 -> 4; en total 7).
TEST_CASE("Ordenamiento_shellsort_yaOrdenado")
{
   Asistencia** arreglo = new Asistencia*[5];
   *(arreglo + 0) = AyudaOrden::crear("1710034065", "2026-11-09", "07:00");
   *(arreglo + 1) = AyudaOrden::crear("1710034065", "2026-11-09", "09:00");
   *(arreglo + 2) = AyudaOrden::crear("1710034065", "2026-11-10", "07:00");
   *(arreglo + 3) = AyudaOrden::crear("1710034065", "2026-11-11", "07:00");
   *(arreglo + 4) = AyudaOrden::crear("1710034065", "2026-12-01", "19:00");
   std::string antes = AyudaOrden::claves(arreglo, 5);
   CHECK(Ordenamiento::shellsort(arreglo, 5) == 7);
   CHECK(AyudaOrden::claves(arreglo, 5) == antes);
   AyudaOrden::liberar(arreglo, 5);
}

// Verifica un arreglo al revés: queda de la fecha más antigua a la más nueva, incluido el cambio de mes y de año
// (2026-12-31 antes que 2027-01-04).
TEST_CASE("Ordenamiento_shellsort_alReves")
{
   Asistencia** arreglo = new Asistencia*[6];
   *(arreglo + 0) = AyudaOrden::crear("1710034065", "2027-01-04", "07:00");
   *(arreglo + 1) = AyudaOrden::crear("1710034065", "2026-12-31", "07:00");
   *(arreglo + 2) = AyudaOrden::crear("1710034065", "2026-12-01", "07:00");
   *(arreglo + 3) = AyudaOrden::crear("1710034065", "2026-11-30", "07:00");
   *(arreglo + 4) = AyudaOrden::crear("1710034065", "2026-11-10", "07:00");
   *(arreglo + 5) = AyudaOrden::crear("1710034065", "2026-11-09", "07:00");
   Ordenamiento::shellsort(arreglo, 6);
   CHECK(AyudaOrden::claves(arreglo, 6) ==
         "1710034065-2026-11-09-07:00 | 1710034065-2026-11-10-07:00 | 1710034065-2026-11-30-07:00 | "
         "1710034065-2026-12-01-07:00 | 1710034065-2026-12-31-07:00 | 1710034065-2027-01-04-07:00");
   AyudaOrden::liberar(arreglo, 6);
}

// Verifica fechas iguales con distinta hora: dentro del mismo día manda la hora de inicio de la franja
// (07:00, 09:00, 19:00), aunque lleguen desordenadas y mezcladas con otro día.
TEST_CASE("Ordenamiento_shellsort_mismaFechaDistintaHora")
{
   Asistencia** arreglo = new Asistencia*[5];
   *(arreglo + 0) = AyudaOrden::crear("1710034065", "2026-11-10", "19:00");
   *(arreglo + 1) = AyudaOrden::crear("1710034065", "2026-11-09", "11:00");
   *(arreglo + 2) = AyudaOrden::crear("1710034065", "2026-11-10", "07:00");
   *(arreglo + 3) = AyudaOrden::crear("1710034065", "2026-11-10", "09:00");
   *(arreglo + 4) = AyudaOrden::crear("1710034065", "2026-11-09", "07:00");
   Ordenamiento::shellsort(arreglo, 5);
   CHECK(AyudaOrden::claves(arreglo, 5) ==
         "1710034065-2026-11-09-07:00 | 1710034065-2026-11-09-11:00 | 1710034065-2026-11-10-07:00 | "
         "1710034065-2026-11-10-09:00 | 1710034065-2026-11-10-19:00");
   AyudaOrden::liberar(arreglo, 5);
}

// Verifica que el ordenamiento solo mueva punteros: después de ordenar siguen estando los mismos objetos
// (ninguno se copió ni se perdió). Con 8 elementos se usan los saltos 4, 2 y 1.
TEST_CASE("Ordenamiento_shellsort_mismosObjetos")
{
   Asistencia** arreglo = new Asistencia*[8];
   Asistencia** originales = new Asistencia*[8];
   std::string horas[8] = {"19:00", "07:00", "17:00", "09:00", "15:00", "11:00", "13:00", "07:00"};
   for (int i = 0; i < 8; i++)
   {
      // La última repite 07:00 pero en otra fecha, para tener un empate de hora
      *(arreglo + i) = AyudaOrden::crear("1710034065", (i == 7) ? "2026-11-09" : "2026-11-10", *(horas + i));
      *(originales + i) = *(arreglo + i);
   }
   Ordenamiento::shellsort(arreglo, 8);
   bool ordenado = true;
   for (int i = 0; i + 1 < 8; i++)
   {
      ordenado = ordenado && !Ordenamiento::vaAntes(*(arreglo + i + 1), *(arreglo + i));
   }
   CHECK(ordenado);
   bool mismos = true;   // cada original aparece exactamente una vez en el arreglo ordenado
   for (int i = 0; i < 8; i++)
   {
      int veces = 0;
      for (int j = 0; j < 8; j++)
      {
         if (*(arreglo + j) == *(originales + i))
         {
            veces++;
         }
      }
      mismos = mismos && veces == 1;
   }
   CHECK(mismos);
   CHECK((*(arreglo + 0))->getFecha() == "2026-11-09");
   delete[] originales;
   AyudaOrden::liberar(arreglo, 8);
}

// Verifica vaAntes: por fecha, luego por hora y, con las dos iguales, por cédula; nunca es true en los dos
// sentidos y es false con una asistencia igual.
TEST_CASE("Ordenamiento_vaAntes_criterios")
{
   Asistencia* lunes = AyudaOrden::crear("1710034065", "2026-11-09", "19:00");
   Asistencia* martes = AyudaOrden::crear("0926687856", "2026-11-10", "07:00");
   Asistencia* martesTarde = AyudaOrden::crear("0926687856", "2026-11-10", "09:00");
   Asistencia* otroProfesor = AyudaOrden::crear("1710034065", "2026-11-10", "07:00");
   CHECK(Ordenamiento::vaAntes(lunes, martes));              // fecha manda aunque la hora sea mayor
   CHECK_FALSE(Ordenamiento::vaAntes(martes, lunes));
   CHECK(Ordenamiento::vaAntes(martes, martesTarde));        // misma fecha: la hora
   CHECK(Ordenamiento::vaAntes(martes, otroProfesor));       // misma fecha y hora: la cédula menor
   CHECK_FALSE(Ordenamiento::vaAntes(otroProfesor, martes));
   CHECK_FALSE(Ordenamiento::vaAntes(martes, martes));       // igual: no va antes de sí misma
   delete lunes;
   delete martes;
   delete martesTarde;
   delete otroProfesor;
}
