// Archivo: TablaHashCerrada.cpp
// Contiene la implementación de la clase TablaHashCerrada (hash cerrado = direccionamiento
// abierto con sondeo lineal). Los arreglos se recorren con aritmética de punteros: *(arreglo + i).

#include "TablaHashCerrada.h"
#include <iostream>
#include <iomanip>

// Crea la tabla con la capacidad pedida (11 si no es válida) y todas las casillas vacías.
TablaHashCerrada::TablaHashCerrada(int capacidadInicial)
   : claves(nullptr), valores(nullptr), estados(nullptr), capacidad(capacidadInicial),
     cantidad(0), sondeos(0)
{
   // Una capacidad 0 o negativa no sirve para calcular posiciones (no se puede dividir entre 0)
   if (capacidad < 1)
   {
      capacidad = 11;
   }
   crearArreglos();
}

// Los tres arreglos se crearon con new[], por eso se liberan con delete[].
TablaHashCerrada::~TablaHashCerrada()
{
   delete[] claves;
   delete[] valores;
   delete[] estados;
   claves = nullptr;
   valores = nullptr;
   estados = nullptr;
}

// Inserta con sondeo lineal: desde la casilla ideal avanza de una en una hasta hallar una libre.
bool TablaHashCerrada::insertar(std::string clave, std::string valor)
{
   // Una clave vacía no identifica nada
   if (clave.empty())
   {
      return false;
   }
   // No se permiten claves repetidas
   if (posicionDe(clave) != -1)
   {
      return false;
   }

   // Si con este elemento la carga pasaría de 0.7, las colisiones aumentan mucho:
   // primero se agranda la tabla. Se compara multiplicando para no usar decimales en la división
   if ((cantidad + 1) * 10 > capacidad * 7)
   {
      rehash();
   }

   // Sondeo lineal: se prueba la casilla ideal y, si está OCUPADA, la siguiente.
   // "% capacidad" hace que después de la última casilla se vuelva a la 0.
   // Una casilla BORRADA se puede reutilizar, porque ya se comprobó que la clave no existe
   int posicion = funcionHash(clave);
   sondeos = 0;
   while (true)
   {
      sondeos++;   // se revisa una casilla más
      if (*(estados + posicion) != OCUPADA)
      {
         *(claves + posicion) = clave;
         *(valores + posicion) = valor;
         *(estados + posicion) = OCUPADA;
         cantidad++;
         return true;
      }
      posicion = (posicion + 1) % capacidad;
   }
   // No se llega aquí: el rehash garantiza que siempre quede al menos una casilla libre
}

// Busca la clave y, si está, copia su valor.
bool TablaHashCerrada::buscar(std::string clave, std::string& valor) const
{
   int posicion = posicionDe(clave);
   if (posicion == -1)
   {
      return false;
   }
   valor = *(valores + posicion);
   return true;
}

// Marca la casilla como BORRADA en lugar de VACIA. Si se dejara VACIA, una clave que se guardó
// más adelante por una colisión con esta ya no se encontraría (la búsqueda se cortaría aquí).
bool TablaHashCerrada::quitar(std::string clave)
{
   int posicion = posicionDe(clave);
   if (posicion == -1)
   {
      return false;
   }
   *(estados + posicion) = BORRADA;
   *(claves + posicion) = "";    // se borran los textos para no mostrarlos por error
   *(valores + posicion) = "";
   cantidad--;
   return true;
}

// Hash polinómico (método de Horner), igual que el del hash abierto: cada letra multiplica lo
// acumulado por 31 y se suma. Se aplica % capacidad en cada paso para que el número no crezca.
// La letra se convierte a unsigned char para que las letras con tilde no den números negativos.
int TablaHashCerrada::funcionHash(std::string clave) const
{
   int valor = 0;
   for (std::string::size_type i = 0; i < clave.length(); i++)
   {
      valor = (valor * 31 + static_cast<unsigned char>(clave[i])) % capacidad;
   }
   return valor;
}

// Devuelve las casillas revisadas en la última operación.
int TablaHashCerrada::getSondeos(void) const
{
   return sondeos;
}

// Muestra solo las casillas ocupadas y al final las libres. Para cada clave dice si quedó en la casilla
// que calculó la función hash o si el sondeo lineal la movió por una colisión (paso 34b).
void TablaHashCerrada::mostrar(void) const
{
   for (int i = 0; i < capacidad; i++)
   {
      if (*(estados + i) == OCUPADA)
      {
         std::cout << "[" << std::setw(2) << std::setfill('0') << i << "] "
                   << *(claves + i) << " -> " << *(valores + i);
         int calculada = funcionHash(*(claves + i));   // casilla donde la función hash quería guardarla
         if (calculada == i)
         {
            std::cout << " (en su casilla)";
         }
         else
         {
            // Estaba ocupada: el sondeo avanzó de una en una hasta esta casilla libre
            std::cout << " (calculada: " << std::setw(2) << std::setfill('0') << calculada
                      << ", se movió por colisión)";
         }
         std::cout << std::setfill(' ') << std::endl;
      }
   }
   std::cout << "Casillas libres:";
   for (int i = 0; i < capacidad; i++)
   {
      if (*(estados + i) != OCUPADA)
      {
         std::cout << " " << std::setw(2) << std::setfill('0') << i << std::setfill(' ');
      }
   }
   std::cout << std::endl;
}

// Devuelve la cantidad de casillas.
int TablaHashCerrada::getCapacidad(void) const
{
   return capacidad;
}

// Devuelve la cantidad de claves guardadas.
int TablaHashCerrada::getCantidad(void) const
{
   return cantidad;
}

// Se convierte a double para que la división no se trunque.
double TablaHashCerrada::factorCarga(void) const
{
   return static_cast<double>(cantidad) / capacidad;
}

// ---------------------------------------------------------------------
// Métodos privados
// ---------------------------------------------------------------------

// Agranda los arreglos y reinserta las claves. Las posiciones cambian porque la función hash
// depende de la capacidad, por eso no se pueden copiar casilla por casilla.
void TablaHashCerrada::rehash(void)
{
   // Se guardan los arreglos viejos para recorrerlos después de crear los nuevos
   std::string* clavesViejas = claves;
   std::string* valoresViejos = valores;
   int* estadosViejos = estados;
   int capacidadVieja = capacidad;

   // Nueva capacidad: un primo mayor que el doble, para que las claves se repartan bien
   capacidad = siguientePrimo(capacidad * 2);
   crearArreglos();
   cantidad = 0;

   // Solo se reinsertan las OCUPADAS; las BORRADAS se descartan y la tabla queda limpia.
   // Con el doble de espacio la carga baja a menos de la mitad, así que no se vuelve a crecer
   for (int i = 0; i < capacidadVieja; i++)
   {
      if (*(estadosViejos + i) == OCUPADA)
      {
         insertar(*(clavesViejas + i), *(valoresViejos + i));
      }
   }

   // Se liberan los arreglos viejos (ya se copiaron sus datos)
   delete[] clavesViejas;
   delete[] valoresViejos;
   delete[] estadosViejos;
}

// Prueba los números siguientes hasta encontrar uno primo (sin divisores entre 2 y su raíz).
int TablaHashCerrada::siguientePrimo(int numero) const
{
   int candidato = numero + 1;
   while (true)
   {
      bool esPrimo = candidato >= 2;
      // Basta probar divisores hasta la raíz: si hubiera uno mayor, tendría pareja menor
      for (int divisor = 2; divisor * divisor <= candidato; divisor++)
      {
         if (candidato % divisor == 0)
         {
            esPrimo = false;
            break;
         }
      }
      if (esPrimo)
      {
         return candidato;
      }
      candidato++;
   }
}

// Sigue el mismo camino que usó insertar: desde la casilla ideal, de una en una.
// Se detiene al encontrar la clave o una casilla VACIA (ahí la clave nunca llegó).
// Las BORRADAS no detienen la búsqueda. Como mucho revisa todas las casillas una vez.
int TablaHashCerrada::posicionDe(std::string clave) const
{
   sondeos = 0;
   if (clave.empty())
   {
      return -1;
   }
   int posicion = funcionHash(clave);
   for (int i = 0; i < capacidad; i++)
   {
      sondeos++;   // se revisa una casilla más
      int estado = *(estados + posicion);
      if (estado == VACIA)
      {
         return -1;   // nunca se guardó nada aquí: la clave no está
      }
      if (estado == OCUPADA && *(claves + posicion) == clave)
      {
         return posicion;
      }
      posicion = (posicion + 1) % capacidad;   // OCUPADA con otra clave o BORRADA: se sigue
   }
   return -1;   // se dio la vuelta completa sin encontrarla
}

// Reserva los tres arreglos con la capacidad actual; las std::string nacen vacías.
void TablaHashCerrada::crearArreglos(void)
{
   claves = new std::string[capacidad];
   valores = new std::string[capacidad];
   estados = new int[capacidad];
   for (int i = 0; i < capacidad; i++)
   {
      *(estados + i) = VACIA;
   }
}
