// Archivo: test_TablaHashCerrada.cpp
// Pruebas de unidad de la clase TablaHashCerrada (hash cerrado = direccionamiento abierto con
// sondeo lineal). Claves con el formato del sistema: AULA#HH:MM -> cédula.
// Los valores de la función hash se calcularon a mano con (valor * 31 + letra) % 11.

#include "doctest.h"
#include "TablaHashCerrada.h"
#include <iostream>
#include <sstream>
#include <string>

// Clase auxiliar de prueba que redirige std::cout a un buffer mientras existe.
class CapturaSalidaHashCerrada
{
public:
   // Guarda el buffer original de std::cout y lo reemplaza por el interno.
   CapturaSalidaHashCerrada() : original(std::cout.rdbuf(buffer.rdbuf())) {}

   // Devuelve std::cout a su buffer original.
   ~CapturaSalidaHashCerrada()
   {
      std::cout.rdbuf(original);
   }

   // Devuelve lo que se imprimió mientras la captura estuvo activa.
   std::string texto(void) const
   {
      return buffer.str();
   }

private:
   std::ostringstream buffer;   // destino temporal de la salida
   std::streambuf* original;    // buffer original de std::cout (no es dueño)
};

// ---------------------------------------------------------------------
// Tabla vacía y función hash
// ---------------------------------------------------------------------

// Verifica que una tabla nueva tenga 11 casillas libres y que buscar y quitar no encuentren nada.
TEST_CASE("TablaHashCerrada_constructor_vacia")
{
   TablaHashCerrada* tabla = new TablaHashCerrada();
   CHECK(tabla->getCapacidad() == 11);
   CHECK(tabla->getCantidad() == 0);
   CHECK(tabla->factorCarga() == doctest::Approx(0.0));
   std::string valor = "sin cambio";
   CHECK_FALSE(tabla->buscar("A-101#07:00", valor));
   CHECK(valor == "sin cambio");   // si no la encuentra, no toca valor
   CHECK_FALSE(tabla->quitar("A-101#07:00"));
   delete tabla;
}

// Verifica que una capacidad inválida se reemplace por 11.
TEST_CASE("TablaHashCerrada_constructor_capacidadInvalida")
{
   TablaHashCerrada* tabla = new TablaHashCerrada(0);
   CHECK(tabla->getCapacidad() == 11);
   delete tabla;
}

// Verifica los valores de la función hash de la sección 18.4.
TEST_CASE("TablaHashCerrada_funcionHash_valoresConocidos")
{
   TablaHashCerrada* tabla = new TablaHashCerrada();
   CHECK(tabla->funcionHash("A-101#07:00") == 0);
   CHECK(tabla->funcionHash("B-201#07:00") == 4);
   CHECK(tabla->funcionHash("A-102#09:00") == 4);   // colisiona con B-201#07:00
   CHECK(tabla->funcionHash("C-302#09:00") == 1);
   CHECK(tabla->funcionHash("C-301#09:00") == 3);
   CHECK(tabla->funcionHash("C-301#07:00") == 8);
   delete tabla;
}

// ---------------------------------------------------------------------
// insertar y buscar
// ---------------------------------------------------------------------

// Verifica insertar y buscar: devuelve true y el valor guardado; otra clave no se encuentra.
TEST_CASE("TablaHashCerrada_insertar_yBuscar")
{
   TablaHashCerrada* tabla = new TablaHashCerrada();
   CHECK(tabla->insertar("A-101#07:00", "1710034065"));
   CHECK(tabla->getCantidad() == 1);
   std::string valor;
   CHECK(tabla->buscar("A-101#07:00", valor));
   CHECK(valor == "1710034065");
   CHECK_FALSE(tabla->buscar("A-101#09:00", valor));
   delete tabla;
}

// Verifica que una clave vacía se rechace.
TEST_CASE("TablaHashCerrada_insertar_claveVacia")
{
   TablaHashCerrada* tabla = new TablaHashCerrada();
   CHECK_FALSE(tabla->insertar("", "1710034065"));
   CHECK(tabla->getCantidad() == 0);
   delete tabla;
}

// Verifica que una clave repetida se rechace y se conserve el primer valor.
TEST_CASE("TablaHashCerrada_insertar_duplicada")
{
   TablaHashCerrada* tabla = new TablaHashCerrada();
   CHECK(tabla->insertar("A-101#07:00", "1710034065"));
   CHECK_FALSE(tabla->insertar("A-101#07:00", "0926687856"));
   CHECK(tabla->getCantidad() == 1);
   std::string valor;
   tabla->buscar("A-101#07:00", valor);
   CHECK(valor == "1710034065");
   delete tabla;
}

// ---------------------------------------------------------------------
// Sondeo lineal
// ---------------------------------------------------------------------

// Verifica el sondeo: con B-201#07:00 en la casilla 4, A-102#09:00 (ideal 4) revisa 2 casillas
// y queda en la 5; C-302#09:00 (ideal 1, libre) entra al primer intento. Sin colisión, 1.
TEST_CASE("TablaHashCerrada_insertar_sondeos")
{
   TablaHashCerrada* tabla = new TablaHashCerrada();
   tabla->insertar("B-201#07:00", "0926687856");
   CHECK(tabla->getSondeos() == 1);
   tabla->insertar("A-102#09:00", "0502341175");
   CHECK(tabla->getSondeos() == 2);
   tabla->insertar("C-302#09:00", "0104553219");
   CHECK(tabla->getSondeos() == 1);
   // Buscar sigue el mismo camino: A-102#09:00 se encuentra en el segundo intento
   std::string valor;
   CHECK(tabla->buscar("A-102#09:00", valor));
   CHECK(tabla->getSondeos() == 2);
   delete tabla;
}

// Verifica las casillas finales de la secuencia de la sección 18.4: quedan en 0, 1, 3, 4, 5 (sondeó desde 4) y 8.
// mostrar recorre las casillas en orden, así que C-302#09:00 (casilla 1) sale antes que C-301#09:00 (casilla 3).
TEST_CASE("TablaHashCerrada_insertar_colisionesCasillas")
{
   TablaHashCerrada* tabla = new TablaHashCerrada();
   tabla->insertar("A-101#07:00", "1710034065");
   tabla->insertar("C-301#09:00", "1710034065");
   tabla->insertar("B-201#07:00", "0926687856");
   tabla->insertar("A-102#09:00", "0502341175");
   tabla->insertar("C-302#09:00", "0104553219");
   tabla->insertar("C-301#07:00", "0926687856");
   CHECK(tabla->getCantidad() == 6);
   std::string impreso;
   {
      CapturaSalidaHashCerrada captura;
      tabla->mostrar();
      impreso = captura.texto();
   }
   CHECK(impreso == "[00] A-101#07:00 -> 1710034065 (en su casilla)\n"
                    "[01] C-302#09:00 -> 0104553219 (en su casilla)\n"
                    "[03] C-301#09:00 -> 1710034065 (en su casilla)\n"
                    "[04] B-201#07:00 -> 0926687856 (en su casilla)\n"
                    "[05] A-102#09:00 -> 0502341175 (calculada: 04, se movió por colisión)\n"
                    "[08] C-301#07:00 -> 0926687856 (en su casilla)\n"
                    "Casillas libres: 02 06 07 09 10\n");
   delete tabla;
}

// Verifica que el sondeo dé la vuelta al final del arreglo: con capacidad 3, "b" y "e" caen en
// la casilla 2 (la última); la segunda no tiene casilla siguiente y vuelve a la 0.
TEST_CASE("TablaHashCerrada_insertar_sondeoDaLaVuelta")
{
   TablaHashCerrada* tabla = new TablaHashCerrada(3);
   // Con capacidad 3: "b" (98) da 98 % 3 = 2 y "e" (101) da 101 % 3 = 2
   CHECK(tabla->funcionHash("b") == 2);
   CHECK(tabla->funcionHash("e") == 2);
   tabla->insertar("b", "x");   // casilla 2
   tabla->insertar("e", "y");   // casilla 2 ocupada: (2 + 1) % 3 = 0
   CHECK(tabla->getSondeos() == 2);
   std::string impreso;
   {
      CapturaSalidaHashCerrada captura;
      tabla->mostrar();
      impreso = captura.texto();
   }
   CHECK(impreso == "[00] e -> y (calculada: 02, se movió por colisión)\n[02] b -> x (en su casilla)\n"
                    "Casillas libres: 01\n");
   delete tabla;
}

// ---------------------------------------------------------------------
// quitar
// ---------------------------------------------------------------------

// Verifica que quitar B-201#07:00 (casilla 4) no corte la búsqueda de A-102#09:00, que se
// guardó en la 5 tras sondear desde la 4: la casilla queda BORRADA, no VACIA.
TEST_CASE("TablaHashCerrada_quitar_noCortaBusqueda")
{
   TablaHashCerrada* tabla = new TablaHashCerrada();
   tabla->insertar("B-201#07:00", "0926687856");
   tabla->insertar("A-102#09:00", "0502341175");
   CHECK(tabla->quitar("B-201#07:00"));
   CHECK(tabla->getCantidad() == 1);
   std::string valor;
   CHECK_FALSE(tabla->buscar("B-201#07:00", valor));
   CHECK(tabla->buscar("A-102#09:00", valor));
   CHECK(valor == "0502341175");
   delete tabla;
}

// Verifica que una casilla BORRADA se reutilice al insertar: B-201#07:00 vuelve a la casilla 4.
TEST_CASE("TablaHashCerrada_quitar_casillaSeReutiliza")
{
   TablaHashCerrada* tabla = new TablaHashCerrada();
   tabla->insertar("B-201#07:00", "0926687856");
   tabla->quitar("B-201#07:00");
   CHECK(tabla->insertar("B-201#07:00", "1710034065"));
   CHECK(tabla->getSondeos() == 1);   // la primera casilla revisada (la 4, borrada) sirvió
   std::string valor;
   CHECK(tabla->buscar("B-201#07:00", valor));
   CHECK(valor == "1710034065");
   delete tabla;
}

// Verifica que quitar una clave inexistente devuelva false.
TEST_CASE("TablaHashCerrada_quitar_inexistente")
{
   TablaHashCerrada* tabla = new TablaHashCerrada();
   tabla->insertar("A-101#07:00", "1710034065");
   CHECK_FALSE(tabla->quitar("A-101#09:00"));
   CHECK(tabla->getCantidad() == 1);
   delete tabla;
}

// ---------------------------------------------------------------------
// Factor de carga y rehash
// ---------------------------------------------------------------------

// Verifica el factor de carga con 2 claves en 11 casillas.
TEST_CASE("TablaHashCerrada_factorCarga_dosClaves")
{
   TablaHashCerrada* tabla = new TablaHashCerrada();
   tabla->insertar("A-101#07:00", "1710034065");
   tabla->insertar("B-201#07:00", "0926687856");
   CHECK(tabla->factorCarga() == doctest::Approx(2.0 / 11.0));
   delete tabla;
}

// Verifica el límite del rehash: con 7 claves (carga 0.64) la tabla sigue en 11; la octava
// haría pasar la carga de 0.7 (8/11 = 0.73), así que antes crece al siguiente primo mayor que 22.
TEST_CASE("TablaHashCerrada_rehash_limite")
{
   TablaHashCerrada* tabla = new TablaHashCerrada();
   std::string aulas[8] = {"A-001", "A-002", "A-003", "A-004", "A-005", "A-006", "A-007", "A-008"};
   for (int i = 0; i < 7; i++)
   {
      tabla->insertar(*(aulas + i) + "#07:00", "1710034065");
   }
   CHECK(tabla->getCapacidad() == 11);
   tabla->insertar(*(aulas + 7) + "#07:00", "1710034065");
   CHECK(tabla->getCapacidad() == 23);
   CHECK(tabla->getCantidad() == 8);
   delete tabla;
}

// Verifica que después de 10 inserciones la capacidad sea 23 y todas las claves se encuentren
// con su valor (el rehash conserva todo).
TEST_CASE("TablaHashCerrada_rehash_conservaTodo")
{
   TablaHashCerrada* tabla = new TablaHashCerrada();
   std::string aulas[10] = {"A-101", "A-102", "A-103", "B-201", "B-202", "C-301", "C-302", "C-303", "D-101", "D-102"};
   for (int i = 0; i < 10; i++)
   {
      CHECK(tabla->insertar(*(aulas + i) + "#07:00", *(aulas + i)));
   }
   CHECK(tabla->getCapacidad() == 23);
   CHECK(tabla->getCantidad() == 10);
   for (int i = 0; i < 10; i++)
   {
      std::string valor;
      CHECK(tabla->buscar(*(aulas + i) + "#07:00", valor));
      CHECK(valor == *(aulas + i));
   }
   delete tabla;
}

// Verifica que el rehash descarte las casillas BORRADAS: una clave quitada antes de crecer
// no reaparece y la cantidad solo cuenta las ocupadas.
TEST_CASE("TablaHashCerrada_rehash_descartaBorradas")
{
   TablaHashCerrada* tabla = new TablaHashCerrada();
   std::string aulas[9] = {"A1", "A2", "A3", "A4", "A5", "A6", "A7", "A8", "A9"};
   for (int i = 0; i < 7; i++)
   {
      tabla->insertar(*(aulas + i) + "#07:00", "x");
   }
   tabla->quitar("A1#07:00");                    // quedan 6
   tabla->insertar(*(aulas + 7) + "#07:00", "x"); // 7: todavía no crece
   tabla->insertar(*(aulas + 8) + "#07:00", "x"); // 8: crece
   CHECK(tabla->getCapacidad() == 23);
   CHECK(tabla->getCantidad() == 8);
   std::string valor;
   CHECK_FALSE(tabla->buscar("A1#07:00", valor));
   CHECK(tabla->buscar("A9#07:00", valor));
   delete tabla;
}

// Verifica el mensaje de casillas libres cuando la tabla está vacía: todas las casillas.
TEST_CASE("TablaHashCerrada_mostrar_vacia")
{
   TablaHashCerrada* tabla = new TablaHashCerrada(3);
   std::string impreso;
   {
      CapturaSalidaHashCerrada captura;
      tabla->mostrar();
      impreso = captura.texto();
   }
   CHECK(impreso == "Casillas libres: 00 01 02\n");
   delete tabla;
}
