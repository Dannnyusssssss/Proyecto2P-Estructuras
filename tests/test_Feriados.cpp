// Archivo: test_Feriados.cpp
// Pruebas de unidad de la clase Feriados (hito 20, decisión 57): Pascua, los 8 feriados fijos, Viernes Santo,
// Carnaval, fechas que no son feriado y fechas inválidas.

#include "doctest.h"
#include "Feriados.h"
#include <string>

// Verifica el domingo de Pascua de los años pedidos (comprobados contra el calendario) y dos más:
// 2000 (año de siglo bisiesto) y 2019 (Pascua tardía, 21 de abril).
TEST_CASE("Feriados_fechaPascua_anosConocidos")
{
   CHECK(Feriados::fechaPascua(2024) == "2024-03-31");
   CHECK(Feriados::fechaPascua(2025) == "2025-04-20");
   CHECK(Feriados::fechaPascua(2026) == "2026-04-05");
   CHECK(Feriados::fechaPascua(2027) == "2027-03-28");
   CHECK(Feriados::fechaPascua(2000) == "2000-04-23");
   CHECK(Feriados::fechaPascua(2019) == "2019-04-21");
}

// Verifica los límites del calendario gregoriano: 1583 y 9999 se calculan; 1582, 0 y 10000 devuelven "".
// La Pascua siempre cae entre el 22 de marzo y el 25 de abril.
TEST_CASE("Feriados_fechaPascua_limites")
{
   CHECK(Feriados::fechaPascua(1582) == "");
   CHECK(Feriados::fechaPascua(0) == "");
   CHECK(Feriados::fechaPascua(10000) == "");
   CHECK(Feriados::fechaPascua(1583) == "1583-04-10");
   CHECK_FALSE(Feriados::fechaPascua(9999).empty());
   bool dentroDelRango = true;
   for (int anio = 1900; anio <= 2100; anio++)
   {
      std::string mesDia = Feriados::fechaPascua(anio).substr(5, 5);
      dentroDelRango = dentroDelRango && mesDia >= "03-22" && mesDia <= "04-25";
   }
   CHECK(dentroDelRango);
}

// Verifica los 8 feriados fijos del art. 65 del Código del Trabajo, con su nombre, en dos años distintos
// (no dependen del año).
TEST_CASE("Feriados_esFeriado_ochoFijos")
{
   CHECK(Feriados::nombreFeriado("2026-01-01") == "Año Nuevo");
   CHECK(Feriados::nombreFeriado("2026-05-01") == "Día del Trabajo");
   CHECK(Feriados::nombreFeriado("2026-05-24") == "Batalla de Pichincha");
   CHECK(Feriados::nombreFeriado("2026-08-10") == "Primer Grito de Independencia");
   CHECK(Feriados::nombreFeriado("2026-10-09") == "Independencia de Guayaquil");
   CHECK(Feriados::nombreFeriado("2026-11-02") == "Día de los Difuntos");
   CHECK(Feriados::nombreFeriado("2026-11-03") == "Independencia de Cuenca");
   CHECK(Feriados::nombreFeriado("2026-12-25") == "Navidad");
   CHECK(Feriados::esFeriado("2027-01-01"));
   CHECK(Feriados::esFeriado("2027-05-24"));
   CHECK(Feriados::esFeriado("2027-11-03"));
   CHECK(Feriados::esFeriado("2027-12-25"));
}

// Verifica Viernes Santo (2 días antes de Pascua) y que el jueves y el sábado de esa semana no lo sean.
TEST_CASE("Feriados_esFeriado_viernesSanto")
{
   CHECK(Feriados::nombreFeriado("2026-04-03") == "Viernes Santo");
   CHECK(Feriados::esFeriado("2027-03-26"));   // Pascua 2027-03-28
   CHECK_FALSE(Feriados::esFeriado("2026-04-02"));
   CHECK_FALSE(Feriados::esFeriado("2026-04-05"));   // el domingo de Pascua no es feriado de ley
}

// Verifica Carnaval (lunes 48 y martes 47 días antes de Pascua). En 2027 la cuenta cruza de marzo a febrero;
// en 2024 (bisiesto) pasa por el 29 de febrero. El Miércoles de Ceniza y el domingo anterior no son feriado.
TEST_CASE("Feriados_esFeriado_carnaval")
{
   CHECK(Feriados::nombreFeriado("2026-02-16") == "Carnaval");
   CHECK(Feriados::nombreFeriado("2026-02-17") == "Carnaval");
   CHECK(Feriados::esFeriado("2027-02-08"));
   CHECK(Feriados::esFeriado("2027-02-09"));
   CHECK(Feriados::esFeriado("2024-02-12"));
   CHECK(Feriados::esFeriado("2024-02-13"));
   CHECK_FALSE(Feriados::esFeriado("2026-02-18"));   // Miércoles de Ceniza
   CHECK_FALSE(Feriados::esFeriado("2026-02-15"));   // domingo anterior
}

// Verifica fechas que no son feriado: el 6 de diciembre (feriado local de Quito, no nacional), un día común,
// el día anterior y el siguiente a un feriado fijo, y la fecha de traslado que no se aplica.
TEST_CASE("Feriados_esFeriado_noFeriados")
{
   CHECK_FALSE(Feriados::esFeriado("2026-12-06"));
   CHECK(Feriados::nombreFeriado("2026-12-06") == "");
   CHECK_FALSE(Feriados::esFeriado("2026-11-10"));
   CHECK_FALSE(Feriados::esFeriado("2026-12-24"));
   CHECK_FALSE(Feriados::esFeriado("2026-12-26"));
   CHECK_FALSE(Feriados::esFeriado("2026-11-04"));
}

// Verifica que las fechas inválidas no sean feriado ni tengan nombre: mes 13, otro formato, vacía, día que no
// existe y el 29 de febrero de un año no bisiesto.
TEST_CASE("Feriados_esFeriado_fechasInvalidas")
{
   CHECK_FALSE(Feriados::esFeriado("2026-13-01"));
   CHECK_FALSE(Feriados::esFeriado("25-12-2026"));
   CHECK_FALSE(Feriados::esFeriado(""));
   CHECK_FALSE(Feriados::esFeriado("2026-02-30"));
   CHECK_FALSE(Feriados::esFeriado("2026-02-29"));
   CHECK(Feriados::nombreFeriado("2026-13-01") == "");
   CHECK(Feriados::nombreFeriado("") == "");
}
