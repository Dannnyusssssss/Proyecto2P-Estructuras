// Archivo: test_NodoTrie.cpp
// Pruebas de unidad de la clase NodoTrie<T>: constructor, hijos, fin de clave y dato.
// Se usa ElementoPrueba como dato para comprobar que el nodo no libera su dato.

#include "doctest.h"
#include "NodoTrie.h"
#include "ElementoPrueba.h"

// Verifica que un nodo nuevo tenga las 10 casillas vacías, no sea fin de clave y no tenga dato.
TEST_CASE("NodoTrie_constructor_vacio")
{
   NodoTrie<ElementoPrueba>* nodo = new NodoTrie<ElementoPrueba>();
   for (int i = 0; i < NodoTrie<ElementoPrueba>::getAlfabeto(); i++)
   {
      CHECK(nodo->getHijo(i) == nullptr);
   }
   CHECK_FALSE(nodo->getEsFin());
   CHECK(nodo->getDato() == nullptr);
   delete nodo;
}

// Verifica que getAlfabeto devuelva 10: hay un hijo posible por cada dígito decimal.
TEST_CASE("NodoTrie_getAlfabeto_diezDigitos")
{
   CHECK(NodoTrie<ElementoPrueba>::getAlfabeto() == 10);
}

// Verifica que getHijo con un índice fuera de 0 a 9 devuelva nullptr en vez de salirse del arreglo.
TEST_CASE("NodoTrie_getHijo_indiceInvalido")
{
   NodoTrie<ElementoPrueba>* nodo = new NodoTrie<ElementoPrueba>();
   CHECK(nodo->getHijo(-1) == nullptr);
   CHECK(nodo->getHijo(10) == nullptr);
   delete nodo;
}

// Verifica que setHijo enlace el hijo en su casilla (límites 0 y 9) y que el padre lo libere
// al destruirse (si no, habría fuga; el destructor no debe fallar).
TEST_CASE("NodoTrie_setHijo_enlazaYPadreLibera")
{
   NodoTrie<ElementoPrueba>* padre = new NodoTrie<ElementoPrueba>();
   NodoTrie<ElementoPrueba>* primero = new NodoTrie<ElementoPrueba>();
   NodoTrie<ElementoPrueba>* ultimo = new NodoTrie<ElementoPrueba>();
   padre->setHijo(0, primero);
   padre->setHijo(9, ultimo);
   CHECK(padre->getHijo(0) == primero);
   CHECK(padre->getHijo(9) == ultimo);
   CHECK(padre->getHijo(5) == nullptr);
   CHECK_NOTHROW(delete padre);   // libera también a primero y ultimo
}

// Verifica que setHijo con un índice inválido no haga nada (quien llamó conserva el nodo).
TEST_CASE("NodoTrie_setHijo_indiceInvalido")
{
   NodoTrie<ElementoPrueba>* padre = new NodoTrie<ElementoPrueba>();
   NodoTrie<ElementoPrueba>* hijo = new NodoTrie<ElementoPrueba>();
   padre->setHijo(10, hijo);
   padre->setHijo(-1, hijo);
   for (int i = 0; i < NodoTrie<ElementoPrueba>::getAlfabeto(); i++)
   {
      CHECK(padre->getHijo(i) == nullptr);
   }
   delete hijo;   // no quedó enlazado, así que lo libera la prueba
   delete padre;
}

// Verifica setEsFin y setDato, y que destruir el nodo no libere el dato.
TEST_CASE("NodoTrie_setDatoYEsFin_noLiberaDato")
{
   ElementoPrueba* elemento = new ElementoPrueba("1710034065");
   int vivosAntes = ElementoPrueba::getVivos();
   NodoTrie<ElementoPrueba>* nodo = new NodoTrie<ElementoPrueba>();
   nodo->setEsFin(true);
   nodo->setDato(elemento);
   CHECK(nodo->getEsFin());
   CHECK(nodo->getDato() == elemento);
   nodo->setEsFin(false);
   CHECK_FALSE(nodo->getEsFin());
   delete nodo;
   CHECK(ElementoPrueba::getVivos() == vivosAntes);   // el dato sigue vivo
   delete elemento;
}
