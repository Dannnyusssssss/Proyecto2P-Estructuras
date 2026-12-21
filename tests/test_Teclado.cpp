// Archivo: test_Teclado.cpp
// Pruebas de unidad de la clase Teclado (decisión 63). Solo se prueba revisarTecla, el método puro que decide
// si una tecla se acepta: las lecturas tecla por tecla son interactivas y se prueban a mano.

#include "doctest.h"
#include "Teclado.h"
#include <string>

// Atajos de esta prueba para no repetir el tipo de campo en cada línea
class AyudaTeclado
{
public:
   // Revisa una tecla en un campo de 'cantidad' dígitos que ya tiene 'texto' escrito
   static std::string digitos(int tecla, std::string texto, int cantidad)
   {
      return Teclado::revisarTecla(tecla, texto, Teclado::getCampoDigitos(), 0, cantidad);
   }

   // Revisa una tecla en un campo de opción entre minimo y maximo que ya tiene 'texto' escrito ("" o una tecla)
   static std::string opcion(int tecla, int minimo, int maximo, std::string texto = "")
   {
      return Teclado::revisarTecla(tecla, texto, Teclado::getCampoOpcion(), minimo, maximo);
   }

   // Revisa una tecla en una pregunta s/n que ya tiene 'texto' escrito ("" o una tecla)
   static std::string siNo(int tecla, std::string texto = "")
   {
      return Teclado::revisarTecla(tecla, texto, Teclado::getCampoSiNo(), 0, 0);
   }
};

// Verifica que los tres tipos de campo tengan códigos distintos (si dos coincidieran, revisarTecla los confundiría).
TEST_CASE("Teclado_getCampos_distintos")
{
   CHECK(Teclado::getCampoDigitos() != Teclado::getCampoOpcion());
   CHECK(Teclado::getCampoDigitos() != Teclado::getCampoSiNo());
   CHECK(Teclado::getCampoOpcion() != Teclado::getCampoSiNo());
}

// Verifica que en un campo de dígitos se acepten del 0 al 9 (límites incluidos), con el campo vacío o a medias.
TEST_CASE("Teclado_revisarTecla_digitosValidos")
{
   CHECK(AyudaTeclado::digitos('0', "", 10) == "");
   CHECK(AyudaTeclado::digitos('9', "", 10) == "");
   CHECK(AyudaTeclado::digitos('5', "17100", 10) == "");
   CHECK(AyudaTeclado::digitos('4', "1234", 5) == "");   // el quinto de un NRC: todavía cabe
}

// Verifica que letras, espacios, signos y teclas especiales se rechacen con «solo dígitos».
TEST_CASE("Teclado_revisarTecla_digitosLetrasYSignos")
{
   CHECK(AyudaTeclado::digitos('a', "", 10) == "solo dígitos");
   CHECK(AyudaTeclado::digitos('Z', "171", 10) == "solo dígitos");
   CHECK(AyudaTeclado::digitos(' ', "", 5) == "solo dígitos");
   CHECK(AyudaTeclado::digitos('-', "12", 5) == "solo dígitos");
   CHECK(AyudaTeclado::digitos('/', "", 5) == "solo dígitos");   // justo antes del '0' en la tabla ASCII
   CHECK(AyudaTeclado::digitos(':', "", 5) == "solo dígitos");   // justo después del '9'
   CHECK(AyudaTeclado::digitos(256 + 72, "", 5) == "solo dígitos");   // flecha arriba (tecla especial)
   CHECK(AyudaTeclado::digitos(0xC3, "", 5) == "solo dígitos");       // primer byte de una letra con tilde
}

// Verifica el límite de cantidad: con el campo lleno, otro dígito se rechaza y dice el máximo.
TEST_CASE("Teclado_revisarTecla_digitosLimite")
{
   CHECK(AyudaTeclado::digitos('7', "12345", 5) == "máximo 5 dígitos");
   CHECK(AyudaTeclado::digitos('0', "1710034065", 10) == "máximo 10 dígitos");
   // Lleno y con una letra: el motivo es que no es un dígito (es lo primero que se ve)
   CHECK(AyudaTeclado::digitos('x', "12345", 5) == "solo dígitos");
}

// Verifica Enter: solo confirma un número completo; si no, dice cuántos faltan (en singular si falta uno).
TEST_CASE("Teclado_revisarTecla_digitosEnter")
{
   CHECK(AyudaTeclado::digitos('\r', "12345", 5) == "");
   CHECK(AyudaTeclado::digitos('\r', "1710034065", 10) == "");
   CHECK(AyudaTeclado::digitos('\r', "1234", 5) == "falta 1 dígito");
   CHECK(AyudaTeclado::digitos('\r', "123", 5) == "faltan 2 dígitos");
   CHECK(AyudaTeclado::digitos('\r', "", 5) == "faltan 5 dígitos");      // NRC vacío: no se puede omitir
   CHECK(AyudaTeclado::digitos('\r', "", 10) == "faltan 10 dígitos");
}

// Verifica Retroceso: se acepta si hay algo escrito (incluso con el campo lleno) y se rechaza con el campo vacío.
TEST_CASE("Teclado_revisarTecla_digitosRetroceso")
{
   CHECK(AyudaTeclado::digitos('\b', "1", 10) == "");
   CHECK(AyudaTeclado::digitos('\b', "12345", 5) == "");
   CHECK(AyudaTeclado::digitos('\b', "", 10) == "nada que borrar");
}

// Verifica las opciones dentro del rango, con los dos límites incluidos.
TEST_CASE("Teclado_revisarTecla_opcionEnRango")
{
   CHECK(AyudaTeclado::opcion('0', 0, 5) == "");
   CHECK(AyudaTeclado::opcion('3', 0, 5) == "");
   CHECK(AyudaTeclado::opcion('5', 0, 5) == "");
   CHECK(AyudaTeclado::opcion('1', 1, 7) == "");
   CHECK(AyudaTeclado::opcion('7', 1, 7) == "");
}

// Verifica las opciones fuera de rango: el motivo dice entre qué números se puede elegir.
TEST_CASE("Teclado_revisarTecla_opcionFueraDeRango")
{
   CHECK(AyudaTeclado::opcion('6', 0, 5) == "opción entre 0 y 5");
   CHECK(AyudaTeclado::opcion('9', 0, 3) == "opción entre 0 y 3");
   CHECK(AyudaTeclado::opcion('0', 1, 7) == "opción entre 1 y 7");   // la franja 0 no existe
   CHECK(AyudaTeclado::opcion('8', 1, 7) == "opción entre 1 y 7");
}

// Verifica que en una opción vacía se rechacen las letras y las teclas especiales con el rango permitido.
TEST_CASE("Teclado_revisarTecla_opcionNoDigito")
{
   CHECK(AyudaTeclado::opcion('a', 0, 6) == "opción entre 0 y 6");
   CHECK(AyudaTeclado::opcion(' ', 0, 6) == "opción entre 0 y 6");
   CHECK(AyudaTeclado::opcion(256 + 80, 0, 6) == "opción entre 0 y 6");   // flecha abajo
}

// Verifica Enter en una opción: sin nada escrito pide elegir; con la opción escrita, la confirma.
TEST_CASE("Teclado_revisarTecla_opcionEnter")
{
   CHECK(AyudaTeclado::opcion('\r', 0, 5) == "elija una opción entre 0 y 5");
   CHECK(AyudaTeclado::opcion('\r', 1, 7) == "elija una opción entre 1 y 7");
   CHECK(AyudaTeclado::opcion('\r', 0, 5, "3") == "");
   CHECK(AyudaTeclado::opcion('\r', 1, 7, "7") == "");
}

// Verifica Retroceso en una opción: borra la opción escrita para cambiarla; sin nada escrito no hay qué borrar.
TEST_CASE("Teclado_revisarTecla_opcionRetroceso")
{
   CHECK(AyudaTeclado::opcion('\b', 0, 5, "2") == "");
   CHECK(AyudaTeclado::opcion('\b', 0, 5) == "nada que borrar");
}

// Verifica que con una opción ya escrita cualquier otra tecla (aunque sea válida) pida Enter o Retroceso.
TEST_CASE("Teclado_revisarTecla_opcionYaEscrita")
{
   CHECK(AyudaTeclado::opcion('4', 0, 5, "2") == "presione Enter o Retroceso");   // otra opción válida
   CHECK(AyudaTeclado::opcion('9', 0, 5, "2") == "presione Enter o Retroceso");   // fuera de rango
   CHECK(AyudaTeclado::opcion('a', 0, 5, "2") == "presione Enter o Retroceso");
}

// Verifica las respuestas s/n con el campo vacío: s, S, n y N se aceptan; cualquier otra tecla se rechaza con
// «solo s o n», y Enter pide elegir.
TEST_CASE("Teclado_revisarTecla_siNo")
{
   CHECK(AyudaTeclado::siNo('s') == "");
   CHECK(AyudaTeclado::siNo('S') == "");
   CHECK(AyudaTeclado::siNo('n') == "");
   CHECK(AyudaTeclado::siNo('N') == "");
   CHECK(AyudaTeclado::siNo('x') == "solo s o n");
   CHECK(AyudaTeclado::siNo('1') == "solo s o n");
   CHECK(AyudaTeclado::siNo(' ') == "solo s o n");
   CHECK(AyudaTeclado::siNo('\r') == "elija s o n");
}

// Verifica s/n con la respuesta ya escrita: Enter la confirma, Retroceso la borra y otra tecla pide una de las dos.
TEST_CASE("Teclado_revisarTecla_siNoYaEscrita")
{
   CHECK(AyudaTeclado::siNo('\r', "s") == "");
   CHECK(AyudaTeclado::siNo('\r', "N") == "");
   CHECK(AyudaTeclado::siNo('\b', "s") == "");
   CHECK(AyudaTeclado::siNo('n', "s") == "presione Enter o Retroceso");
   CHECK(AyudaTeclado::siNo('\b') == "nada que borrar");
}

// Verifica que revisarTecla no dependa de llamadas anteriores: la misma tecla con el mismo texto da siempre lo mismo.
TEST_CASE("Teclado_revisarTecla_sinEstado")
{
   std::string primera = AyudaTeclado::digitos('a', "12", 5);
   AyudaTeclado::digitos('3', "12", 5);
   AyudaTeclado::opcion('9', 0, 3);
   CHECK(AyudaTeclado::digitos('a', "12", 5) == primera);
}
