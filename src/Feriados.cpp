// Archivo: Feriados.cpp
// Contiene la implementación de la clase Feriados (hito 20, decisión 57): feriados nacionales de Ecuador
// calculados con aritmética, sin <ctime>. Para saber si una fecha existe usa Validador::validarFecha.

#include "Feriados.h"
#include "Validador.h"
#include <sstream>   // para armar fechas "AAAA-MM-DD"
#include <iomanip>   // para los ceros a la izquierda de la fecha

// Algoritmo gregoriano anónimo de cómputo de Pascua (Meeus/Jones/Butcher). La Pascua es el primer domingo
// después de la primera luna llena que cae en el equinoccio de primavera (21 de marzo) o después de él.
// Todo son divisiones enteras (/) y restos (%), sin tablas ni <ctime>.
std::string Feriados::fechaPascua(int anio)
{
   // El calendario gregoriano empezó en 1582 y el formato admite años de 4 dígitos
   if (anio < 1583 || anio > 9999)
   {
      return "";
   }

   // Paso 1 - Lugar del año en el ciclo lunar de 19 años (ciclo de Metón): cada 19 años las fases de la
   // luna vuelven a caer en las mismas fechas
   int a = anio % 19;

   // Paso 2 - Siglo (b) y año dentro del siglo (c)
   int b = anio / 100;
   int c = anio % 100;

   // Paso 3 - Corrección por los años de siglo que no son bisiestos: d cuenta los bisiestos de siglo
   // (múltiplos de 400) y e los años de siglo restantes
   int d = b / 4;
   int e = b % 4;

   // Paso 4 - Corrección lunar: la luna se adelanta 8 días cada 2500 años respecto del calendario
   int f = (b + 8) / 25;
   int g = (b - f + 1) / 3;

   // Paso 5 - h: días desde el 21 de marzo hasta la luna llena pascual (la "epacta"), de 0 a 29
   int h = (19 * a + b - d - g + 15) % 30;

   // Paso 6 - l: días desde la luna llena hasta el domingo siguiente, usando los años bisiestos
   // del siglo (i y k) para saber en qué día de la semana cae
   int i = c / 4;
   int k = c % 4;
   int l = (32 + 2 * e + 2 * i - h - k) % 7;

   // Paso 7 - m corrige los pocos casos en que la luna llena calculada caería un día tarde
   int m = (a + 11 * h + 22 * l) / 451;

   // Paso 8 - Mes (3 = marzo, 4 = abril) y día: se cuentan los días desde el 22 de marzo
   int total = h + l - 7 * m + 114;
   int mes = total / 31;
   int dia = total % 31 + 1;

   // Paso 9 - Texto "AAAA-MM-DD" con ceros a la izquierda
   std::ostringstream texto;
   texto << std::setw(4) << std::setfill('0') << anio << "-" << std::setw(2) << mes << "-" << std::setw(2) << dia;
   return texto.str();
}

// Retrocede un día a la vez: es simple y los feriados móviles están a lo sumo a 48 días de la Pascua.
std::string Feriados::restarDias(std::string fecha, int dias)
{
   // validarFecha garantizó el formato AAAA-MM-DD: las posiciones son fijas
   int anio = std::stoi(fecha.substr(0, 4));
   int mes = std::stoi(fecha.substr(5, 2));
   int dia = std::stoi(fecha.substr(8, 2));

   // Días de cada mes en un año común (arreglo simple de C++, no std::array); febrero se corrige abajo
   int diasDelMes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

   for (int n = 0; n < dias; n++)
   {
      dia--;
      if (dia == 0)
      {
         // Se pasó al mes anterior (y al año anterior si era enero)
         mes--;
         if (mes == 0)
         {
            mes = 12;
            anio--;
         }
         // El nuevo día es el último de ese mes, con *(arreglo + i) (regla 18)
         dia = *(diasDelMes + mes - 1);
         // Febrero tiene 29 días en los años bisiestos (misma regla que Validador::validarFecha)
         bool bisiesto = (anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0);
         if (mes == 2 && bisiesto)
         {
            dia = 29;
         }
      }
   }

   std::ostringstream texto;
   texto << std::setw(4) << std::setfill('0') << anio << "-" << std::setw(2) << mes << "-" << std::setw(2) << dia;
   return texto.str();
}

// Primero los feriados fijos (comparando mes y día) y después los que dependen de la Pascua.
std::string Feriados::nombreFeriado(std::string fecha)
{
   // Una fecha que no existe no puede ser feriado
   if (!Validador::validarFecha(fecha))
   {
      return "";
   }

   // Feriados de fecha fija. Fuente: artículo 65 del Código del Trabajo de Ecuador, que fija como días de
   // descanso obligatorio el 1 de enero, el 1 y el 24 de mayo, el 10 de agosto, el 9 de octubre, el 2 y
   // el 3 de noviembre y el 25 de diciembre. Se usa la fecha de ley, sin traslados. El 6 de diciembre
   // (Fundación de Quito) es un feriado local, no nacional, y por eso no está.
   std::string mesDia = fecha.substr(5, 5);   // "MM-DD"
   if (mesDia == "01-01") return "Año Nuevo";
   if (mesDia == "05-01") return "Día del Trabajo";
   if (mesDia == "05-24") return "Batalla de Pichincha";
   if (mesDia == "08-10") return "Primer Grito de Independencia";
   if (mesDia == "10-09") return "Independencia de Guayaquil";
   if (mesDia == "11-02") return "Día de los Difuntos";
   if (mesDia == "11-03") return "Independencia de Cuenca";
   if (mesDia == "12-25") return "Navidad";

   // Feriados móviles: se cuentan hacia atrás desde el domingo de Pascua de ese año
   std::string pascua = fechaPascua(std::stoi(fecha.substr(0, 4)));
   if (pascua.empty())
   {
      return "";   // año fuera del calendario gregoriano: solo cuentan los fijos
   }
   // Viernes Santo: 2 días antes de Pascua
   if (fecha == restarDias(pascua, 2))
   {
      return "Viernes Santo";
   }
   // Carnaval: lunes (48 días antes) y martes (47 días antes), antes del Miércoles de Ceniza
   if (fecha == restarDias(pascua, 48) || fecha == restarDias(pascua, 47))
   {
      return "Carnaval";
   }
   return "";
}

// Es feriado si tiene nombre de feriado.
bool Feriados::esFeriado(std::string fecha)
{
   return !nombreFeriado(fecha).empty();
}
