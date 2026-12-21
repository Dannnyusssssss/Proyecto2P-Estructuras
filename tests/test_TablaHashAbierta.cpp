// Archivo: test_TablaHashAbierta.cpp
// Pruebas de unidad de la clase TablaHashAbierta<T> (hash abierto = encadenamiento).
// Se usa ElementoPrueba como dato: su contador de objetos vivos permite comprobar que la
// tabla es un índice sin dueño (nunca libera los datos, decisión 32).
// Claves con el formato de la asistencia: cedula-fecha-HH:MM.

#include "doctest.h"
#include "TablaHashAbierta.h"
#include "ElementoPrueba.h"
#include <iostream>
#include <sstream>
#include <string>

// Clase auxiliar de prueba que redirige std::cout a un buffer mientras existe.
class CapturaSalidaHashAbierta
{
public:
   // Guarda el buffer original de std::cout y lo reemplaza por el interno.
   CapturaSalidaHashAbierta() : original(std::cout.rdbuf(buffer.rdbuf())) {}

   // Devuelve std::cout a su buffer original.
   ~CapturaSalidaHashAbierta()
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

// Verifica que una tabla nueva tenga 11 cubetas, ningún elemento y factor de carga 0.
TEST_CASE("TablaHashAbierta_constructor_vacia")
{
   TablaHashAbierta<ElementoPrueba>* tabla = new TablaHashAbierta<ElementoPrueba>();
   CHECK(tabla->getCapacidad() == 11);
   CHECK(tabla->getCantidad() == 0);
   CHECK(tabla->factorCarga() == doctest::Approx(0.0));
   CHECK(tabla->buscar("1710034065-2026-11-10-07:00") == nullptr);
   CHECK_FALSE(tabla->quitar("1710034065-2026-11-10-07:00"));
   delete tabla;
}

// Verifica que una capacidad inválida (0 o negativa) se reemplace por 11.
TEST_CASE("TablaHashAbierta_constructor_capacidadInvalida")
{
   TablaHashAbierta<ElementoPrueba>* cero = new TablaHashAbierta<ElementoPrueba>(0);
   TablaHashAbierta<ElementoPrueba>* negativa = new TablaHashAbierta<ElementoPrueba>(-5);
   CHECK(cero->getCapacidad() == 11);
   CHECK(negativa->getCapacidad() == 11);
   delete cero;
   delete negativa;
}

// Verifica los valores de la función hash calculados a mano con (valor * 31 + letra) % 11.
TEST_CASE("TablaHashAbierta_funcionHash_valoresConocidos")
{
   TablaHashAbierta<ElementoPrueba>* tabla = new TablaHashAbierta<ElementoPrueba>();
   CHECK(tabla->funcionHash("1710034065-2026-11-10-07:00") == 2);
   CHECK(tabla->funcionHash("0926687856-2026-11-10-07:00") == 10);
   CHECK(tabla->funcionHash("") == 0);   // límite: sin letras el valor se queda en 0
   delete tabla;
}

// Verifica que la cubeta siempre quede entre 0 y capacidad - 1, incluso con letras con tilde.
TEST_CASE("TablaHashAbierta_funcionHash_dentroDelRango")
{
   TablaHashAbierta<ElementoPrueba>* tabla = new TablaHashAbierta<ElementoPrueba>();
   std::string claves[5] = {"1710034065-2026-11-10-07:00", "a", "zzzzzzzzzzzzzzzzzzzz", "Ñañez", "0"};
   for (int i = 0; i < 5; i++)
   {
      int posicion = tabla->funcionHash(*(claves + i));
      CHECK(posicion >= 0);
      CHECK(posicion <= 10);
   }
   delete tabla;
}

// ---------------------------------------------------------------------
// insertar y buscar
// ---------------------------------------------------------------------

// Verifica insertar y luego encontrar el mismo objeto; una clave no guardada no se encuentra.
TEST_CASE("TablaHashAbierta_insertar_yBuscar")
{
   TablaHashAbierta<ElementoPrueba>* tabla = new TablaHashAbierta<ElementoPrueba>();
   ElementoPrueba* elemento = new ElementoPrueba("1710034065-2026-11-10-07:00");
   CHECK(tabla->insertar(elemento));
   CHECK(tabla->getCantidad() == 1);
   CHECK(tabla->buscar("1710034065-2026-11-10-07:00") == elemento);
   CHECK(tabla->buscar("1710034065-2026-11-04-07:00") == nullptr);   // otra fecha
   delete tabla;
   delete elemento;
}

// Verifica que insertar nullptr se rechace.
TEST_CASE("TablaHashAbierta_insertar_nulo")
{
   TablaHashAbierta<ElementoPrueba>* tabla = new TablaHashAbierta<ElementoPrueba>();
   CHECK_FALSE(tabla->insertar(nullptr));
   CHECK(tabla->getCantidad() == 0);
   delete tabla;
}

// Verifica que una clave repetida se rechace y se conserve el primer objeto.
TEST_CASE("TablaHashAbierta_insertar_duplicado")
{
   TablaHashAbierta<ElementoPrueba>* tabla = new TablaHashAbierta<ElementoPrueba>();
   ElementoPrueba* primero = new ElementoPrueba("1710034065-2026-11-10-07:00");
   ElementoPrueba* repetido = new ElementoPrueba("1710034065-2026-11-10-07:00");
   CHECK(tabla->insertar(primero));
   CHECK_FALSE(tabla->insertar(repetido));
   CHECK(tabla->getCantidad() == 1);
   CHECK(tabla->buscar("1710034065-2026-11-10-07:00") == primero);
   delete tabla;
   delete primero;
   delete repetido;
}

// ---------------------------------------------------------------------
// Colisiones y quitar
// ---------------------------------------------------------------------

// Verifica una colisión: las dos claves caen en la cubeta 2, quedan en la misma cadena
// (la última insertada es la cabeza) y ambas se encuentran.
TEST_CASE("TablaHashAbierta_colision_ambasSeEncuentran")
{
   TablaHashAbierta<ElementoPrueba>* tabla = new TablaHashAbierta<ElementoPrueba>();
   ElementoPrueba* primera = new ElementoPrueba("1710034065-2026-11-10-07:00");
   ElementoPrueba* segunda = new ElementoPrueba("0502341175-2026-11-10-09:00");
   CHECK(tabla->funcionHash(primera->getClave()) == 2);
   CHECK(tabla->funcionHash(segunda->getClave()) == 2);
   tabla->insertar(primera);
   tabla->insertar(segunda);
   CHECK(tabla->buscar(primera->getClave()) == primera);
   CHECK(tabla->buscar(segunda->getClave()) == segunda);

   std::string impreso;
   {
      CapturaSalidaHashAbierta captura;
      tabla->mostrar();
      impreso = captura.texto();
   }
   // La segunda se insertó al inicio de la cadena, así que aparece primero
   CHECK(impreso.find("[02] -> 0502341175-2026-11-10-09:00 -> 1710034065-2026-11-10-07:00\n")
         != std::string::npos);
   CHECK(impreso.find("[00] ·\n") != std::string::npos);   // cubeta vacía
   delete tabla;
   delete primera;
   delete segunda;
}

// Verifica quitar la cabeza de una cadena con colisión: la otra sigue encontrándose.
TEST_CASE("TablaHashAbierta_quitar_cabezaConColision")
{
   TablaHashAbierta<ElementoPrueba>* tabla = new TablaHashAbierta<ElementoPrueba>();
   ElementoPrueba* primera = new ElementoPrueba("1710034065-2026-11-10-07:00");
   ElementoPrueba* segunda = new ElementoPrueba("0502341175-2026-11-10-09:00");
   tabla->insertar(primera);
   tabla->insertar(segunda);   // queda como cabeza
   CHECK(tabla->quitar("0502341175-2026-11-10-09:00"));
   CHECK(tabla->getCantidad() == 1);
   CHECK(tabla->buscar("0502341175-2026-11-10-09:00") == nullptr);
   CHECK(tabla->buscar("1710034065-2026-11-10-07:00") == primera);
   delete tabla;
   delete primera;
   delete segunda;
}

// Verifica quitar el último de la cadena (no la cabeza): la cabeza sigue encontrándose.
TEST_CASE("TablaHashAbierta_quitar_finalConColision")
{
   TablaHashAbierta<ElementoPrueba>* tabla = new TablaHashAbierta<ElementoPrueba>();
   ElementoPrueba* primera = new ElementoPrueba("1710034065-2026-11-10-07:00");
   ElementoPrueba* segunda = new ElementoPrueba("0502341175-2026-11-10-09:00");
   tabla->insertar(primera);   // queda al final de la cadena
   tabla->insertar(segunda);
   CHECK(tabla->quitar("1710034065-2026-11-10-07:00"));
   CHECK(tabla->buscar("1710034065-2026-11-10-07:00") == nullptr);
   CHECK(tabla->buscar("0502341175-2026-11-10-09:00") == segunda);
   delete tabla;
   delete primera;
   delete segunda;
}

// Verifica quitar el del medio de una cadena de tres (capacidad 1: todas las claves colisionan).
TEST_CASE("TablaHashAbierta_quitar_medio")
{
   TablaHashAbierta<ElementoPrueba>* tabla = new TablaHashAbierta<ElementoPrueba>(1);
   ElementoPrueba* a = new ElementoPrueba("A");
   ElementoPrueba* b = new ElementoPrueba("B");
   ElementoPrueba* c = new ElementoPrueba("C");
   tabla->insertar(a);
   tabla->insertar(b);
   tabla->insertar(c);   // la cadena queda C -> B -> A
   CHECK(tabla->quitar("B"));
   std::string impreso;
   {
      CapturaSalidaHashAbierta captura;
      tabla->mostrar();
      impreso = captura.texto();
   }
   CHECK(impreso == "[00] -> C -> A\n");
   delete tabla;
   delete a;
   delete b;
   delete c;
}

// Verifica que quitar una clave inexistente devuelva false y no cambie la cantidad.
TEST_CASE("TablaHashAbierta_quitar_inexistente")
{
   TablaHashAbierta<ElementoPrueba>* tabla = new TablaHashAbierta<ElementoPrueba>();
   ElementoPrueba* elemento = new ElementoPrueba("1710034065-2026-11-10-07:00");
   tabla->insertar(elemento);
   CHECK_FALSE(tabla->quitar("0926687856-2026-11-10-07:00"));
   CHECK(tabla->getCantidad() == 1);
   delete tabla;
   delete elemento;
}

// Verifica que quitar libere solo el nodo: el dato sigue vivo.
TEST_CASE("TablaHashAbierta_quitar_noLiberaDato")
{
   TablaHashAbierta<ElementoPrueba>* tabla = new TablaHashAbierta<ElementoPrueba>();
   ElementoPrueba* elemento = new ElementoPrueba("1710034065-2026-11-10-07:00");
   tabla->insertar(elemento);
   int vivosAntes = ElementoPrueba::getVivos();
   tabla->quitar("1710034065-2026-11-10-07:00");
   CHECK(ElementoPrueba::getVivos() == vivosAntes);
   delete tabla;
   delete elemento;
}

// ---------------------------------------------------------------------
// Factor de carga y destructor
// ---------------------------------------------------------------------

// Verifica el factor de carga: 3 elementos en 11 cubetas = 3/11 (con decimales, no 0).
TEST_CASE("TablaHashAbierta_factorCarga_tresElementos")
{
   TablaHashAbierta<ElementoPrueba>* tabla = new TablaHashAbierta<ElementoPrueba>();
   ElementoPrueba* a = new ElementoPrueba("1710034065-2026-11-10-07:00");
   ElementoPrueba* b = new ElementoPrueba("0926687856-2026-11-10-07:00");
   ElementoPrueba* c = new ElementoPrueba("0502341175-2026-11-10-09:00");
   tabla->insertar(a);
   tabla->insertar(b);
   tabla->insertar(c);
   CHECK(tabla->factorCarga() == doctest::Approx(3.0 / 11.0));
   delete tabla;
   delete a;
   delete b;
   delete c;
}

// Verifica que destruir la tabla con cadenas no libere los datos (índice sin dueño).
TEST_CASE("TablaHashAbierta_destructor_noLiberaDatos")
{
   ElementoPrueba* a = new ElementoPrueba("1710034065-2026-11-10-07:00");
   ElementoPrueba* b = new ElementoPrueba("0502341175-2026-11-10-09:00");
   int vivosAntes = ElementoPrueba::getVivos();
   TablaHashAbierta<ElementoPrueba>* tabla = new TablaHashAbierta<ElementoPrueba>();
   tabla->insertar(a);
   tabla->insertar(b);
   CHECK_NOTHROW(delete tabla);
   CHECK(ElementoPrueba::getVivos() == vivosAntes);
   delete a;
   delete b;
}

// ---------------------------------------------------------------------
// Consultas por cubeta (paso 47)
// ---------------------------------------------------------------------

// Verifica contarEnCubeta y obtenerDeCubeta con una tabla de 1 cubeta, donde todo choca en la 0:
// la cadena tiene los 3 elementos y la cabeza es el último insertado (se inserta al inicio).
// Las posiciones y los k fuera de rango dan 0 y nullptr.
TEST_CASE("TablaHashAbierta_contarYObtenerDeCubeta_unaCubeta")
{
   TablaHashAbierta<ElementoPrueba>* tabla = new TablaHashAbierta<ElementoPrueba>(1);
   ElementoPrueba* a = new ElementoPrueba("1710034065-2026-11-10-07:00");
   ElementoPrueba* b = new ElementoPrueba("0926687856-2026-11-10-07:00");
   ElementoPrueba* c = new ElementoPrueba("0502341175-2026-11-10-09:00");
   tabla->insertar(a);
   tabla->insertar(b);
   tabla->insertar(c);
   CHECK(tabla->contarEnCubeta(0) == 3);
   CHECK(tabla->obtenerDeCubeta(0, 0) == c);   // cabeza: el último insertado
   CHECK(tabla->obtenerDeCubeta(0, 1) == b);
   CHECK(tabla->obtenerDeCubeta(0, 2) == a);   // el primero quedó al final
   CHECK(tabla->obtenerDeCubeta(0, 3) == nullptr);    // la cadena tiene solo 3
   CHECK(tabla->obtenerDeCubeta(0, -1) == nullptr);
   CHECK(tabla->obtenerDeCubeta(1, 0) == nullptr);    // no existe la cubeta 1
   CHECK(tabla->obtenerDeCubeta(-1, 0) == nullptr);
   CHECK(tabla->contarEnCubeta(1) == 0);
   CHECK(tabla->contarEnCubeta(-1) == 0);
   CHECK(tabla->cubetaMasLlena() == 0);
   delete tabla;
   delete a;
   delete b;
   delete c;
}

// Verifica que en una tabla vacía todas las cubetas tengan 0 elementos y que cubetaMasLlena dé -1.
TEST_CASE("TablaHashAbierta_cubetaMasLlena_vacia")
{
   TablaHashAbierta<ElementoPrueba>* tabla = new TablaHashAbierta<ElementoPrueba>();
   CHECK(tabla->cubetaMasLlena() == -1);
   CHECK(tabla->contarEnCubeta(0) == 0);
   CHECK(tabla->contarEnCubeta(10) == 0);
   CHECK(tabla->obtenerDeCubeta(0, 0) == nullptr);
   delete tabla;
}

// Verifica cubetaMasLlena con 11 cubetas: con un solo elemento es su cubeta; con dos elementos en
// cubetas distintas (empate 1 a 1) gana la de número menor; quitar un elemento actualiza el conteo.
TEST_CASE("TablaHashAbierta_cubetaMasLlena_empateYQuitar")
{
   TablaHashAbierta<ElementoPrueba>* tabla = new TablaHashAbierta<ElementoPrueba>();
   ElementoPrueba* a = new ElementoPrueba("1710034065-2026-11-10-07:00");
   ElementoPrueba* b = new ElementoPrueba("1710034065-2026-11-10-09:00");
   int posA = tabla->funcionHash(a->getClave());
   int posB = tabla->funcionHash(b->getClave());
   REQUIRE(posA != posB);   // casillas 2 y 8: las pruebas siguientes necesitan dos distintas
   tabla->insertar(a);
   CHECK(tabla->cubetaMasLlena() == posA);
   CHECK(tabla->contarEnCubeta(posA) == 1);
   tabla->insertar(b);
   CHECK(tabla->cubetaMasLlena() == (posA < posB ? posA : posB));   // empate: la de número menor
   tabla->quitar(a->getClave());
   CHECK(tabla->contarEnCubeta(posA) == 0);
   CHECK(tabla->cubetaMasLlena() == posB);
   delete tabla;
   delete a;
   delete b;
}
