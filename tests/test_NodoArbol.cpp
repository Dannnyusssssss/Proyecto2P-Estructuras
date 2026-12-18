// Archivo: test_NodoArbol.cpp
// Pruebas de unidad de la clase NodoArbol<T>: constructor, getters y setters.
// Se usa ElementoPrueba como dato para no depender de las clases del dominio.

#include "doctest.h"
#include "NodoArbol.h"
#include "ElementoPrueba.h"

// Verifica que un nodo nuevo guarde el dato y nazca como hoja (sin hijos).
TEST_CASE("NodoArbol_constructor_guardaDatoSinHijos")
{
   ElementoPrueba* elemento = new ElementoPrueba("A");
   NodoArbol<ElementoPrueba>* nodo = new NodoArbol<ElementoPrueba>(elemento);
   CHECK(nodo->getDato() == elemento);
   CHECK(nodo->getIzquierdo() == nullptr);
   CHECK(nodo->getDerecho() == nullptr);
   delete nodo;
   delete elemento;
}

// Verifica que se pueda crear un nodo con dato nulo: el nodo no exige dato.
TEST_CASE("NodoArbol_constructor_datoNulo")
{
   NodoArbol<ElementoPrueba>* nodo = new NodoArbol<ElementoPrueba>(nullptr);
   CHECK(nodo->getDato() == nullptr);
   delete nodo;
}

// Verifica que setDato reemplace el dato sin liberar el anterior (el nodo no es su dueño):
// el contador de objetos vivos no baja al cambiar el dato.
TEST_CASE("NodoArbol_setDato_noLiberaAnterior")
{
   int vivosAntes = ElementoPrueba::getVivos();
   ElementoPrueba* primero = new ElementoPrueba("A");
   ElementoPrueba* segundo = new ElementoPrueba("B");
   NodoArbol<ElementoPrueba>* nodo = new NodoArbol<ElementoPrueba>(primero);
   nodo->setDato(segundo);
   CHECK(nodo->getDato() == segundo);
   CHECK(ElementoPrueba::getVivos() == vivosAntes + 2);   // el primero sigue vivo
   delete nodo;
   delete primero;
   delete segundo;
}

// Verifica que setIzquierdo y setDerecho enlacen los hijos y que con nullptr se quiten.
TEST_CASE("NodoArbol_setHijos_enlazaYQuita")
{
   NodoArbol<ElementoPrueba>* padre = new NodoArbol<ElementoPrueba>(nullptr);
   NodoArbol<ElementoPrueba>* izquierdo = new NodoArbol<ElementoPrueba>(nullptr);
   NodoArbol<ElementoPrueba>* derecho = new NodoArbol<ElementoPrueba>(nullptr);

   padre->setIzquierdo(izquierdo);
   padre->setDerecho(derecho);
   CHECK(padre->getIzquierdo() == izquierdo);
   CHECK(padre->getDerecho() == derecho);

   // Quitar los enlaces no libera los nodos: por eso se liberan a mano abajo
   padre->setIzquierdo(nullptr);
   padre->setDerecho(nullptr);
   CHECK(padre->getIzquierdo() == nullptr);
   CHECK(padre->getDerecho() == nullptr);

   delete izquierdo;
   delete derecho;
   delete padre;
}
