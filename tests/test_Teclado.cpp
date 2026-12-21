// Archivo: test_Teclado.cpp
// Pruebas de unidad de la clase Teclado (decisión 63). Se prueban los métodos puros: revisarTecla, que decide
// si una tecla se acepta, y aplicarTecla, que dice cómo queda el campo (paso 42). Las lecturas tecla por tecla
// son interactivas y se prueban a mano.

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

   // Revisa una tecla en un campo de aula (A-101) que ya tiene 'texto' escrito
   static std::string aula(int tecla, std::string texto)
   {
      return Teclado::revisarTecla(tecla, texto, Teclado::getCampoAula(), 0, 0);
   }

   // Revisa una tecla en un campo de vértice del grafo que ya tiene 'texto' escrito
   static std::string vertice(int tecla, std::string texto)
   {
      return Teclado::revisarTecla(tecla, texto, Teclado::getCampoVertice(), 0, 0);
   }

   // Cómo queda un campo de vértice después de una tecla aceptada
   static std::string aplicarVertice(int tecla, std::string texto)
   {
      return Teclado::aplicarTecla(tecla, texto, Teclado::getCampoVertice());
   }

   // Cómo queda un campo de aula después de una tecla aceptada
   static std::string aplicarAula(int tecla, std::string texto)
   {
      return Teclado::aplicarTecla(tecla, texto, Teclado::getCampoAula());
   }
};

// Verifica que los cuatro tipos de campo tengan códigos distintos (si dos coincidieran, revisarTecla los confundiría).
TEST_CASE("Teclado_getCampos_distintos")
{
   CHECK(Teclado::getCampoDigitos() != Teclado::getCampoOpcion());
   CHECK(Teclado::getCampoDigitos() != Teclado::getCampoSiNo());
   CHECK(Teclado::getCampoOpcion() != Teclado::getCampoSiNo());
   CHECK(Teclado::getCampoAula() != Teclado::getCampoDigitos());
   CHECK(Teclado::getCampoAula() != Teclado::getCampoOpcion());
   CHECK(Teclado::getCampoAula() != Teclado::getCampoSiNo());
   CHECK(Teclado::getCampoVertice() != Teclado::getCampoDigitos());
   CHECK(Teclado::getCampoVertice() != Teclado::getCampoOpcion());
   CHECK(Teclado::getCampoVertice() != Teclado::getCampoSiNo());
   CHECK(Teclado::getCampoVertice() != Teclado::getCampoAula());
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

// ---------------------------------------------------------------------
// Aula con formato fijo A-101 (paso 42)
// ---------------------------------------------------------------------

// Verifica la primera tecla: solo una letra (mayúscula o minúscula, límites A, Z, a y z); dígitos, guion,
// signos, la ñ y las teclas especiales se rechazan con «primero una letra».
TEST_CASE("Teclado_revisarTecla_aulaPrimeraTecla")
{
   CHECK(AyudaTeclado::aula('A', "") == "");
   CHECK(AyudaTeclado::aula('Z', "") == "");
   CHECK(AyudaTeclado::aula('a', "") == "");
   CHECK(AyudaTeclado::aula('z', "") == "");
   CHECK(AyudaTeclado::aula('1', "") == "primero una letra");
   CHECK(AyudaTeclado::aula('-', "") == "primero una letra");
   CHECK(AyudaTeclado::aula('@', "") == "primero una letra");   // justo antes de la 'A' en la tabla ASCII
   CHECK(AyudaTeclado::aula('[', "") == "primero una letra");   // justo después de la 'Z'
   CHECK(AyudaTeclado::aula(0xC3, "") == "primero una letra");  // primer byte de la ñ o de una letra con tilde
   CHECK(AyudaTeclado::aula(256 + 72, "") == "primero una letra");   // flecha arriba
}

// Verifica las teclas después de la letra: el guion y los dígitos se aceptan; otra letra, no.
TEST_CASE("Teclado_revisarTecla_aulaDespuesDeLaLetra")
{
   CHECK(AyudaTeclado::aula('-', "A") == "");
   CHECK(AyudaTeclado::aula('1', "A") == "");
   CHECK(AyudaTeclado::aula('B', "A") == "solo dígitos");
   CHECK(AyudaTeclado::aula('-', "A-") == "solo dígitos");   // un segundo guion no
   CHECK(AyudaTeclado::aula('0', "A-") == "");
}

// Verifica el límite de 3 dígitos: el tercero se acepta y el cuarto se rechaza.
TEST_CASE("Teclado_revisarTecla_aulaLimite")
{
   CHECK(AyudaTeclado::aula('1', "A-10") == "");
   CHECK(AyudaTeclado::aula('1', "A-101") == "máximo 3 dígitos");
   CHECK(AyudaTeclado::aula('x', "A-10") == "solo dígitos");
}

// Verifica que Enter solo confirme el aula completa y diga qué falta en cada caso.
TEST_CASE("Teclado_revisarTecla_aulaEnter")
{
   CHECK(AyudaTeclado::aula('\r', "") == "escriba el aula (ej. A-101)");
   CHECK(AyudaTeclado::aula('\r', "A") == "faltan 3 dígitos");
   CHECK(AyudaTeclado::aula('\r', "A-") == "faltan 3 dígitos");
   CHECK(AyudaTeclado::aula('\r', "A-1") == "faltan 2 dígitos");
   CHECK(AyudaTeclado::aula('\r', "A-10") == "falta 1 dígito");
   CHECK(AyudaTeclado::aula('\r', "A-101") == "");
}

// Verifica Retroceso en el aula: se acepta si hay algo escrito.
TEST_CASE("Teclado_revisarTecla_aulaRetroceso")
{
   CHECK(AyudaTeclado::aula('\b', "") == "nada que borrar");
   CHECK(AyudaTeclado::aula('\b', "A") == "");
   CHECK(AyudaTeclado::aula('\b', "A-101") == "");
}

// Verifica cómo se escribe el aula: la letra pasa a mayúscula y el guion se escribe solo con el primer dígito
// (o queda si se escribió a mano); los demás dígitos se agregan al final.
TEST_CASE("Teclado_aplicarTecla_aulaEscribir")
{
   CHECK(AyudaTeclado::aplicarAula('a', "") == "A");
   CHECK(AyudaTeclado::aplicarAula('B', "") == "B");
   CHECK(AyudaTeclado::aplicarAula('1', "A") == "A-1");
   CHECK(AyudaTeclado::aplicarAula('-', "A") == "A-");
   CHECK(AyudaTeclado::aplicarAula('1', "A-") == "A-1");
   CHECK(AyudaTeclado::aplicarAula('0', "A-1") == "A-10");
   CHECK(AyudaTeclado::aplicarAula('1', "A-10") == "A-101");
   CHECK(AyudaTeclado::aplicarAula('\r', "A-101") == "A-101");   // Enter no cambia nada
}

// Verifica Retroceso en el aula: borra el último carácter, y al borrar el primer dígito también quita el guion.
TEST_CASE("Teclado_aplicarTecla_aulaBorrar")
{
   CHECK(AyudaTeclado::aplicarAula('\b', "A-101") == "A-10");
   CHECK(AyudaTeclado::aplicarAula('\b', "A-1") == "A");
   CHECK(AyudaTeclado::aplicarAula('\b', "A-") == "A");
   CHECK(AyudaTeclado::aplicarAula('\b', "A") == "");
   CHECK(AyudaTeclado::aplicarAula('\b', "") == "");
}

// Verifica que en los otros campos aplicarTecla solo agregue o quite al final, sin mayúsculas ni guiones.
TEST_CASE("Teclado_aplicarTecla_otrosCampos")
{
   CHECK(Teclado::aplicarTecla('7', "171", Teclado::getCampoDigitos()) == "1717");
   CHECK(Teclado::aplicarTecla('\b', "1717", Teclado::getCampoDigitos()) == "171");
   CHECK(Teclado::aplicarTecla('3', "", Teclado::getCampoOpcion()) == "3");
   CHECK(Teclado::aplicarTecla('s', "", Teclado::getCampoSiNo()) == "s");   // la s no pasa a mayúscula
   CHECK(Teclado::aplicarTecla('\r', "s", Teclado::getCampoSiNo()) == "s");
}

// ---------------------------------------------------------------------
// Vértice del grafo: cédula, NRC o aula (paso 44)
// ---------------------------------------------------------------------

// Verifica la primera tecla: Enter vacío se acepta (volver), un dígito o una letra empiezan el vértice; un signo,
// la ñ o una tecla especial se rechazan diciendo qué se puede escribir.
TEST_CASE("Teclado_revisarTecla_verticePrimeraTecla")
{
   CHECK(AyudaTeclado::vertice('\r', "") == "");
   CHECK(AyudaTeclado::vertice('1', "") == "");
   CHECK(AyudaTeclado::vertice('0', "") == "");
   CHECK(AyudaTeclado::vertice('a', "") == "");
   CHECK(AyudaTeclado::vertice('Z', "") == "");
   CHECK(AyudaTeclado::vertice('-', "") == "empiece con un dígito o una letra");
   CHECK(AyudaTeclado::vertice(' ', "") == "empiece con un dígito o una letra");
   CHECK(AyudaTeclado::vertice(0xC3, "") == "empiece con un dígito o una letra");
   CHECK(AyudaTeclado::vertice(256 + 72, "") == "empiece con un dígito o una letra");
}

// Verifica el vértice numérico: solo dígitos, hasta 10.
TEST_CASE("Teclado_revisarTecla_verticeNumero")
{
   CHECK(AyudaTeclado::vertice('5', "1234") == "");
   CHECK(AyudaTeclado::vertice('9', "171003406") == "");          // el décimo dígito
   CHECK(AyudaTeclado::vertice('1', "1710034065") == "máximo 10 dígitos");
   CHECK(AyudaTeclado::vertice('a', "123") == "solo dígitos");
   CHECK(AyudaTeclado::vertice('-', "1") == "solo dígitos");
}

// Verifica Enter con un vértice numérico: solo confirma con 5 (NRC) o 10 (cédula); con 1, 4, 6 o 9 avisa.
TEST_CASE("Teclado_revisarTecla_verticeNumeroEnter")
{
   CHECK(AyudaTeclado::vertice('\r', "12345") == "");
   CHECK(AyudaTeclado::vertice('\r', "1710034065") == "");
   CHECK(AyudaTeclado::vertice('\r', "1") == "NRC de 5 dígitos o cédula de 10");
   CHECK(AyudaTeclado::vertice('\r', "1234") == "NRC de 5 dígitos o cédula de 10");
   CHECK(AyudaTeclado::vertice('\r', "123456") == "NRC de 5 dígitos o cédula de 10");
   CHECK(AyudaTeclado::vertice('\r', "171003406") == "NRC de 5 dígitos o cédula de 10");
}

// Verifica el vértice que empieza con una letra: sigue las reglas del aula (guion, 3 dígitos, Enter completo).
TEST_CASE("Teclado_revisarTecla_verticeAula")
{
   CHECK(AyudaTeclado::vertice('1', "A") == "");
   CHECK(AyudaTeclado::vertice('-', "A") == "");
   CHECK(AyudaTeclado::vertice('B', "A") == "solo dígitos");
   CHECK(AyudaTeclado::vertice('1', "A-101") == "máximo 3 dígitos");
   CHECK(AyudaTeclado::vertice('\r', "A-1") == "faltan 2 dígitos");
   CHECK(AyudaTeclado::vertice('\r', "A-101") == "");
   CHECK(AyudaTeclado::vertice('\b', "") == "nada que borrar");
}

// Verifica cómo se escribe el vértice: los números quedan tal cual (sin guion ni mayúsculas) y el aula pasa la
// letra a mayúscula, agrega el guion con el primer dígito y lo quita al borrarlo.
TEST_CASE("Teclado_aplicarTecla_vertice")
{
   CHECK(AyudaTeclado::aplicarVertice('1', "") == "1");
   CHECK(AyudaTeclado::aplicarVertice('7', "1") == "17");             // sin guion automático
   CHECK(AyudaTeclado::aplicarVertice('\b', "17") == "1");
   CHECK(AyudaTeclado::aplicarVertice('a', "") == "A");
   CHECK(AyudaTeclado::aplicarVertice('1', "A") == "A-1");
   CHECK(AyudaTeclado::aplicarVertice('\b', "A-1") == "A");
   CHECK(AyudaTeclado::aplicarVertice('\r', "12345") == "12345");
}
