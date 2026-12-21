// Archivo: test_ArbolBinario.cpp
// Pruebas de unidad de la clase ArbolBinario<T> (árbol binario de búsqueda).
// Se usa ElementoPrueba como dato: su contador de objetos vivos permite comprobar que el
// árbol es un índice sin dueño (nunca libera los datos, decisión 32).

#include "doctest.h"
#include "ArbolBinario.h"
#include "ElementoPrueba.h"
#include <iostream>
#include <sstream>
#include <string>

// Clase auxiliar de prueba que redirige std::cout a un buffer mientras existe.
class CapturaSalidaArbol
{
public:
   // Guarda el buffer original de std::cout y lo reemplaza por el interno.
   CapturaSalidaArbol() : original(std::cout.rdbuf(buffer.rdbuf())) {}

   // Devuelve std::cout a su buffer original.
   ~CapturaSalidaArbol()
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

// Clase auxiliar de prueba: crea los 7 elementos de las cédulas de la sección 18.4, en este orden
// de inserción, y los guarda en un arreglo dinámico. La prueba es dueña de los elementos
// (el árbol no) y los libera con liberar().
class DatosArbol
{
public:
   // Crea los 7 elementos y el arreglo que los guarda.
   DatosArbol() : elementos(new ElementoPrueba*[7])
   {
      std::string cedulas[7] = {"1710034065", "0926687856", "2401178906", "0502341175",
                                "1309876546", "1804129532", "0104553219"};
      for (int i = 0; i < 7; i++)
      {
         *(elementos + i) = new ElementoPrueba(*(cedulas + i));
      }
   }

   // Libera los 7 elementos y el arreglo.
   ~DatosArbol()
   {
      for (int i = 0; i < 7; i++)
      {
         delete *(elementos + i);
      }
      delete[] elementos;
   }

   // Copia bloqueada: se liberarían dos veces los mismos elementos.
   DatosArbol(const DatosArbol&) = delete;
   DatosArbol& operator=(const DatosArbol&) = delete;

   // Inserta los 7 elementos en el árbol en el orden de la sección 18.4.
   void llenar(ArbolBinario<ElementoPrueba>* arbol)
   {
      for (int i = 0; i < 7; i++)
      {
         arbol->insertar(*(elementos + i));
      }
   }

   // Devuelve el elemento de la posición i (0 a 6).
   ElementoPrueba* obtener(int i) const
   {
      return *(elementos + i);
   }

private:
   ElementoPrueba** elementos;   // arreglo dinámico con los 7 elementos (la prueba es su dueña)
};

// ---------------------------------------------------------------------
// Árbol vacío
// ---------------------------------------------------------------------

// Verifica que un árbol nuevo esté vacío, con tamaño 0 y recorridos vacíos.
TEST_CASE("ArbolBinario_constructor_vacio")
{
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   CHECK(arbol->estaVacio());
   CHECK(arbol->getTamanio() == 0);
   CHECK(arbol->preorden() == "");
   CHECK(arbol->inorden() == "");
   CHECK(arbol->postorden() == "");
   delete arbol;
}

// Verifica que buscar en un árbol vacío devuelva nullptr y no haga ninguna comparación.
TEST_CASE("ArbolBinario_buscar_arbolVacio")
{
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   int comparaciones = -1;
   CHECK(arbol->buscar("1710034065") == nullptr);
   CHECK(arbol->buscar("1710034065", comparaciones) == nullptr);
   CHECK(comparaciones == 0);
   delete arbol;
}

// Verifica que eliminar en un árbol vacío devuelva false.
TEST_CASE("ArbolBinario_eliminar_arbolVacio")
{
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   CHECK_FALSE(arbol->eliminar("1710034065"));
   CHECK(arbol->getTamanio() == 0);
   delete arbol;
}

// Verifica que imprimir un árbol vacío lo avise en lugar de no mostrar nada.
TEST_CASE("ArbolBinario_imprimir_vacio")
{
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   std::string impreso;
   {
      CapturaSalidaArbol captura;
      arbol->imprimir();
      impreso = captura.texto();
   }
   CHECK(impreso == "(árbol vacío)\n");
   delete arbol;
}

// ---------------------------------------------------------------------
// insertar
// ---------------------------------------------------------------------

// Verifica que insertar nullptr se rechace: no hay clave con la que ubicarlo.
TEST_CASE("ArbolBinario_insertar_nulo")
{
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   CHECK_FALSE(arbol->insertar(nullptr));
   CHECK(arbol->estaVacio());
   delete arbol;
}

// Verifica que el primer elemento quede como raíz y se pueda encontrar con 1 comparación.
TEST_CASE("ArbolBinario_insertar_primeroEsRaiz")
{
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   ElementoPrueba* elemento = new ElementoPrueba("1710034065");
   CHECK(arbol->insertar(elemento));
   CHECK(arbol->getTamanio() == 1);
   CHECK_FALSE(arbol->estaVacio());
   int comparaciones = 0;
   CHECK(arbol->buscar("1710034065", comparaciones) == elemento);
   CHECK(comparaciones == 1);
   CHECK(arbol->preorden() == "1710034065");
   delete arbol;
   delete elemento;
}

// Verifica que una clave repetida se rechace y el tamaño no cambie.
TEST_CASE("ArbolBinario_insertar_duplicado")
{
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   ElementoPrueba* primero = new ElementoPrueba("1710034065");
   ElementoPrueba* repetido = new ElementoPrueba("1710034065");
   CHECK(arbol->insertar(primero));
   CHECK_FALSE(arbol->insertar(repetido));
   CHECK(arbol->getTamanio() == 1);
   CHECK(arbol->buscar("1710034065") == primero);   // se conserva el primero
   delete arbol;
   delete primero;
   delete repetido;
}

// ---------------------------------------------------------------------
// Recorridos con las 7 cédulas (sección 18.4)
// ---------------------------------------------------------------------

// Verifica el preorden: raíz, izquierdo, derecho.
TEST_CASE("ArbolBinario_preorden_sieteCedulas")
{
   DatosArbol* datos = new DatosArbol();
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   datos->llenar(arbol);
   CHECK(arbol->getTamanio() == 7);
   CHECK(arbol->preorden() == "1710034065 0926687856 0502341175 0104553219 1309876546 2401178906 1804129532");
   delete arbol;
   delete datos;
}

// Verifica que el inorden dé las cédulas ordenadas de menor a mayor.
TEST_CASE("ArbolBinario_inorden_sieteCedulas")
{
   DatosArbol* datos = new DatosArbol();
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   datos->llenar(arbol);
   CHECK(arbol->inorden() == "0104553219 0502341175 0926687856 1309876546 1710034065 1804129532 2401178906");
   delete arbol;
   delete datos;
}

// Verifica el postorden: izquierdo, derecho y la raíz al final.
TEST_CASE("ArbolBinario_postorden_sieteCedulas")
{
   DatosArbol* datos = new DatosArbol();
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   datos->llenar(arbol);
   CHECK(arbol->postorden() == "0104553219 0502341175 1309876546 0926687856 1804129532 2401178906 1710034065");
   delete arbol;
   delete datos;
}

// Verifica el dibujo con ramas: raíz arriba y cada hijo marcado (izq) o (der).
TEST_CASE("ArbolBinario_imprimir_sieteCedulas")
{
   DatosArbol* datos = new DatosArbol();
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   datos->llenar(arbol);
   std::string impreso;
   {
      CapturaSalidaArbol captura;
      arbol->imprimir();
      impreso = captura.texto();
   }
   CHECK(impreso == "1710034065\n"
                    "├── (izq) 0926687856\n"
                    "│   ├── (izq) 0502341175\n"
                    "│   │   └── (izq) 0104553219\n"
                    "│   └── (der) 1309876546\n"
                    "└── (der) 2401178906\n"
                    "    └── (izq) 1804129532\n");
   delete arbol;
   delete datos;
}

// ---------------------------------------------------------------------
// buscar
// ---------------------------------------------------------------------

// Verifica que 1804129532 se encuentre con 3 comparaciones: 1710 (mayor, va a la derecha),
// 2401 (menor, va a la izquierda) y 1804 (encontrado).
TEST_CASE("ArbolBinario_buscar_existenteTresComparaciones")
{
   DatosArbol* datos = new DatosArbol();
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   datos->llenar(arbol);
   int comparaciones = 0;
   CHECK(arbol->buscar("1804129532", comparaciones) == datos->obtener(5));
   CHECK(comparaciones == 3);
   delete arbol;
   delete datos;
}

// ---------------------------------------------------------------------
// Camino de la búsqueda (paso 48)
// ---------------------------------------------------------------------

// Verifica el camino de una cédula que existe: 1710 (raíz), 2401 y 1804, el mismo recorrido y la misma
// cantidad que cuenta buscar. La última del camino es la buscada.
TEST_CASE("ArbolBinario_obtenerCamino_existente")
{
   DatosArbol* datos = new DatosArbol();
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   datos->llenar(arbol);
   std::string* camino = new std::string[arbol->getAltura()];
   int comparaciones = 0;
   arbol->buscar("1804129532", comparaciones);
   int total = arbol->obtenerCamino("1804129532", camino);
   CHECK(total == comparaciones);
   REQUIRE(total == 3);
   CHECK(*(camino + 0) == "1710034065");
   CHECK(*(camino + 1) == "2401178906");
   CHECK(*(camino + 2) == "1804129532");
   delete[] camino;
   delete arbol;
   delete datos;
}

// Verifica el caso límite de la hoja más profunda (0104553219, nivel 3): el camino mide lo mismo que la
// altura del árbol (4), así que un arreglo de getAltura() claves alcanza siempre.
TEST_CASE("ArbolBinario_obtenerCamino_hojaMasProfunda")
{
   DatosArbol* datos = new DatosArbol();
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   datos->llenar(arbol);
   std::string* camino = new std::string[arbol->getAltura()];
   int total = arbol->obtenerCamino("0104553219", camino);
   REQUIRE(total == arbol->getAltura());
   CHECK(*(camino + 0) == "1710034065");
   CHECK(*(camino + 1) == "0926687856");
   CHECK(*(camino + 2) == "0502341175");
   CHECK(*(camino + 3) == "0104553219");
   delete[] camino;
   delete arbol;
   delete datos;
}

// Verifica una cédula que no existe (1500000000): la búsqueda va 1710 (menor, izquierda), 0926 (mayor,
// derecha) y 1309 (mayor, derecha, pero no tiene hijo derecho). El camino termina en el último comparado.
TEST_CASE("ArbolBinario_obtenerCamino_inexistente")
{
   DatosArbol* datos = new DatosArbol();
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   datos->llenar(arbol);
   std::string* camino = new std::string[arbol->getAltura()];
   int comparaciones = 0;
   arbol->buscar("1500000000", comparaciones);
   int total = arbol->obtenerCamino("1500000000", camino);
   CHECK(total == comparaciones);
   REQUIRE(total == 3);
   CHECK(*(camino + 0) == "1710034065");
   CHECK(*(camino + 1) == "0926687856");
   CHECK(*(camino + 2) == "1309876546");   // último comparado: la cédula no está
   delete[] camino;
   delete arbol;
   delete datos;
}

// Verifica que en un árbol vacío el camino tenga 0 claves y no se escriba nada en el arreglo.
TEST_CASE("ArbolBinario_obtenerCamino_vacio")
{
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   std::string* camino = new std::string[1];
   *(camino + 0) = "sin tocar";
   CHECK(arbol->obtenerCamino("1710034065", camino) == 0);
   CHECK(*(camino + 0) == "sin tocar");
   delete[] camino;
   delete arbol;
}

// Verifica que buscar la raíz tome una sola comparación.
TEST_CASE("ArbolBinario_buscar_raiz")
{
   DatosArbol* datos = new DatosArbol();
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   datos->llenar(arbol);
   int comparaciones = 0;
   CHECK(arbol->buscar("1710034065", comparaciones) == datos->obtener(0));
   CHECK(comparaciones == 1);
   delete arbol;
   delete datos;
}

// Verifica que una clave inexistente devuelva nullptr tras recorrer un solo camino:
// 0000000001 es menor que todas, así que baja por la izquierda: 1710, 0926, 0502, 0104 (4).
TEST_CASE("ArbolBinario_buscar_inexistente")
{
   DatosArbol* datos = new DatosArbol();
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   datos->llenar(arbol);
   int comparaciones = 0;
   CHECK(arbol->buscar("0000000001", comparaciones) == nullptr);
   CHECK(comparaciones == 4);
   delete arbol;
   delete datos;
}

// ---------------------------------------------------------------------
// eliminar (los tres casos)
// ---------------------------------------------------------------------

// Caso 1: eliminar una hoja (0104553219). El resto del árbol no cambia.
TEST_CASE("ArbolBinario_eliminar_hoja")
{
   DatosArbol* datos = new DatosArbol();
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   datos->llenar(arbol);
   CHECK(arbol->eliminar("0104553219"));
   CHECK(arbol->getTamanio() == 6);
   CHECK(arbol->buscar("0104553219") == nullptr);
   CHECK(arbol->preorden() == "1710034065 0926687856 0502341175 1309876546 2401178906 1804129532");
   delete arbol;
   delete datos;
}

// Caso 2: eliminar un nodo con un solo hijo (0502341175): su hijo 0104553219 sube a su lugar.
TEST_CASE("ArbolBinario_eliminar_unHijo")
{
   DatosArbol* datos = new DatosArbol();
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   datos->llenar(arbol);
   CHECK(arbol->eliminar("0502341175"));
   CHECK(arbol->getTamanio() == 6);
   CHECK(arbol->preorden() == "1710034065 0926687856 0104553219 1309876546 2401178906 1804129532");
   CHECK(arbol->inorden() == "0104553219 0926687856 1309876546 1710034065 1804129532 2401178906");
   delete arbol;
   delete datos;
}

// Caso 3: eliminar la raíz, que tiene dos hijos. Sube su sucesor inorden, el menor del
// subárbol derecho (1804129532), y el inorden sigue ordenado.
TEST_CASE("ArbolBinario_eliminar_raizDosHijos")
{
   DatosArbol* datos = new DatosArbol();
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   datos->llenar(arbol);
   CHECK(arbol->eliminar("1710034065"));
   CHECK(arbol->getTamanio() == 6);
   CHECK(arbol->preorden() == "1804129532 0926687856 0502341175 0104553219 1309876546 2401178906");
   CHECK(arbol->inorden() == "0104553219 0502341175 0926687856 1309876546 1804129532 2401178906");
   CHECK(arbol->buscar("1804129532") == datos->obtener(5));   // sigue apuntando al mismo objeto
   delete arbol;
   delete datos;
}

// Verifica que eliminar una clave inexistente devuelva false y no cambie el árbol.
TEST_CASE("ArbolBinario_eliminar_inexistente")
{
   DatosArbol* datos = new DatosArbol();
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   datos->llenar(arbol);
   CHECK_FALSE(arbol->eliminar("0000000001"));
   CHECK(arbol->getTamanio() == 7);
   CHECK(arbol->preorden() == "1710034065 0926687856 0502341175 0104553219 1309876546 2401178906 1804129532");
   delete arbol;
   delete datos;
}

// Verifica eliminar el único elemento: el árbol vuelve a quedar vacío.
TEST_CASE("ArbolBinario_eliminar_unicoElemento")
{
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   ElementoPrueba* elemento = new ElementoPrueba("1710034065");
   arbol->insertar(elemento);
   CHECK(arbol->eliminar("1710034065"));
   CHECK(arbol->estaVacio());
   CHECK(arbol->getTamanio() == 0);
   delete arbol;
   delete elemento;
}

// Verifica que eliminar no libere el dato: el árbol solo libera su nodo (índice sin dueño).
TEST_CASE("ArbolBinario_eliminar_noLiberaDato")
{
   DatosArbol* datos = new DatosArbol();
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   datos->llenar(arbol);
   int vivosAntes = ElementoPrueba::getVivos();
   arbol->eliminar("1710034065");
   arbol->eliminar("0104553219");
   CHECK(ElementoPrueba::getVivos() == vivosAntes);
   delete arbol;
   delete datos;
}

// ---------------------------------------------------------------------
// Destructor
// ---------------------------------------------------------------------

// Verifica que destruir el árbol lleno no cambie el contador de objetos vivos: libera sus
// nodos, pero los datos siguen siendo de quien los creó (decisión 32).
TEST_CASE("ArbolBinario_destructor_noLiberaDatos")
{
   int vivosInicio = ElementoPrueba::getVivos();
   DatosArbol* datos = new DatosArbol();
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   datos->llenar(arbol);
   int vivosAntes = ElementoPrueba::getVivos();
   CHECK_NOTHROW(delete arbol);
   CHECK(ElementoPrueba::getVivos() == vivosAntes);
   delete datos;
   CHECK(ElementoPrueba::getVivos() == vivosInicio);   // la prueba sí los liberó
}

// ---------------------------------------------------------------------
// Datos para dibujar (decisión 51) y ramas ASCII (decisión 52)
// ---------------------------------------------------------------------

// Verifica la altura: 0 sin nodos, 1 con la raíz y 4 con las 7 cédulas (la rama más larga es
// 1710 - 0926 - 0502 - 0104).
TEST_CASE("ArbolBinario_getAltura_casos")
{
   DatosArbol* datos = new DatosArbol();
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   CHECK(arbol->getAltura() == 0);
   arbol->insertar(datos->obtener(0));
   CHECK(arbol->getAltura() == 1);
   datos->llenar(arbol);   // la raíz repetida se ignora
   CHECK(arbol->getAltura() == 4);
   delete arbol;
   delete datos;
}

// Verifica los datos para dibujar las 7 cédulas: salen en inorden, con su nivel y la posición de su padre.
TEST_CASE("ArbolBinario_obtenerNodos_sieteCedulas")
{
   DatosArbol* datos = new DatosArbol();
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   datos->llenar(arbol);
   std::string* claves = new std::string[7];
   int* niveles = new int[7];
   int* padres = new int[7];
   arbol->obtenerNodos(claves, niveles, padres);

   std::string clavesEsperadas[7] = {"0104553219", "0502341175", "0926687856", "1309876546",
                                     "1710034065", "1804129532", "2401178906"};
   int nivelesEsperados[7] = {3, 2, 1, 2, 0, 2, 1};
   int padresEsperados[7] = {1, 2, 4, 2, -1, 6, 4};   // -1: la raíz, en la posición 4
   for (int i = 0; i < 7; i++)
   {
      CHECK(*(claves + i) == *(clavesEsperadas + i));
      CHECK(*(niveles + i) == *(nivelesEsperados + i));
      CHECK(*(padres + i) == *(padresEsperados + i));
   }
   delete[] claves;
   delete[] niveles;
   delete[] padres;
   delete arbol;
   delete datos;
}

// Verifica que con el árbol vacío no se escriba nada: los arreglos pueden ser nullptr.
TEST_CASE("ArbolBinario_obtenerNodos_vacio")
{
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   CHECK_NOTHROW(arbol->obtenerNodos(nullptr, nullptr, nullptr));
   delete arbol;
}

// Verifica que con ramas ASCII la forma del dibujo sea la misma que con ramas Unicode.
TEST_CASE("ArbolBinario_imprimir_ramasAscii")
{
   DatosArbol* datos = new DatosArbol();
   ArbolBinario<ElementoPrueba>* arbol = new ArbolBinario<ElementoPrueba>();
   datos->llenar(arbol);
   std::string impreso;
   {
      CapturaSalidaArbol captura;
      arbol->imprimir(false);
      impreso = captura.texto();
   }
   CHECK(impreso == "1710034065\n"
                    "|-- (izq) 0926687856\n"
                    "|   |-- (izq) 0502341175\n"
                    "|   |   `-- (izq) 0104553219\n"
                    "|   `-- (der) 1309876546\n"
                    "`-- (der) 2401178906\n"
                    "    `-- (izq) 1804129532\n");
   delete arbol;
   delete datos;
}
