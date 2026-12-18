// Archivo: test_Trie.cpp
// Pruebas de unidad de la clase Trie<T> (trie de dígitos con ordenamiento radix).
// Se usa ElementoPrueba como dato: su contador de objetos vivos permite comprobar que el
// trie es un índice sin dueño (nunca libera los datos, decisión 32).

#include "doctest.h"
#include "Trie.h"
#include "ElementoPrueba.h"
#include <iostream>
#include <sstream>
#include <string>

// Clase auxiliar de prueba que redirige std::cout a un buffer mientras existe.
class CapturaSalidaTrie
{
public:
   // Guarda el buffer original de std::cout y lo reemplaza por el interno.
   CapturaSalidaTrie() : original(std::cout.rdbuf(buffer.rdbuf())) {}

   // Devuelve std::cout a su buffer original.
   ~CapturaSalidaTrie()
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

// Clase auxiliar de prueba: crea los 7 elementos de las cédulas de la sección 18.4 (en el orden
// de registro) y los libera al destruirse. La prueba es su dueña, no el trie.
class DatosTrie
{
public:
   // Crea los 7 elementos y el arreglo que los guarda.
   DatosTrie() : elementos(new ElementoPrueba*[7])
   {
      std::string cedulas[7] = {"1710034065", "0926687856", "2401178906", "0502341175",
                                "1309876546", "1804129532", "0104553219"};
      for (int i = 0; i < 7; i++)
      {
         *(elementos + i) = new ElementoPrueba(*(cedulas + i));
      }
   }

   // Libera los 7 elementos y el arreglo.
   ~DatosTrie()
   {
      for (int i = 0; i < 7; i++)
      {
         delete *(elementos + i);
      }
      delete[] elementos;
   }

   // Copia bloqueada: se liberarían dos veces los mismos elementos.
   DatosTrie(const DatosTrie&) = delete;
   DatosTrie& operator=(const DatosTrie&) = delete;

   // Inserta los 7 elementos en el trie.
   void llenar(Trie<ElementoPrueba>* trie)
   {
      for (int i = 0; i < 7; i++)
      {
         trie->insertar(*(elementos + i));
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

// Une las claves de un arreglo ordenado en un texto separado por espacios, para compararlo.
class TextoOrdenado
{
public:
   // Recibe el arreglo que llenó ordenar y cuántos elementos tiene.
   static std::string unir(ElementoPrueba** arreglo, int n)
   {
      std::string texto;
      for (int i = 0; i < n; i++)
      {
         if (i > 0)
         {
            texto += " ";
         }
         texto += (*(arreglo + i))->getClave();
      }
      return texto;
   }
};

// ---------------------------------------------------------------------
// Trie vacío
// ---------------------------------------------------------------------

// Verifica que un trie nuevo no tenga claves: cantidad 0, buscar nullptr y ordenar deja n = 0.
TEST_CASE("Trie_constructor_vacio")
{
   Trie<ElementoPrueba>* trie = new Trie<ElementoPrueba>();
   CHECK(trie->getCantidad() == 0);
   CHECK(trie->buscar("1710034065") == nullptr);
   ElementoPrueba** salida = new ElementoPrueba*[1];
   int n = -1;
   trie->ordenar(salida, n);
   CHECK(n == 0);
   delete[] salida;
   delete trie;
}

// Verifica que ordenar con salida nula no escriba nada y deje n en 0.
TEST_CASE("Trie_ordenar_salidaNula")
{
   DatosTrie* datos = new DatosTrie();
   Trie<ElementoPrueba>* trie = new Trie<ElementoPrueba>();
   datos->llenar(trie);
   int n = -1;
   trie->ordenar(nullptr, n);
   CHECK(n == 0);
   delete trie;
   delete datos;
}

// Verifica que imprimir un trie vacío lo avise.
TEST_CASE("Trie_imprimir_vacio")
{
   Trie<ElementoPrueba>* trie = new Trie<ElementoPrueba>();
   std::string impreso;
   {
      CapturaSalidaTrie captura;
      trie->imprimir();
      impreso = captura.texto();
   }
   CHECK(impreso == "(trie vacío)\n");
   delete trie;
}

// ---------------------------------------------------------------------
// insertar
// ---------------------------------------------------------------------

// Verifica los rechazos: nullptr, clave vacía, clave con una letra y clave repetida.
// En ninguno cambia la cantidad.
TEST_CASE("Trie_insertar_invalidos")
{
   Trie<ElementoPrueba>* trie = new Trie<ElementoPrueba>();
   ElementoPrueba* vacia = new ElementoPrueba("");
   ElementoPrueba* conLetra = new ElementoPrueba("17100340A5");
   ElementoPrueba* valida = new ElementoPrueba("1710034065");
   ElementoPrueba* repetida = new ElementoPrueba("1710034065");

   CHECK_FALSE(trie->insertar(nullptr));
   CHECK_FALSE(trie->insertar(vacia));
   CHECK_FALSE(trie->insertar(conLetra));
   CHECK(trie->getCantidad() == 0);
   CHECK(trie->insertar(valida));
   CHECK_FALSE(trie->insertar(repetida));
   CHECK(trie->getCantidad() == 1);
   CHECK(trie->buscar("1710034065") == valida);   // se conserva la primera

   delete trie;
   delete vacia;
   delete conLetra;
   delete valida;
   delete repetida;
}

// Verifica que una clave con letra se rechace sin dejar un camino a medias: después de
// rechazar "17100340A5", el prefijo "17100340" no existe en el trie (imprime vacío).
TEST_CASE("Trie_insertar_conLetraNoDejaCamino")
{
   Trie<ElementoPrueba>* trie = new Trie<ElementoPrueba>();
   ElementoPrueba* conLetra = new ElementoPrueba("17100340A5");
   trie->insertar(conLetra);
   std::string impreso;
   {
      CapturaSalidaTrie captura;
      trie->imprimir();
      impreso = captura.texto();
   }
   CHECK(impreso == "(trie vacío)\n");
   delete trie;
   delete conLetra;
}

// Verifica un trie con una sola cédula: se encuentra, se ordena (n = 1) y se dibuja en una línea.
TEST_CASE("Trie_insertar_unaCedula")
{
   Trie<ElementoPrueba>* trie = new Trie<ElementoPrueba>();
   ElementoPrueba* elemento = new ElementoPrueba("1710034065");
   CHECK(trie->insertar(elemento));
   CHECK(trie->buscar("1710034065") == elemento);

   ElementoPrueba** salida = new ElementoPrueba*[1];
   int n = 0;
   trie->ordenar(salida, n);
   CHECK(n == 1);
   CHECK(*salida == elemento);
   delete[] salida;

   std::string impreso;
   {
      CapturaSalidaTrie captura;
      trie->imprimir();
      impreso = captura.texto();
   }
   CHECK(impreso == "(raíz)\n└── 1710034065 → 1710034065\n");
   delete trie;
   delete elemento;
}

// ---------------------------------------------------------------------
// ordenar (radix MSD) con las 7 cédulas
// ---------------------------------------------------------------------

// Verifica que las 7 cédulas, insertadas en orden de registro, salgan ordenadas de menor a mayor.
TEST_CASE("Trie_ordenar_sieteCedulas")
{
   DatosTrie* datos = new DatosTrie();
   Trie<ElementoPrueba>* trie = new Trie<ElementoPrueba>();
   datos->llenar(trie);
   CHECK(trie->getCantidad() == 7);

   ElementoPrueba** salida = new ElementoPrueba*[7];
   int n = 0;
   trie->ordenar(salida, n);
   CHECK(n == 7);
   CHECK(TextoOrdenado::unir(salida, n) ==
         "0104553219 0502341175 0926687856 1309876546 1710034065 1804129532 2401178906");
   delete[] salida;   // solo el arreglo: los elementos son de DatosTrie
   delete trie;
   delete datos;
}

// Verifica el dibujo: los caminos sin bifurcación se juntan y se muestra cada cédula completa.
TEST_CASE("Trie_imprimir_sieteCedulas")
{
   DatosTrie* datos = new DatosTrie();
   Trie<ElementoPrueba>* trie = new Trie<ElementoPrueba>();
   datos->llenar(trie);
   std::string impreso;
   {
      CapturaSalidaTrie captura;
      trie->imprimir();
      impreso = captura.texto();
   }
   CHECK(impreso == "(raíz)\n"
                    "├── 0\n"
                    "│   ├── 104553219 → 0104553219\n"
                    "│   ├── 502341175 → 0502341175\n"
                    "│   └── 926687856 → 0926687856\n"
                    "├── 1\n"
                    "│   ├── 309876546 → 1309876546\n"
                    "│   ├── 710034065 → 1710034065\n"
                    "│   └── 804129532 → 1804129532\n"
                    "└── 2401178906 → 2401178906\n");
   delete trie;
   delete datos;
}

// ---------------------------------------------------------------------
// buscar
// ---------------------------------------------------------------------

// Verifica que una cédula guardada se encuentre y devuelva el mismo objeto.
TEST_CASE("Trie_buscar_exacta")
{
   DatosTrie* datos = new DatosTrie();
   Trie<ElementoPrueba>* trie = new Trie<ElementoPrueba>();
   datos->llenar(trie);
   CHECK(trie->buscar("1804129532") == datos->obtener(5));
   CHECK(trie->buscar("0104553219") == datos->obtener(6));
   delete trie;
   delete datos;
}

// Verifica que un prefijo de una cédula guardada no cuente como clave.
TEST_CASE("Trie_buscar_prefijo")
{
   DatosTrie* datos = new DatosTrie();
   Trie<ElementoPrueba>* trie = new Trie<ElementoPrueba>();
   datos->llenar(trie);
   CHECK(trie->buscar("17100") == nullptr);
   delete trie;
   delete datos;
}

// Verifica que una cédula no guardada, una vacía y una con letras devuelvan nullptr.
TEST_CASE("Trie_buscar_inexistente")
{
   DatosTrie* datos = new DatosTrie();
   Trie<ElementoPrueba>* trie = new Trie<ElementoPrueba>();
   datos->llenar(trie);
   CHECK(trie->buscar("1710034066") == nullptr);   // comparte el camino hasta el último dígito
   CHECK(trie->buscar("") == nullptr);
   CHECK(trie->buscar("17100340A5") == nullptr);
   delete trie;
   delete datos;
}

// ---------------------------------------------------------------------
// Destructor
// ---------------------------------------------------------------------

// Verifica que destruir el trie lleno no libere los datos (índice sin dueño).
TEST_CASE("Trie_destructor_noLiberaDatos")
{
   int vivosInicio = ElementoPrueba::getVivos();
   DatosTrie* datos = new DatosTrie();
   Trie<ElementoPrueba>* trie = new Trie<ElementoPrueba>();
   datos->llenar(trie);
   int vivosAntes = ElementoPrueba::getVivos();
   CHECK_NOTHROW(delete trie);
   CHECK(ElementoPrueba::getVivos() == vivosAntes);
   delete datos;
   CHECK(ElementoPrueba::getVivos() == vivosInicio);
}
