// Archivo: Teclado.cpp
// Contiene la implementación de la clase Teclado (hito 21, decisión 63): lectura tecla por tecla de dígitos,
// opciones y respuestas s/n, con el motivo de cada tecla rechazada junto al campo. Todo campo se confirma con Enter.
// <conio.h> (_getch) y <io.h> (_isatty) solo existen en Windows y solo se incluyen aquí; en otros sistemas
// la lectura es siempre por líneas con getline.

#include "Teclado.h"
#include "Validador.h"
#include <iostream>
#ifdef _WIN32
#include <conio.h>   // _getch: lee una tecla sin esperar Enter y sin mostrarla
#include <io.h>      // _isatty: dice si la entrada estándar es una consola o un archivo
#include <cstdio>    // _fileno y stdin: el número de archivo de la entrada estándar, para _isatty
#endif

// Al empezar el programa la entrada todavía no se terminó
bool Teclado::terminada = false;

// Códigos de los tipos de campo (los usan las pruebas para llamar a revisarTecla)
int Teclado::getCampoDigitos(void)
{
   return CAMPO_DIGITOS;
}

int Teclado::getCampoOpcion(void)
{
   return CAMPO_OPCION;
}

int Teclado::getCampoSiNo(void)
{
   return CAMPO_SI_NO;
}

// Decide si una tecla se acepta. No lee ni escribe nada: por eso se puede probar con doctest.
std::string Teclado::revisarTecla(int tecla, std::string texto, int campo, int minimo, int maximo)
{
   // Solo las teclas de un byte (0 a 127) pueden ser dígitos o letras; las especiales (256 + código) y los
   // bytes de las letras con tilde nunca se aceptan en estos campos
   bool comun = tecla > 0 && tecla < 128;
   std::string comoTexto = comun ? std::string(1, static_cast<char>(tecla)) : "";
   // La regex de validarOpcionMenu acepta un solo carácter solo si es un dígito del 0 al 9, así que sirve para
   // saber si la tecla es un dígito sin armar otra regex fuera de Validador (regla 9)
   bool esDigito = comun && Validador::validarOpcionMenu(comoTexto);
   int escritos = static_cast<int>(texto.size());

   // Retroceso es igual en los tres campos: se acepta si hay algo escrito
   if (tecla == TECLA_RETROCESO)
   {
      return (escritos > 0) ? "" : "nada que borrar";
   }

   if (campo == CAMPO_DIGITOS)
   {
      if (tecla == TECLA_ENTER)
      {
         // Enter solo confirma un número completo; si no, se dice cuántos dígitos faltan
         int faltan = maximo - escritos;
         if (faltan <= 0)
         {
            return "";
         }
         return (faltan == 1) ? "falta 1 dígito" : "faltan " + std::to_string(faltan) + " dígitos";
      }
      if (!esDigito)
      {
         return "solo dígitos";
      }
      // Un dígito se acepta mientras no se haya llegado a la cantidad pedida
      if (escritos >= maximo)
      {
         return "máximo " + std::to_string(maximo) + " dígitos";
      }
      return "";
   }

   // Opción y s/n son campos de una sola tecla que se confirma con Enter
   if (campo == CAMPO_OPCION || campo == CAMPO_SI_NO)
   {
      std::string rango = (campo == CAMPO_OPCION)
                             ? "entre " + std::to_string(minimo) + " y " + std::to_string(maximo)
                             : "s o n";
      if (escritos > 0)
      {
         // Ya hay una tecla elegida: solo queda confirmarla con Enter o borrarla con Retroceso (arriba)
         return (tecla == TECLA_ENTER) ? "" : "presione Enter o Retroceso";
      }
      if (tecla == TECLA_ENTER)
      {
         // Enter con el campo vacío: todavía no se eligió nada
         return (campo == CAMPO_OPCION) ? "elija una opción " + rango : "elija s o n";
      }
      if (campo == CAMPO_OPCION)
      {
         if (esDigito)
         {
            int valor = tecla - '0';   // '0' a '9' son códigos seguidos: restar '0' da el número
            if (valor >= minimo && valor <= maximo)
            {
               return "";
            }
         }
         return "opción " + rango;
      }
      // validarSiNo acepta exactamente s, S, n o N
      if (comun && Validador::validarSiNo(comoTexto))
      {
         return "";
      }
      return "solo s o n";
   }

   return "campo desconocido";   // no debería ocurrir: los tres campos se cubren arriba
}

// Lee los dígitos de un número de 'cantidad' cifras (cédula: 10, NRC: 5).
std::string Teclado::leerDigitos(int cantidad)
{
   std::string escrito;
   if (!leerCampo(CAMPO_DIGITOS, 0, cantidad, escrito))
   {
      return "";   // se terminó la entrada
   }
   return escrito;
}

// Lee una opción de una tecla entre minimo y maximo, confirmada con Enter.
int Teclado::leerOpcion(int minimo, int maximo)
{
   std::string escrito;
   if (!leerCampo(CAMPO_OPCION, minimo, maximo, escrito))
   {
      return -1;
   }
   return escrito[0] - '0';   // revisarTecla garantizó un solo dígito dentro del rango
}

// Lee una respuesta s/n, confirmada con Enter.
bool Teclado::leerSiNo(void)
{
   std::string escrito;
   if (!leerCampo(CAMPO_SI_NO, 0, 0, escrito))
   {
      return false;
   }
   return escrito == "s" || escrito == "S";
}

// Elige la forma de leer según lo que sea la entrada estándar.
bool Teclado::leerCampo(int campo, int minimo, int maximo, std::string& escrito)
{
   if (terminada)
   {
      return false;   // la entrada ya se terminó antes: no se lee nada más
   }
   if (esConsola())
   {
      return leerCampoConsola(campo, minimo, maximo, escrito);
   }
   return leerCampoLineas(campo, minimo, maximo, escrito);
}

// Lectura tecla por tecla en la consola.
bool Teclado::leerCampoConsola(int campo, int minimo, int maximo, std::string& escrito)
{
   escrito = "";
   std::string motivo;   // motivo que está a la vista; "" si no hay ninguno
   while (true)
   {
      int tecla = leerTecla();
      if (tecla == TECLA_CTRL_C)
      {
         cambiarMotivo(motivo, "");
         terminada = true;   // Ctrl+C termina la entrada, como el fin de archivo
         std::cout << std::endl;
         return false;
      }

      std::string rechazo = revisarTecla(tecla, escrito, campo, minimo, maximo);
      if (!rechazo.empty())
      {
         // Tecla rechazada: no se escribe nada en el campo. Si el motivo es el mismo que ya se ve, no se toca
         // la pantalla (así no parpadea al presionar varias veces la misma tecla); si cambió, se reemplaza
         if (rechazo != motivo)
         {
            cambiarMotivo(motivo, rechazo);
            motivo = rechazo;
         }
         continue;
      }

      // Tecla aceptada: primero desaparece el motivo, y el cursor queda justo después de lo escrito
      if (!motivo.empty())
      {
         cambiarMotivo(motivo, "");
         motivo = "";
      }
      if (tecla == TECLA_ENTER)
      {
         std::cout << std::endl;   // campo confirmado: se baja de línea y se entrega
         return true;
      }
      if (tecla == TECLA_RETROCESO)
      {
         // "\b \b": retrocede una columna, tapa el carácter con un espacio y vuelve a retroceder
         std::cout << "\b \b" << std::flush;
         escrito.erase(escrito.size() - 1);
         continue;
      }
      // Dígito, opción o s/n aceptado: se muestra y se agrega
      escrito += static_cast<char>(tecla);
      std::cout << static_cast<char>(tecla) << std::flush;
   }
}

// Lectura por líneas cuando la entrada es un archivo o una tubería.
bool Teclado::leerCampoLineas(int campo, int minimo, int maximo, std::string& escrito)
{
   while (true)
   {
      std::string linea;
      if (!std::getline(std::cin, linea))
      {
         terminada = true;   // fin de archivo: las próximas lecturas también devuelven «se terminó»
         return false;
      }
      // Cada carácter se revisa como una tecla, con lo aceptado hasta ese momento; el primer rechazo descarta la línea
      escrito = "";
      std::string motivo;
      for (std::size_t i = 0; i < linea.size() && motivo.empty(); i++)
      {
         motivo = revisarTecla(static_cast<unsigned char>(linea[i]), escrito, campo, minimo, maximo);
         if (motivo.empty())
         {
            escrito += linea[i];
         }
      }
      // El final de la línea es el Enter: confirma solo si el campo está completo
      if (motivo.empty())
      {
         motivo = revisarTecla(TECLA_ENTER, escrito, campo, minimo, maximo);
      }
      if (motivo.empty())
      {
         return true;
      }
      std::cout << "Dato no válido (" << motivo << "). Escriba de nuevo: ";
   }
}

// Devuelve true si la entrada estándar es una consola.
bool Teclado::esConsola(void)
{
#ifdef _WIN32
   // _fileno(stdin) es el número de archivo de la entrada estándar; _isatty da distinto de 0 si es una consola
   // y 0 si es un archivo o una tubería (por ejemplo: programa.exe < datos.txt)
   return _isatty(_fileno(stdin)) != 0;
#else
   return false;   // sin <conio.h> no se puede leer tecla por tecla: siempre por líneas
#endif
}

// Espera una tecla de la consola.
int Teclado::leerTecla(void)
{
   // Lo que se escribió antes (la pregunta del menú, los dígitos) debe verse antes de esperar
   std::cout << std::flush;
#ifdef _WIN32
   int tecla = _getch();
   // Las flechas y las teclas de función llegan en dos partes: primero 0 o 224 y luego su código.
   // Se lee la segunda parte y se marca como especial para que nunca se confunda con un carácter
   if (tecla == 0 || tecla == 224)
   {
      return TECLA_ESPECIAL + _getch();
   }
   return tecla;
#else
   return TECLA_CTRL_C;   // no se llega aquí: fuera de Windows esConsola es false
#endif
}

// Columnas que ocupa un texto UTF-8: cada carácter empieza en un byte que no es de continuación (10xxxxxx).
int Teclado::columnas(std::string texto)
{
   int total = 0;
   for (std::size_t i = 0; i < texto.size(); i++)
   {
      // 0xC0 separa los dos bits altos; 0x80 (10xxxxxx) marca los bytes que continúan una letra con tilde
      if ((static_cast<unsigned char>(texto[i]) & 0xC0) != 0x80)
      {
         total++;
      }
   }
   return total;
}

// Reemplaza el motivo visible por otro (o por nada) sin mover lo escrito.
void Teclado::cambiarMotivo(std::string anterior, std::string nuevo)
{
   // Cada motivo se muestra como "  (motivo)": dos espacios lo separan de lo escrito
   std::string avisoNuevo = nuevo.empty() ? "" : "  (" + nuevo + ")";
   int anchoAnterior = anterior.empty() ? 0 : columnas("  (" + anterior + ")");
   int anchoNuevo = columnas(avisoNuevo);

   // Se escribe el nuevo encima del anterior y, si el anterior era más largo, se tapa lo que sobra con espacios
   std::cout << avisoNuevo;
   int ocupado = anchoNuevo;
   for (int i = anchoNuevo; i < anchoAnterior; i++)
   {
      std::cout << ' ';
      ocupado++;
   }
   // Cada \b retrocede una columna sin borrar: el cursor vuelve justo después del último carácter válido
   for (int i = 0; i < ocupado; i++)
   {
      std::cout << '\b';
   }
   std::cout << std::flush;
}
