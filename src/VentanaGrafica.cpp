// Archivo: VentanaGrafica.cpp
// Contiene la implementación de la clase VentanaGrafica (decisiones 51, 52 y 54).
// Incluye <windows.h> (solo este archivo y Pantalla.cpp, regla 8). También usa <cstdlib> (system, para
// consultar la tarjeta gráfica) y <fstream> (para leer el archivo temporal con su nombre), autorizados
// solo aquí por la regla 8.
// Paso 46: las medidas en píxeles (letras, grosores, márgenes, tamaño mínimo) están pensadas para una pantalla
// normal de 96 puntos por pulgada y se escalan con los de la ventana, así se ven igual de nítidas y del mismo
// tamaño en una pantalla de alta resolución.
// La ventana solo dibuja: los datos le llegan ya extraídos del árbol y del grafo, y las posiciones y el
// tamaño de la letra los calculan los métodos static, que tienen pruebas de unidad.

#include "VentanaGrafica.h"
#include "Validador.h"
#include <iostream>
#include <cstdlib>   // para system(): consulta la tarjeta gráfica en Windows
#include <fstream>   // para leer tarjeta_grafica.tmp, el resultado de esa consulta

// Fuera de Windows no se incluye: solo hay consola
#ifdef _WIN32
// WIN32_LEAN_AND_MEAN deja fuera las partes de windows.h que no se usan y NOMINMAX evita que defina
// las macros min y max. La comprobación es por si el compilador ya las trae definidas
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

// Empieza en modo básico (hasta que detectarTarjeta diga otra cosa) y sin datos que dibujar.
VentanaGrafica::VentanaGrafica()
   : modoAvanzado(false), dibujoActual(DIBUJO_ARBOL), dpi(DPI_BASE), textos(nullptr), totalTextos(0),
     niveles(nullptr), padres(nullptr), clavesTrie(nullptr), altura(0), origenes(nullptr), destinos(nullptr),
     totalAristas(0), grupos(nullptr), nivelesBfs(nullptr), seleccionado(-1), camino(nullptr), totalCamino(0),
     buscada("")
{
   // Paso 46: se avisa antes de crear cualquier ventana, porque Windows solo lo toma en cuenta desde ese momento
   declararDpi();
}

// Los punteros de datos son de quien llamó a mostrarArbol o mostrarGrafo: aquí no se libera nada.
VentanaGrafica::~VentanaGrafica()
{
}

// Lee la tarjeta y con su nombre elige el modo.
std::string VentanaGrafica::detectarTarjeta(void)
{
   std::string tarjeta = leerTarjetaGrafica();
   modoAvanzado = esModoAvanzado(tarjeta);
   return tarjeta;
}

bool VentanaGrafica::getModoAvanzado(void) const
{
   return modoAvanzado;
}

void VentanaGrafica::setModoAvanzado(bool avanzado)
{
   modoAvanzado = avanzado;
}

// Guarda los punteros solo mientras la ventana está abierta y los deja en nullptr al volver,
// para que nunca queden apuntando a arreglos que quien llamó ya liberó.
void VentanaGrafica::mostrarArbol(const std::string* claves, const int* niveles, const int* padres, int total,
                                  int altura, const std::string* camino, int totalCamino, std::string buscada)
{
   if (total < 1)
   {
      return;   // árbol vacío: no hay nada que dibujar
   }
#ifdef _WIN32
   dibujoActual = DIBUJO_ARBOL;
   textos = claves;
   totalTextos = total;
   this->niveles = niveles;   // this-> distingue el atributo del parámetro del mismo nombre
   this->padres = padres;
   this->altura = altura;
   // Paso 48: el camino de la búsqueda (sin camino, totalCamino queda en 0 y no se resalta nada)
   this->camino = camino;
   this->totalCamino = (camino != nullptr && totalCamino > 0) ? totalCamino : 0;
   this->buscada = buscada;

   abrir();   // no vuelve hasta que se cierra la ventana

   textos = nullptr;
   totalTextos = 0;
   this->niveles = nullptr;
   this->padres = nullptr;
   this->altura = 0;
   this->camino = nullptr;
   this->totalCamino = 0;
   this->buscada = "";
#else
   // Fuera de Windows no hay ventana; se marcan como usados para no generar warnings
   (void)claves;
   (void)niveles;
   (void)padres;
   (void)altura;
   (void)camino;
   (void)totalCamino;
   (void)buscada;
#endif
}

// Agregado en el paso 45.
// Igual que mostrarArbol, con los datos del trie: los punteros solo valen mientras la ventana está abierta.
void VentanaGrafica::mostrarTrie(const std::string* etiquetas, const std::string* claves, const int* padres,
                                 int total)
{
   if (total < 1)
   {
      return;   // trie vacío: no hay nada que dibujar
   }
#ifdef _WIN32
   dibujoActual = DIBUJO_TRIE;
   textos = etiquetas;
   clavesTrie = claves;
   totalTextos = total;
   this->padres = padres;

   abrir();   // no vuelve hasta que se cierra la ventana

   textos = nullptr;
   clavesTrie = nullptr;
   totalTextos = 0;
   this->padres = nullptr;
#else
   // Fuera de Windows no hay ventana; se marcan como usados para no generar warnings
   (void)etiquetas;
   (void)claves;
   (void)padres;
#endif
}

// Igual que mostrarArbol, con los datos del grafo. La ventana siempre abre en la vista de grupos.
void VentanaGrafica::mostrarGrafo(const std::string* nombres, int totalVertices, const int* origenes,
                                  const int* destinos, int totalAristas, const int* grupos,
                                  const int* const* nivelesBfs)
{
   if (totalVertices < 1)
   {
      return;   // grafo vacío: no hay nada que dibujar
   }
#ifdef _WIN32
   dibujoActual = DIBUJO_GRAFO;
   textos = nombres;
   totalTextos = totalVertices;
   this->origenes = origenes;
   this->destinos = destinos;
   this->totalAristas = totalAristas;
   this->grupos = grupos;
   this->nivelesBfs = nivelesBfs;
   seleccionado = -1;   // sin vértice elegido: se ven los grupos

   abrir();

   textos = nullptr;
   totalTextos = 0;
   this->origenes = nullptr;
   this->destinos = nullptr;
   this->totalAristas = 0;
   this->grupos = nullptr;
   this->nivelesBfs = nullptr;
   seleccionado = -1;
#else
   (void)nombres;
   (void)origenes;
   (void)destinos;
   (void)totalAristas;
   (void)grupos;
   (void)nivelesBfs;
#endif
}

// Agregado en el paso 45 (paso 46: se llamaba columnasTrie).
// Dos pasadas sobre el preorden: la primera numera las hojas de arriba hacia abajo y la segunda, de atrás hacia
// adelante, le pasa a cada padre la primera y la última hoja de sus hijos (en preorden los hijos van después del
// padre, así que al llegar a un nodo ya se conocen todas sus hojas).
int VentanaGrafica::filasTrie(const int* padres, int total, int* medios)
{
   if (total < 1)
   {
      return 0;
   }
   // Arreglos auxiliares de este método: cuántos hijos tiene cada nodo y su primera y última hoja
   int* hijos = new int[total];
   int* primera = new int[total];
   int* ultima = new int[total];
   for (int i = 0; i < total; i++)
   {
      *(hijos + i) = 0;
   }
   for (int i = 0; i < total; i++)
   {
      if (*(padres + i) >= 0)
      {
         *(hijos + *(padres + i)) += 1;   // i es un hijo más de su padre
      }
   }

   // Primera pasada: las hojas reciben filas seguidas, en el orden del radix
   int hojas = 0;
   for (int i = 0; i < total; i++)
   {
      if (*(hijos + i) == 0)
      {
         *(primera + i) = hojas;
         *(ultima + i) = hojas;
         hojas++;
      }
      else
      {
         *(primera + i) = -1;   // todavía no se sabe: lo completan sus hijos en la segunda pasada
         *(ultima + i) = -1;
      }
   }

   // Segunda pasada, de atrás hacia adelante: cada nodo ya tiene sus hojas y se las pasa a su padre
   for (int i = total - 1; i >= 0; i--)
   {
      *(medios + i) = *(primera + i) + *(ultima + i);   // el doble del medio, para que sea entero
      int padre = *(padres + i);
      if (padre >= 0)
      {
         // La primera hoja del padre es la menor de las de sus hijos, y la última, la mayor
         if (*(primera + padre) == -1 || *(primera + i) < *(primera + padre))
         {
            *(primera + padre) = *(primera + i);
         }
         if (*(ultima + i) > *(ultima + padre))
         {
            *(ultima + padre) = *(ultima + i);
         }
      }
   }

   delete[] hijos;
   delete[] primera;
   delete[] ultima;
   return hojas;
}

// Agregado en el paso 46.
// Una sola pasada: en preorden el padre siempre va antes que sus hijos, así que su columna ya está calculada.
int VentanaGrafica::columnasTrie(const int* padres, int total, int* columnas)
{
   int usadas = 0;   // la columna más alta más uno
   for (int i = 0; i < total; i++)
   {
      int padre = *(padres + i);
      // La raíz (sin padre) va en la columna 0; los demás, una más que su padre
      *(columnas + i) = (padre < 0) ? 0 : *(columnas + padre) + 1;
      if (*(columnas + i) + 1 > usadas)
      {
         usadas = *(columnas + i) + 1;
      }
   }
   return usadas;
}

// Agregado en el paso 46.
// Regla de tres con redondeo: se suma la mitad de 96 antes de dividir para no cortar los decimales hacia abajo.
int VentanaGrafica::escalarPorDpi(int valor, int dpi)
{
   if (dpi < 1)
   {
      return valor;   // sin dato del monitor: la medida queda como está
   }
   return (valor * dpi + DPI_BASE / 2) / DPI_BASE;
}

// Agregado en el paso 39.
// Una cédula válida es un profesor; "NRC " (con espacio, que un aula no puede tener) marca un NRC.
int VentanaGrafica::columnaDe(std::string nombre)
{
   if (Validador::validarCedula(nombre))
   {
      return COLUMNA_PROFESOR;
   }
   if (nombre.size() > 4 && nombre.substr(0, 4) == "NRC ")
   {
      return COLUMNA_NRC;
   }
   return COLUMNA_AULA;   // lo demás son aulas (también las que llevan el prefijo "AULA-")
}

// Agregado en el paso 39.
// Usa las mismas medidas que dibujarCaja: media caja a lo ancho y nueve décimos de letra a lo alto.
bool VentanaGrafica::puntoEnCaja(int px, int py, int x, int y, int letra, int letras)
{
   int medioAncho = medioAnchoCaja(letra, letras);
   int medioAlto = letra * 9 / 10;
   // Dentro si la distancia al centro no pasa de la mitad de la caja en ninguna de las dos direcciones
   int dx = (px > x) ? px - x : x - px;
   int dy = (py > y) ? py - y : y - py;
   return dx <= medioAncho && dy <= medioAlto;
}

// Agregado en el paso 39.
// Ocho colores que se distinguen bien entre sí sobre el fondo claro; el número se arma igual que RGB.
unsigned long VentanaGrafica::colorGrupo(int grupo)
{
   if (grupo < 0)
   {
      return 170UL + 178UL * 256UL + 189UL * 65536UL;   // gris: sin grupo
   }
   // Rojo, verde y azul de cada color (arreglo simple de C++, no std::array)
   unsigned long rojo[8] = {46, 30, 142, 211, 22, 192, 52, 127};
   unsigned long verde[8] = {111, 130, 68, 84, 160, 57, 73, 140};
   unsigned long azul[8] = {204, 90, 173, 0, 133, 43, 94, 141};
   int i = grupo % 8;   // desde el grupo 8 se repiten
   return *(rojo + i) + *(verde + i) * 256UL + *(azul + i) * 65536UL;
}

// Agregado en el paso 48.
// Recorre el camino comparando textos; las claves de un árbol de búsqueda no se repiten, así que a lo sumo
// coincide una.
int VentanaGrafica::lugarEnCamino(std::string clave, const std::string* camino, int totalCamino)
{
   if (camino == nullptr)
   {
      return -1;   // sin búsqueda no hay camino
   }
   for (int k = 0; k < totalCamino; k++)
   {
      if (*(camino + k) == clave)
      {
         return k;
      }
   }
   return -1;   // la búsqueda no pasó por ese nodo
}

// Agregado en el paso 48.
// Arma el texto con el plural que corresponde, igual que los mensajes de la consola.
std::string VentanaGrafica::textoBusqueda(std::string buscada, int comparaciones, bool encontrada)
{
   return "Búsqueda de " + buscada + ": " + std::to_string(comparaciones) +
          (comparaciones == 1 ? " comparación" : " comparaciones") +
          (encontrada ? " (encontrada)" : " (no registrada)");
}

// Busca las tres marcas dentro del nombre, letra por letra en mayúsculas.
bool VentanaGrafica::esModoAvanzado(std::string tarjeta)
{
   // "NVIDIA GeForce" y "Nvidia" deben dar lo mismo. Conversión manual, sin <cctype> (regla 8)
   for (std::string::size_type i = 0; i < tarjeta.length(); i++)
   {
      if (tarjeta[i] >= 'a' && tarjeta[i] <= 'z')
      {
         tarjeta[i] = tarjeta[i] - ('a' - 'A');
      }
   }
   // find devuelve npos cuando el texto no contiene lo buscado
   return tarjeta.find("NVIDIA") != std::string::npos
       || tarjeta.find("AMD") != std::string::npos
       || tarjeta.find("RADEON") != std::string::npos;
}

// Con 4 partes en 800 píxeles, cada una mide 200 y sus centros son 100, 300, 500 y 700.
int VentanaGrafica::posicionEnArea(int indice, int total, int tamano, int margen)
{
   if (total < 1)
   {
      return tamano / 2;
   }
   int util = tamano - 2 * margen;
   // Se multiplica antes de dividir para no perder decimales; el centro de la parte i está
   // a (2i + 1) mitades de parte del comienzo
   return margen + (2 * indice + 1) * util / (2 * total);
}

// Calcula la letra que cabe a lo ancho y la que cabe a lo alto, y usa la menor de las dos.
int VentanaGrafica::tamanoLetra(int anchoCelda, int altoCelda, int letras, int dpi)
{
   // Cada letra ocupa de ancho unos 0.6 de su alto; se cuentan 2 más para el borde de la caja
   int porAncho = anchoCelda * 10 / (6 * (letras + 2));
   // La caja mide casi 2 letras de alto; con 3 queda espacio para ver las líneas
   int porAlto = altoCelda / 3;
   int letra = (porAncho < porAlto) ? porAncho : porAlto;

   // Menos de 8 píxeles no se lee y más de 22 no aporta nada (en una pantalla normal; paso 46: se escalan)
   int minima = escalarPorDpi(8, dpi);
   int maxima = escalarPorDpi(22, dpi);
   if (letra < minima)
   {
      return minima;
   }
   if (letra > maxima)
   {
      return maxima;
   }
   return letra;
}

// Agregado en el paso 34b. Igual que tamanoLetra, se usa la menor de las dos para que el título quepa
// a lo ancho y no ocupe demasiado a lo alto.
int VentanaGrafica::letraTitulo(int ancho, int alto, int letras, int dpi)
{
   if (letras < 1)
   {
      letras = 1;   // evita dividir para cero con un título vacío
   }
   // Cada letra ocupa de ancho unos 0.6 de su alto; se dejan 10 píxeles a cada lado (escalados, paso 46)
   int porAncho = (ancho - escalarPorDpi(20, dpi)) * 10 / (6 * letras);
   // Un veinteavo del alto: con 500 píxeles de alto, letra de 25 (se recorta a 24)
   int porAlto = alto / 20;
   int letra = (porAncho < porAlto) ? porAncho : porAlto;

   // Menos de 10 píxeles no se lee como título y más de 24 no aporta nada (escalados, paso 46)
   int minima = escalarPorDpi(10, dpi);
   int maxima = escalarPorDpi(24, dpi);
   if (letra < minima)
   {
      return minima;
   }
   if (letra > maxima)
   {
      return maxima;
   }
   return letra;
}

// Agregado en el paso 34b: la misma fórmula que usa dibujarCaja.
int VentanaGrafica::medioAnchoCaja(int letra, int letras)
{
   return (letras * letra * 6 / 10 + letra) / 2;
}

// Ejecuta la consulta, que deja su resultado en un archivo temporal, lo lee y lo borra.
std::string VentanaGrafica::leerTarjetaGrafica(void)
{
   std::string nombres;
#ifdef _WIN32
   // Las dos consultas piden el mismo dato a Windows; wmic es el respaldo porque las versiones nuevas
   // de Windows ya no lo traen. En ambas:
   //   "> archivo"  guarda el resultado en el temporal
   //   "2> nul"     oculta los mensajes de error
   //   "< nul"      evita que la consulta se lleve lo que el usuario escriba para el menú
   std::string consultas[2] = {
      "powershell -NoProfile -NonInteractive -Command \"(Get-CimInstance Win32_VideoController).Name\""
      " > tarjeta_grafica.tmp 2> nul < nul",
      "wmic path Win32_VideoController get Name > tarjeta_grafica.tmp 2> nul < nul"
   };

   // La segunda consulta solo se hace si la primera no dio ningún nombre
   for (int i = 0; i < 2 && nombres.empty(); i++)
   {
      system((*(consultas + i)).c_str());

      std::ifstream archivo("tarjeta_grafica.tmp");
      std::string linea;
      while (std::getline(archivo, linea))
      {
         // wmic escribe en UTF-16: cada letra lleva un byte 0 y el archivo empieza con los bytes FF FE.
         // Se copian solo los bytes que son texto, sin el '\r' del fin de línea de Windows
         std::string limpia;
         for (std::string::size_type j = 0; j < linea.length(); j++)
         {
            unsigned char byte = static_cast<unsigned char>(linea[j]);
            if (byte != 0 && byte != '\r' && byte < 0xFE)
            {
               limpia += linea[j];
            }
         }
         // Los espacios de relleno del final tampoco son parte del nombre
         while (!limpia.empty() && limpia[limpia.length() - 1] == ' ')
         {
            limpia.erase(limpia.length() - 1);
         }

         // "Name" es el título de la columna de wmic, no una tarjeta
         if (limpia.empty() || limpia == "Name")
         {
            continue;
         }
         if (!nombres.empty())
         {
            nombres += " / ";   // una laptop suele tener dos: la integrada y la dedicada
         }
         nombres += limpia;
      }
   }   // al terminar cada vuelta se cierra el archivo, antes de volver a usarlo o de borrarlo

   system("del tarjeta_grafica.tmp > nul 2> nul");
#endif
   return nombres;
}

// Agregado en el paso 46.
// Sin este aviso, Windows supone que el programa dibuja siempre para 96 puntos por pulgada y, en una pantalla
// con escala de 125 % o 150 %, estira la imagen ya dibujada: se ve borrosa. Con el aviso, la ventana recibe los
// píxeles reales y el programa escala sus medidas (escalar).
void VentanaGrafica::declararDpi(void)
{
#ifdef _WIN32
   // SetProcessDpiAwarenessContext solo existe desde Windows 10 (2017): se busca por su nombre en user32.dll en
   // vez de llamarla directo, porque si no existiera el programa ni siquiera abriría en un Windows anterior
   HMODULE user32 = GetModuleHandleW(L"user32.dll");
   FARPROC funcion = (user32 != nullptr) ? GetProcAddress(user32, "SetProcessDpiAwarenessContext") : nullptr;
   if (funcion != nullptr)
   {
      // GetProcAddress devuelve un puntero genérico; se convierte al tipo real de la función. El paso por
      // void (*)(void) es la forma que el compilador acepta sin aviso para cambiar el tipo de una función
      using TipoContexto = BOOL(WINAPI*)(DPI_AWARENESS_CONTEXT);
      TipoContexto declarar = reinterpret_cast<TipoContexto>(reinterpret_cast<void (*)(void)>(funcion));
      // PER_MONITOR_AWARE_V2: cada ventana sigue los puntos por pulgada de su monitor y Windows avisa con
      // WM_DPICHANGED cuando pasa a otro. Si ya se había avisado (segunda VentanaGrafica), falla sin efecto
      declarar(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
   }
   else
   {
      // Windows anterior: solo se puede avisar que se usa la resolución del monitor principal
      SetProcessDPIAware();
   }
#endif
}

// A partir de aquí, solo Windows: la ventana y el dibujo
#ifdef _WIN32

// Agregado en el paso 46.
// GetDpiForWindow también es de Windows 10, así que se busca igual que en declararDpi. Si no existe, se pregunta
// a la pantalla (LOGPIXELSX: puntos por pulgada a lo ancho), que da la resolución del monitor principal.
int VentanaGrafica::dpiDeVentana(void* ventana)
{
   HWND destino = static_cast<HWND>(ventana);
   HMODULE user32 = GetModuleHandleW(L"user32.dll");
   FARPROC funcion = (user32 != nullptr) ? GetProcAddress(user32, "GetDpiForWindow") : nullptr;
   if (funcion != nullptr)
   {
      using TipoDpiVentana = UINT(WINAPI*)(HWND);
      TipoDpiVentana consultar = reinterpret_cast<TipoDpiVentana>(reinterpret_cast<void (*)(void)>(funcion));
      int valor = static_cast<int>(consultar(destino));
      if (valor > 0)
      {
         return valor;
      }
   }
   HDC pantalla = GetDC(destino);
   int valor = GetDeviceCaps(pantalla, LOGPIXELSX);
   ReleaseDC(destino, pantalla);   // el contexto prestado se devuelve enseguida
   return (valor > 0) ? valor : DPI_BASE;
}

// Agregado en el paso 46.
int VentanaGrafica::escalar(int valor) const
{
   return escalarPorDpi(valor, dpi);
}

// Abre la ventana y no vuelve hasta que el usuario la cierra.
void VentanaGrafica::abrir(void)
{
   HINSTANCE programa = GetModuleHandleW(nullptr);

   // La clase de ventana describe su comportamiento; lo principal es lpfnWndProc, la función a la que
   // Windows llama con cada mensaje (cambió de tamaño, hay que dibujar, se pulsó una tecla...)
   WNDCLASSEXW clase = {};
   clase.cbSize = sizeof(clase);
   clase.hInstance = programa;
   clase.hCursor = LoadCursorW(nullptr, reinterpret_cast<LPCWSTR>(IDC_ARROW));
   clase.lpszClassName = L"VentanaAsistencia";

   // Se usa una lambda porque Windows exige una función suelta y el proyecto no usa funciones globales.
   // No captura nada: la VentanaGrafica se recupera del dato que se guardó en la propia ventana
   clase.lpfnWndProc = [](HWND ventana, UINT mensaje, WPARAM w, LPARAM l) -> LRESULT
   {
      switch (mensaje)
      {
      case WM_SIZE:
         // Cambió de tamaño: se marca toda el área como pendiente, y Windows enviará WM_PAINT
         InvalidateRect(ventana, nullptr, FALSE);
         return 0;

      case WM_GETMINMAXINFO:
      {
         // Windows pregunta los límites de tamaño antes de cambiarlo: se fija el mínimo (paso 34b).
         // l apunta a la estructura que Windows rellena con esos límites
         MINMAXINFO* limites = reinterpret_cast<MINMAXINFO*>(l);
         // Paso 46: el mínimo se escala con el monitor donde está la ventana ahora
         int dpiActual = dpiDeVentana(ventana);
         limites->ptMinTrackSize.x = escalarPorDpi(ANCHO_MINIMO, dpiActual);
         limites->ptMinTrackSize.y = escalarPorDpi(ALTO_MINIMO, dpiActual);
         return 0;
      }

      case WM_DPICHANGED:
      {
         // Paso 46: la ventana pasó a un monitor con otra escala (o se cambió la escala de Windows).
         // w trae los nuevos puntos por pulgada (horizontal en la mitad baja) y l, el tamaño y la posición que
         // Windows sugiere para que la ventana conserve su tamaño a la vista; se aplican y se vuelve a dibujar
         VentanaGrafica* dueno = reinterpret_cast<VentanaGrafica*>(GetWindowLongPtrW(ventana, GWLP_USERDATA));
         if (dueno != nullptr)
         {
            dueno->dpi = LOWORD(w);
         }
         RECT* sugerido = reinterpret_cast<RECT*>(l);
         SetWindowPos(ventana, nullptr, sugerido->left, sugerido->top, sugerido->right - sugerido->left,
                      sugerido->bottom - sugerido->top, SWP_NOZORDER | SWP_NOACTIVATE);
         InvalidateRect(ventana, nullptr, FALSE);
         return 0;
      }

      case WM_ERASEBKGND:
         return 1;   // pintar() pinta su propio fondo; borrarlo antes produciría parpadeo

      case WM_PAINT:
      {
         const VentanaGrafica* dueno =
            reinterpret_cast<const VentanaGrafica*>(GetWindowLongPtrW(ventana, GWLP_USERDATA));
         if (dueno != nullptr)
         {
            dueno->pintar(ventana);
            return 0;
         }
         break;   // la ventana todavía se está creando: se atiende de la forma normal
      }

      case WM_LBUTTONDOWN:
      {
         // Paso 39: clic en el grafo. l trae la posición: x en la mitad baja y y en la alta (con signo).
         // Aquí sí se necesita el objeto sin const, porque el clic cambia el vértice elegido
         VentanaGrafica* dueno = reinterpret_cast<VentanaGrafica*>(GetWindowLongPtrW(ventana, GWLP_USERDATA));
         if (dueno != nullptr && dueno->dibujoActual == DIBUJO_GRAFO)
         {
            RECT area;
            GetClientRect(ventana, &area);
            dueno->seleccionarEn(static_cast<short>(LOWORD(l)), static_cast<short>(HIWORD(l)), area.right,
                                 area.bottom);
            InvalidateRect(ventana, nullptr, FALSE);   // se vuelve a dibujar con la nueva vista
         }
         return 0;
      }

      case WM_KEYDOWN:
         if (w == VK_ESCAPE)   // Esc cierra la ventana, igual que la X
         {
            DestroyWindow(ventana);
         }
         return 0;

      case WM_DESTROY:
         PostQuitMessage(0);   // hace terminar el bucle de mensajes de abajo
         return 0;
      }
      return DefWindowProcW(ventana, mensaje, w, l);   // lo demás lo resuelve Windows
   };

   if (RegisterClassExW(&clase) == 0)
   {
      std::cout << "Aviso: no se pudo preparar la ventana; el dibujo queda solo en la consola." << std::endl;
      return;
   }

   // El tamaño inicial se adapta a la PC: dos tercios de la pantalla, centrada
   int pantallaAncho = GetSystemMetrics(SM_CXSCREEN);
   int pantallaAlto = GetSystemMetrics(SM_CYSCREEN);
   int ancho = pantallaAncho * 2 / 3;
   int alto = pantallaAlto * 2 / 3;
   HWND ventana = CreateWindowExW(0, clase.lpszClassName,
                                  dibujoActual == DIBUJO_ARBOL  ? L"Árbol binario de profesores"
                                  : dibujoActual == DIBUJO_TRIE ? L"Trie de cédulas"
                                                                : L"Grafo de profesores, NRC y aulas",
                                  WS_OVERLAPPEDWINDOW, (pantallaAncho - ancho) / 2, (pantallaAlto - alto) / 2,
                                  ancho, alto, nullptr, nullptr, programa, nullptr);
   if (ventana == nullptr)
   {
      std::cout << "Aviso: no se pudo abrir la ventana; el dibujo queda solo en la consola." << std::endl;
      UnregisterClassW(clase.lpszClassName, programa);
      return;
   }

   std::cout << "Ventana abierta: ciérrela (o pulse Esc en ella) para volver al menú." << std::endl;

   // Paso 46: puntos por pulgada del monitor donde quedó la ventana; con ellos se escalan todas las medidas
   dpi = dpiDeVentana(ventana);

   // Se guarda el puntero a este objeto dentro de la ventana antes de mostrarla, para que WM_PAINT lo
   // encuentre. La ventana de Windows no es su dueña: solo lo consulta mientras este método se ejecuta
   SetWindowLongPtrW(ventana, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));
   ShowWindow(ventana, SW_SHOW);
   SetForegroundWindow(ventana);   // la pone delante de la consola

   // Bucle de mensajes: espera cada mensaje y lo entrega a la función de la ventana.
   // GetMessageW devuelve 0 al llegar el aviso de PostQuitMessage y -1 si hay un error
   MSG mensaje;
   while (GetMessageW(&mensaje, nullptr, 0, 0) > 0)
   {
      TranslateMessage(&mensaje);
      DispatchMessageW(&mensaje);
   }

   // Se quita la clase para poder registrarla de nuevo la próxima vez que se abra la ventana
   UnregisterClassW(clase.lpszClassName, programa);
}

// Atiende un WM_PAINT: dibuja directamente en la ventana (modo básico) o con doble búfer (avanzado).
void VentanaGrafica::pintar(void* ventana) const
{
   HWND destino = static_cast<HWND>(ventana);

   // Área útil en este momento: todo el dibujo se calcula a partir de ella
   RECT area;
   GetClientRect(destino, &area);
   int ancho = area.right;
   int alto = area.bottom;

   PAINTSTRUCT pintura;
   HDC pantalla = BeginPaint(destino, &pintura);

   if (modoAvanzado && ancho > 0 && alto > 0)
   {
      // Doble búfer: se dibuja todo en una imagen en memoria y se copia a la pantalla de una sola vez,
      // así no se ve cómo se va armando el dibujo mientras se cambia el tamaño
      HDC memoria = CreateCompatibleDC(pantalla);
      HBITMAP imagen = CreateCompatibleBitmap(pantalla, ancho, alto);
      HGDIOBJ anterior = SelectObject(memoria, imagen);
      dibujarContenido(memoria, ancho, alto);
      BitBlt(pantalla, 0, 0, ancho, alto, memoria, 0, 0, SRCCOPY);
      // Windows pide devolver el objeto original antes de borrar el propio
      SelectObject(memoria, anterior);
      DeleteObject(imagen);
      DeleteDC(memoria);
   }
   else
   {
      dibujarContenido(pantalla, ancho, alto);
   }

   EndPaint(destino, &pintura);   // avisa que el área ya está al día
}

// Fondo, título y el dibujo que corresponda.
void VentanaGrafica::dibujarContenido(void* contexto, int ancho, int alto) const
{
   HDC hdc = static_cast<HDC>(contexto);

   RECT area = {0, 0, ancho, alto};
   HBRUSH fondo = CreateSolidBrush(modoAvanzado ? RGB(244, 247, 251) : RGB(255, 255, 255));
   FillRect(hdc, &area, fondo);
   DeleteObject(fondo);
   SetBkMode(hdc, TRANSPARENT);   // el texto no pinta un recuadro detrás de las letras

   // La letra del título es proporcional a la ventana (paso 34b); se centra a una letra del borde de arriba
   // y, si aun así no cabe a lo ancho, escribirTexto la reduce
   std::string titulo = "Grafo de profesores, NRC y aulas";
   // Se cuentan letras y no bytes (las tildes ocupan 2 bytes): las constantes LETRAS_TITULO_*, las mismas
   // que usan dibujarArbol, dibujarTrie y dibujarGrafo para reservar el espacio de arriba
   int letrasTitulo = LETRAS_TITULO_GRAFO;
   if (dibujoActual == DIBUJO_ARBOL)
   {
      titulo = "Árbol binario de búsqueda (por cédula)";
      letrasTitulo = LETRAS_TITULO_ARBOL;
   }
   else if (dibujoActual == DIBUJO_TRIE)
   {
      titulo = "Trie de cédulas (ordenamiento radix)";
      letrasTitulo = LETRAS_TITULO_TRIE;
   }
   int letra = letraTitulo(ancho, alto, letrasTitulo, dpi);
   escribirTexto(hdc, ancho / 2, letra, letra, titulo, modoAvanzado ? RGB(31, 45, 71) : RGB(0, 0, 0),
                 ancho - escalar(20));

   if (dibujoActual == DIBUJO_ARBOL)
   {
      dibujarArbol(hdc, ancho, alto);
   }
   else if (dibujoActual == DIBUJO_TRIE)
   {
      dibujarTrie(hdc, ancho, alto);
   }
   else
   {
      dibujarGrafo(hdc, ancho, alto);
   }
}

// La posición horizontal de cada nodo es su lugar en el inorden y la vertical es su nivel: así el hijo
// izquierdo queda siempre a la izquierda de su padre y dos nodos nunca caen en el mismo punto.
void VentanaGrafica::dibujarArbol(void* contexto, int ancho, int alto) const
{
   HDC hdc = static_cast<HDC>(contexto);
   int total = totalTextos;
   // Espacio del título: dos letras y media de título, para que crezca y se achique con él (paso 34b)
   int letraDelTitulo = letraTitulo(ancho, alto, LETRAS_TITULO_ARBOL, dpi);
   int arriba = letraDelTitulo * 5 / 2;
   int margen = escalar(30);    // separación mínima con los bordes de la ventana
   unsigned long colorTexto = modoAvanzado ? RGB(31, 45, 71) : RGB(0, 0, 0);

   // Paso 48: colores del camino de la búsqueda (en blanco y negro no se usan: dibujarCaja los ignora)
   unsigned long colorCamino = RGB(232, 134, 22);      // naranja: nodos comparados
   unsigned long colorEncontrado = RGB(34, 139, 34);   // verde: la cédula buscada
   unsigned long colorUltimo = RGB(200, 55, 45);       // rojo: último comparado cuando la cédula no existe
   // La búsqueda encontró la cédula si la última clave del camino es la buscada (ver obtenerCamino)
   bool encontrada = totalCamino > 0 && *(camino + totalCamino - 1) == buscada;

   if (totalCamino > 0)
   {
      // Debajo del título, dos líneas: el resultado de la búsqueda y qué significa cada marca. Su letra es
      // tres cuartos de la del título, sin bajar del mínimo legible
      int letraBusqueda = letraDelTitulo * 3 / 4;
      if (letraBusqueda < escalar(LETRA_MINIMA))
      {
         letraBusqueda = escalar(LETRA_MINIMA);
      }
      int yBusqueda = letraDelTitulo * 2 + letraBusqueda / 2;   // justo debajo del título
      int yLeyenda = yBusqueda + letraBusqueda * 3 / 2;
      escribirTexto(hdc, ancho / 2, yBusqueda, letraBusqueda, textoBusqueda(buscada, totalCamino, encontrada),
                    colorTexto, ancho - escalar(20));
      std::string leyenda = modoAvanzado
                               ? "Naranja: nodos comparados · Verde: encontrada · Rojo: no está (último comparado)"
                               : "Borde grueso: nodos comparados · Relleno negro: el último comparado";
      escribirTexto(hdc, ancho / 2, yLeyenda, letraBusqueda * 4 / 5, leyenda, colorTexto, ancho - escalar(20));
      arriba = yLeyenda + letraBusqueda * 3 / 2;   // el árbol empieza debajo de la leyenda
   }

   // Entre dos nodos del mismo nivel siempre hay al menos otro en el inorden, así que cada caja
   // puede ocupar más de una columna (1.6) sin tocar a su vecina. Las cédulas tienen 10 letras
   int anchoCelda = (total > 0) ? (ancho - 2 * margen) * 16 / (10 * total) : ancho;
   int altoCelda = (altura > 0) ? (alto - arriba) / altura : alto;
   int letra = tamanoLetra(anchoCelda, altoCelda, 10, dpi);

   // Si media caja es más ancha que el margen, la primera y la última caja quedarían cortadas en el borde:
   // el margen crece hasta media caja más 6 píxeles (paso 34b)
   int mediaCaja = medioAnchoCaja(letra, 10);
   if (mediaCaja + escalar(6) > margen)
   {
      margen = mediaCaja + escalar(6);
   }

   // Primero las ramas, para que las cajas queden encima de las líneas
   HPEN rama = CreatePen(PS_SOLID, escalar(modoAvanzado ? 2 : 1),
                         modoAvanzado ? RGB(150, 165, 190) : RGB(0, 0, 0));
   // Paso 48: las ramas por las que bajó la búsqueda, más gruesas (naranja en modo avanzado, negro en básico)
   HPEN ramaCamino = CreatePen(PS_SOLID, escalar(modoAvanzado ? 4 : 3),
                               modoAvanzado ? colorCamino : RGB(0, 0, 0));
   HGDIOBJ lapizAnterior = SelectObject(hdc, rama);
   for (int i = 0; i < total; i++)
   {
      int padre = *(padres + i);
      if (padre != -1)   // la raíz no tiene padre
      {
         // La rama es del camino si el hijo se comparó justo después que el padre
         int lugarPadre = lugarEnCamino(*(textos + padre), camino, totalCamino);
         int lugarHijo = lugarEnCamino(*(textos + i), camino, totalCamino);
         SelectObject(hdc, (lugarPadre != -1 && lugarHijo == lugarPadre + 1) ? ramaCamino : rama);
         MoveToEx(hdc, posicionEnArea(padre, total, ancho, margen),
                  arriba + posicionEnArea(*(niveles + padre), altura, alto - arriba, 0), nullptr);
         LineTo(hdc, posicionEnArea(i, total, ancho, margen),
                arriba + posicionEnArea(*(niveles + i), altura, alto - arriba, 0));
      }
   }
   SelectObject(hdc, lapizAnterior);   // se devuelve el lápiz original antes de borrar los dos creados
   DeleteObject(rama);
   DeleteObject(ramaCamino);

   // Letra de la etiqueta «raíz»: dos tercios de la letra de las cajas, sin bajar del mínimo legible
   int letraEtiqueta = letra * 2 / 3;
   if (letraEtiqueta < escalar(LETRA_MINIMA))
   {
      letraEtiqueta = escalar(LETRA_MINIMA);
   }
   for (int i = 0; i < total; i++)
   {
      int x = posicionEnArea(i, total, ancho, margen);
      int y = arriba + posicionEnArea(*(niveles + i), altura, alto - arriba, 0);
      bool esRaiz = *(padres + i) == -1;   // la raíz es el único nodo sin padre
      // La raíz va en un color más oscuro para ubicarla enseguida
      unsigned long color = esRaiz ? RGB(24, 64, 130) : RGB(46, 111, 204);
      // Paso 48: si la búsqueda pasó por este nodo, su color lo pone el camino. El último comparado es el
      // encontrado (verde) o, si la cédula no existe, el nodo donde terminó la búsqueda (rojo)
      int lugar = lugarEnCamino(*(textos + i), camino, totalCamino);
      bool ultimo = lugar != -1 && lugar == totalCamino - 1;
      if (ultimo)
      {
         color = encontrada ? colorEncontrado : colorUltimo;
      }
      else if (lugar != -1)
      {
         color = colorCamino;
      }
      // En blanco y negro: borde grueso en todo el camino y relleno negro en el último comparado
      dibujarCaja(hdc, x, y, letra, *(textos + i), color, true, lugar != -1 ? 3 : 1, ultimo);
      if (esRaiz)
      {
         // Agregado en el paso 40b: la etiqueta «raíz» encima de su caja, para ubicarla también sin colores
         // (media caja más media etiqueta hacia arriba, igual que las etiquetas del grafo)
         escribirTexto(hdc, x, y - letra * 9 / 10 - letraEtiqueta * 2 / 3, letraEtiqueta, "raíz", colorTexto, 0);
      }
   }
}

// Agregado en el paso 45; rehecho en el paso 46 de izquierda a derecha.
// Columna: la de su padre más uno (columnasTrie). Fila: el medio de las hojas de cada nodo (filasTrie), así cada
// hoja tiene su fila y, de arriba hacia abajo, quedan en el orden del radix. Las cajas de una columna se alinean
// a la izquierda y cada columna mide lo que su caja más ancha; entre columnas queda un espacio para las líneas.
// Por qué ninguna línea cruza una caja: cada línea va en escalón de un padre a un hijo de la columna siguiente,
// por la fila del padre, el espacio entre columnas y la fila del hijo; y las filas de un subárbol son seguidas,
// así que otra caja de esas columnas nunca cae en el tramo que recorre la línea.
void VentanaGrafica::dibujarTrie(void* contexto, int ancho, int alto) const
{
   HDC hdc = static_cast<HDC>(contexto);
   int total = totalTextos;
   int letraDelTitulo = letraTitulo(ancho, alto, LETRAS_TITULO_TRIE, dpi);
   int arriba = letraDelTitulo * 5 / 2;   // espacio del título
   int abajo = letraDelTitulo * 2;        // espacio de la línea de ayuda del pie
   int margen = escalar(20);

   // Arreglos de este método (se liberan al final): fila (el doble del medio) y columna de cada nodo
   int* filas = new int[total];
   int* columnas = new int[total];
   int hojas = filasTrie(padres, total, filas);
   int totalColumnas = columnasTrie(padres, total, columnas);

   // Texto de cada caja: «raíz», la cédula completa en las hojas (donde termina una) o los dígitos del nodo
   std::string* cajas = new std::string[total];
   int* letrasColumna = new int[totalColumnas];   // largo del texto más largo de cada columna
   for (int c = 0; c < totalColumnas; c++)
   {
      *(letrasColumna + c) = 0;
   }
   for (int i = 0; i < total; i++)
   {
      if (*(padres + i) == -1)
      {
         *(cajas + i) = "raíz";
      }
      else if (!(clavesTrie + i)->empty())
      {
         *(cajas + i) = *(clavesTrie + i);   // la cédula una sola vez, sin repetir aparte sus últimos dígitos
      }
      else
      {
         *(cajas + i) = *(textos + i);
      }
      // Se cuentan bytes, igual que dibujarCaja al medir la caja («raíz» queda con un poco de aire)
      int largo = static_cast<int>((cajas + i)->size());
      if (largo > *(letrasColumna + *(columnas + i)))
      {
         *(letrasColumna + *(columnas + i)) = largo;
      }
   }

   // Letra que cabe a lo ancho: una caja de L letras mide (6L + 10) décimos de letra (medioAnchoCaja) y entre dos
   // columnas se deja letra y media (15 décimos) para las líneas
   int decimos = 0;
   for (int c = 0; c < totalColumnas; c++)
   {
      decimos += 6 * *(letrasColumna + c) + 10;
   }
   decimos += 15 * (totalColumnas - 1);
   int porAncho = (ancho - 2 * margen) * 10 / decimos;
   // Letra que cabe a lo alto: la caja mide 1.8 letras y cada fila tiene 4 letras de alto. Así dos cajas a media
   // fila de distancia (un padre en el medio de dos hojas) no se tocan
   int altoFila = (alto - arriba - abajo) / hojas;
   int porAlto = altoFila / 4;
   int letra = (porAncho < porAlto) ? porAncho : porAlto;
   // Si la ventana queda muy baja o angosta, la letra se achica hasta el mínimo legible (como en el grafo) y no más
   if (letra < escalar(LETRA_MINIMA))
   {
      letra = escalar(LETRA_MINIMA);
   }
   if (letra > escalar(22))
   {
      letra = escalar(22);
   }

   // Borde izquierdo de cada columna; el dibujo entero queda centrado a lo ancho
   int espacio = letra * 3 / 2;   // entre dos columnas
   int anchoDibujo = espacio * (totalColumnas - 1);
   for (int c = 0; c < totalColumnas; c++)
   {
      anchoDibujo += 2 * medioAnchoCaja(letra, *(letrasColumna + c));
   }
   int* izquierdas = new int[totalColumnas];
   *izquierdas = (ancho - anchoDibujo) / 2;
   if (*izquierdas < margen)
   {
      *izquierdas = margen;   // no cabe: se empieza en el margen y la letra ya es la mínima
   }
   for (int c = 1; c < totalColumnas; c++)
   {
      *(izquierdas + c) = *(izquierdas + c - 1) + 2 * medioAnchoCaja(letra, *(letrasColumna + c - 1)) + espacio;
   }

   // Centro de la caja de cada nodo: alineada a la izquierda de su columna y en el medio de sus filas
   // (filas[i] es el doble del medio, así que la fila k, que vale 2k, queda en el centro de su franja)
   int* xs = new int[total];
   int* ys = new int[total];
   for (int i = 0; i < total; i++)
   {
      *(xs + i) = *(izquierdas + *(columnas + i)) + medioAnchoCaja(letra, static_cast<int>((cajas + i)->size()));
      *(ys + i) = arriba + altoFila * (*(filas + i) + 1) / 2;
   }

   // Primero las líneas, en escalón: del borde derecho del padre a la mitad del espacio entre columnas, de ahí a
   // la fila del hijo y luego hasta su borde izquierdo. Los hermanos comparten el tramo vertical
   HPEN rama = CreatePen(PS_SOLID, escalar(modoAvanzado ? 2 : 1),
                         modoAvanzado ? RGB(150, 165, 190) : RGB(0, 0, 0));
   HGDIOBJ lapizAnterior = SelectObject(hdc, rama);
   for (int i = 0; i < total; i++)
   {
      int padre = *(padres + i);
      if (padre != -1)
      {
         int xPadre = *(xs + padre) + medioAnchoCaja(letra, static_cast<int>((cajas + padre)->size()));
         int xHijo = *(izquierdas + *(columnas + i));
         int xEscalon = xHijo - espacio / 2;
         MoveToEx(hdc, xPadre, *(ys + padre), nullptr);
         LineTo(hdc, xEscalon, *(ys + padre));
         LineTo(hdc, xEscalon, *(ys + i));
         LineTo(hdc, xHijo, *(ys + i));
      }
   }
   SelectObject(hdc, lapizAnterior);
   DeleteObject(rama);

   // Cajas: raíz más oscura (invertida en blanco y negro), hojas en verde y nodos intermedios en azul
   for (int i = 0; i < total; i++)
   {
      bool esRaiz = *(padres + i) == -1;
      bool esClave = !(clavesTrie + i)->empty();   // aquí termina una cédula
      unsigned long color = esRaiz ? RGB(24, 64, 130) : (esClave ? RGB(40, 140, 90) : RGB(46, 111, 204));
      dibujarCaja(hdc, *(xs + i), *(ys + i), letra, *(cajas + i), color, true, 1, esRaiz);
   }

   // Ayuda al pie: qué muestra el orden de las hojas
   escribirTexto(hdc, ancho / 2, alto - letraDelTitulo, letraDelTitulo * 3 / 4,
                 "De arriba hacia abajo, las cédulas quedan ordenadas (radix por el dígito más significativo)",
                 modoAvanzado ? RGB(31, 45, 71) : RGB(0, 0, 0), ancho - escalar(20));

   delete[] filas;
   delete[] columnas;
   delete[] cajas;
   delete[] letrasColumna;
   delete[] izquierdas;
   delete[] xs;
   delete[] ys;
}

// Agregado en el paso 39.
// Cada vértice va a su columna (profesores, NRC, aulas) y dentro de ella a la fila que le toca en orden.
// Las medidas son proporciones de la ventana, así el dibujo y los clics se adaptan a su tamaño.
void VentanaGrafica::calcularPosiciones(int ancho, int alto, int* xs, int* ys, int* xsMarca, int* ysMarca,
                                        int& letra, int& yColumnas, int& letraColumna) const
{
   int total = totalTextos;
   // Debajo del título va una línea de ayuda (lo que se ve y qué hacer) y luego los nombres de las columnas
   int letraDelTitulo = letraTitulo(ancho, alto, LETRAS_TITULO_GRAFO, dpi);
   letraColumna = letraDelTitulo * 4 / 5;
   yColumnas = 3 * letraDelTitulo + letraColumna / 2;
   int arriba = yColumnas + letraColumna + letraDelTitulo / 2;

   // Primera pasada: columna y fila de cada vértice, y cuántos hay en cada columna
   int* columna = new int[total];
   int* fila = new int[total];
   int cuantos[3] = {0, 0, 0};   // vértices en cada columna (arreglo simple, no std::array)
   int letras = 10;              // largo del nombre más largo (una cédula tiene 10)
   for (int i = 0; i < total; i++)
   {
      *(columna + i) = columnaDe(*(textos + i));
      *(fila + i) = *(cuantos + *(columna + i));   // la siguiente fila libre de su columna
      *(cuantos + *(columna + i)) += 1;
      int largo = static_cast<int>((textos + i)->size());   // sin tildes: bytes = letras
      if (largo > letras)
      {
         letras = largo;
      }
   }

   // Las clases sin NRC ocupan una fila más de la columna NRC cada una, debajo de los NRC
   int primeraMarca = *(cuantos + COLUMNA_NRC);   // fila de la primera marca «sin NRC»
   for (int k = 0; k < totalAristas; k++)
   {
      if (columnaDe(*(textos + *(origenes + k))) != COLUMNA_NRC && columnaDe(*(textos + *(destinos + k))) != COLUMNA_NRC)
      {
         *(cuantos + COLUMNA_NRC) += 1;
      }
   }

   // La columna con más vértices fija el alto de cada fila. La letra cabe en dos tercios de la fila:
   // el tercio que queda es para la etiqueta de grupo o de nivel que va encima de cada caja
   int filas = *(cuantos + 0);
   for (int c = 1; c < 3; c++)
   {
      if (*(cuantos + c) > filas)
      {
         filas = *(cuantos + c);
      }
   }
   int altoFila = (filas > 0) ? (alto - arriba) / filas : alto;
   letra = tamanoLetra(ancho / 3, altoFila * 2 / 3, letras, dpi);

   // Centro de cada caja: la columna divide el ancho en tres y la fila divide el alto que queda
   for (int i = 0; i < total; i++)
   {
      *(xs + i) = posicionEnArea(*(columna + i), 3, ancho, 0);
      *(ys + i) = arriba + posicionEnArea(*(fila + i), *(cuantos + *(columna + i)), alto - arriba, 0);
   }

   // Lugar de cada marca «sin NRC», en el mismo orden de las aristas; las demás aristas no usan su casilla
   if (xsMarca != nullptr && ysMarca != nullptr)
   {
      int filaMarca = primeraMarca;
      for (int k = 0; k < totalAristas; k++)
      {
         *(xsMarca + k) = 0;
         *(ysMarca + k) = 0;
         if (columnaDe(*(textos + *(origenes + k))) != COLUMNA_NRC && columnaDe(*(textos + *(destinos + k))) != COLUMNA_NRC)
         {
            *(xsMarca + k) = posicionEnArea(COLUMNA_NRC, 3, ancho, 0);
            *(ysMarca + k) = arriba + posicionEnArea(filaMarca, *(cuantos + COLUMNA_NRC), alto - arriba, 0);
            filaMarca++;
         }
      }
   }
   delete[] columna;
   delete[] fila;
}

// Agregado en el paso 39.
// Busca la primera caja que contiene el punto; si ninguna, el clic fue en el fondo.
void VentanaGrafica::seleccionarEn(int px, int py, int ancho, int alto)
{
   int total = totalTextos;
   int* xs = new int[total];
   int* ys = new int[total];
   int letra = 0;
   int yColumnas = 0;
   int letraColumna = 0;
   // Las marcas «sin NRC» no se pueden elegir: no hacen falta sus posiciones
   calcularPosiciones(ancho, alto, xs, ys, nullptr, nullptr, letra, yColumnas, letraColumna);

   seleccionado = -1;   // si no se encuentra ninguna caja, vuelve la vista de grupos
   for (int i = 0; i < total; i++)
   {
      if (puntoEnCaja(px, py, *(xs + i), *(ys + i), letra, static_cast<int>((textos + i)->size())))
      {
         seleccionado = i;
         break;
      }
   }
   delete[] xs;
   delete[] ys;
}

// Tres columnas, porque cada arista une columnas vecinas (profesor–NRC, NRC–aula) y así ninguna línea pasa
// por encima de vértices de su misma columna. La única excepción es una clase sin NRC (línea antigua), que
// une al profesor con el aula: se dibuja punteada y pasando por su propia marca «sin NRC» en la columna del
// medio, para que no se confunda con un paso por un NRC.
void VentanaGrafica::dibujarGrafo(void* contexto, int ancho, int alto) const
{
   HDC hdc = static_cast<HDC>(contexto);
   int total = totalTextos;
   int* xs = new int[total];
   int* ys = new int[total];
   int* xsMarca = new int[totalAristas];
   int* ysMarca = new int[totalAristas];
   int letra = 0;
   int yColumnas = 0;
   int letraColumna = 0;
   calcularPosiciones(ancho, alto, xs, ys, xsMarca, ysMarca, letra, yColumnas, letraColumna);

   // Vista BFS si hay un vértice elegido; su fila de la tabla dice el nivel de cada vértice desde él
   bool vistaBfs = seleccionado >= 0 && seleccionado < total && nivelesBfs != nullptr;
   const int* nivel = vistaBfs ? *(nivelesBfs + seleccionado) : nullptr;
   unsigned long colorTexto = modoAvanzado ? RGB(31, 45, 71) : RGB(0, 0, 0);

   // Línea de ayuda: qué muestra la ventana ahora y qué se puede hacer
   std::string ayuda;
   if (vistaBfs)
   {
      int alcanzados = 0;   // sin contar al propio origen
      for (int i = 0; i < total; i++)
      {
         if (i != seleccionado && *(nivel + i) >= 0)
         {
            alcanzados++;
         }
      }
      ayuda = "BFS desde " + *(textos + seleccionado) + ": alcanza " + std::to_string(alcanzados) + " de " +
              std::to_string(total - 1) + " vértices (encima, su nivel). Clic en el fondo: ver los grupos.";
   }
   else
   {
      int cantidadGrupos = 0;   // los grupos van del 0 al mayor número
      for (int i = 0; i < total; i++)
      {
         if (grupos != nullptr && *(grupos + i) + 1 > cantidadGrupos)
         {
            cantidadGrupos = *(grupos + i) + 1;
         }
      }
      ayuda = "Grupos (DFS): " + std::to_string(cantidadGrupos) +
              (modoAvanzado ? ", cada uno de un color." : ", marcados G1, G2...") +
              " Clic en un vértice: ver lo que alcanza su BFS.";
   }
   escribirTexto(hdc, ancho / 2, yColumnas - letraColumna, letraColumna * 3 / 4, ayuda, colorTexto,
                 ancho - escalar(20));

   // Nombres de las columnas, cada uno con un tercio del ancho para no cortarse
   escribirTexto(hdc, posicionEnArea(COLUMNA_PROFESOR, 3, ancho, 0), yColumnas, letraColumna, "Profesores",
                 colorTexto, ancho / 3 - escalar(10));
   escribirTexto(hdc, posicionEnArea(COLUMNA_NRC, 3, ancho, 0), yColumnas, letraColumna, "NRC", colorTexto,
                 ancho / 3 - escalar(10));
   escribirTexto(hdc, posicionEnArea(COLUMNA_AULA, 3, ancho, 0), yColumnas, letraColumna, "Aulas", colorTexto,
                 ancho / 3 - escalar(10));

   // Aristas primero, para que las cajas tapen las puntas
   for (int k = 0; k < totalAristas; k++)
   {
      int i = *(origenes + k);
      int j = *(destinos + k);
      // Profesor con aula directo (columnas 0 y 2): clase sin NRC
      bool sinNrc = (columnaDe(*(textos + i)) != COLUMNA_NRC) && (columnaDe(*(textos + j)) != COLUMNA_NRC);

      int grosor = escalar(1);
      unsigned long color = RGB(0, 0, 0);   // modo básico: negro
      if (vistaBfs)
      {
         // Resaltada si el BFS llegó a sus dos extremos; las demás, finas y grises
         bool resaltada = *(nivel + i) >= 0 && *(nivel + j) >= 0;
         grosor = escalar(resaltada ? 3 : 1);
         if (modoAvanzado)
         {
            color = resaltada ? RGB(214, 110, 20) : RGB(200, 206, 214);
         }
      }
      else if (modoAvanzado)
      {
         grosor = escalar(2);
         color = colorGrupo(grupos != nullptr ? *(grupos + i) : -1);   // los dos extremos son del mismo grupo
      }
      // Windows solo dibuja punteadas las líneas de 1 píxel: esa no se escala (paso 46)
      HPEN lapiz = sinNrc ? CreatePen(PS_DOT, 1, color) : CreatePen(PS_SOLID, grosor, color);
      HGDIOBJ lapizAnterior = SelectObject(hdc, lapiz);
      MoveToEx(hdc, *(xs + i), *(ys + i), nullptr);
      if (sinNrc)
      {
         LineTo(hdc, *(xsMarca + k), *(ysMarca + k));   // primero hasta su marca «sin NRC»
      }
      LineTo(hdc, *(xs + j), *(ys + j));
      SelectObject(hdc, lapizAnterior);
      DeleteObject(lapiz);
   }

   // Marcas «sin NRC»: solo texto sobre un fondo del color de la ventana, para que la línea no lo atraviese
   unsigned long colorFondo = modoAvanzado ? RGB(244, 247, 251) : RGB(255, 255, 255);
   for (int k = 0; k < totalAristas; k++)
   {
      if (*(ysMarca + k) != 0)
      {
         int medio = medioAnchoCaja(letra * 2 / 3, 7);   // "sin NRC" tiene 7 letras
         RECT tapa = {*(xsMarca + k) - medio, *(ysMarca + k) - letra / 2, *(xsMarca + k) + medio,
                      *(ysMarca + k) + letra / 2};
         HBRUSH fondo = CreateSolidBrush(colorFondo);
         FillRect(hdc, &tapa, fondo);
         DeleteObject(fondo);
         escribirTexto(hdc, *(xsMarca + k), *(ysMarca + k), letra * 2 / 3, "sin NRC", colorTexto, 0);
      }
   }

   // Cajas y su etiqueta encima. Profesores con esquinas redondeadas: se distinguen también en blanco y negro
   int letraEtiqueta = letra * 2 / 3;
   if (letraEtiqueta < escalar(LETRA_MINIMA))
   {
      letraEtiqueta = escalar(LETRA_MINIMA);
   }
   for (int i = 0; i < total; i++)
   {
      bool profesor = columnaDe(*(textos + i)) == COLUMNA_PROFESOR;
      unsigned long color;
      int grosor = 1;
      bool invertida = false;   // paso 40b: solo el origen del BFS va relleno de negro en modo básico
      std::string etiqueta;
      if (vistaBfs)
      {
         int n = *(nivel + i);
         if (i == seleccionado)
         {
            color = RGB(192, 57, 43);   // el origen, en rojo
            grosor = 3;
            invertida = true;   // en blanco y negro se distingue de los alcanzados sin leer la etiqueta
            etiqueta = "origen";
         }
         else if (n >= 0)
         {
            color = RGB(230, 126, 34);   // alcanzado, en naranja
            grosor = 3;
            etiqueta = "nivel " + std::to_string(n);
         }
         else
         {
            color = colorGrupo(-1);   // no alcanzado, en gris y sin etiqueta
         }
      }
      else
      {
         int grupo = (grupos != nullptr) ? *(grupos + i) : -1;
         color = colorGrupo(grupo);
         etiqueta = "G" + std::to_string(grupo + 1);   // los grupos se cuentan desde 1 para quien lee
      }
      dibujarCaja(hdc, *(xs + i), *(ys + i), letra, *(textos + i), color, profesor, grosor, invertida);
      if (!etiqueta.empty())
      {
         // Encima de la caja: media caja más media etiqueta hacia arriba
         escribirTexto(hdc, *(xs + i), *(ys + i) - letra * 9 / 10 - letraEtiqueta * 2 / 3, letraEtiqueta,
                       etiqueta, colorTexto, 0);
      }
   }

   // Arreglos temporales de este método
   delete[] xs;
   delete[] ys;
   delete[] xsMarca;
   delete[] ysMarca;
}

// Caja centrada en (x, y) con el texto dentro, de un tamaño proporcional a la letra.
void VentanaGrafica::dibujarCaja(void* contexto, int x, int y, int letra, std::string texto,
                                 unsigned long color, bool redondeada, int grosorBorde, bool invertida) const
{
   HDC hdc = static_cast<HDC>(contexto);
   int medioAncho = medioAnchoCaja(letra, static_cast<int>(texto.size()));   // 0.6 por letra más el borde
   int medioAlto = letra * 9 / 10;

   // Modo avanzado: caja de color con texto blanco. Modo básico: caja blanca con borde y texto negros
   // Paso 40b: si se pide invertida en modo básico, el relleno es negro y el texto blanco
   bool negra = !modoAvanzado && invertida;
   HBRUSH relleno = CreateSolidBrush(modoAvanzado ? color : (negra ? RGB(0, 0, 0) : RGB(255, 255, 255)));
   // Borde de 1 píxel del mismo color; si se pide más grueso (resaltar, paso 39), en un tono oscuro
   unsigned long colorBorde = (grosorBorde > 1) ? RGB(31, 45, 71) : (modoAvanzado ? color : RGB(0, 0, 0));
   HPEN borde = CreatePen(PS_SOLID, escalar(grosorBorde), colorBorde);   // grosor escalado (paso 46)
   HGDIOBJ rellenoAnterior = SelectObject(hdc, relleno);
   HGDIOBJ bordeAnterior = SelectObject(hdc, borde);
   int curva = redondeada ? letra : 0;   // con 0 las esquinas quedan rectas
   RoundRect(hdc, x - medioAncho, y - medioAlto, x + medioAncho, y + medioAlto, curva, curva);
   SelectObject(hdc, rellenoAnterior);
   SelectObject(hdc, bordeAnterior);
   DeleteObject(relleno);
   DeleteObject(borde);

   // El texto no puede salirse de su caja: como máximo, el ancho interior de la caja
   escribirTexto(hdc, x, y, letra, texto, (modoAvanzado || negra) ? RGB(255, 255, 255) : RGB(0, 0, 0),
                 2 * medioAncho - letra / 2);
}

// Escribe el texto centrado en (x, y) con una letra de ese alto en píxeles.
void VentanaGrafica::escribirTexto(void* contexto, int x, int y, int letra, std::string texto,
                                   unsigned long color, int anchoMaximo) const
{
   HDC hdc = static_cast<HDC>(contexto);

   // El programa guarda los textos en UTF-8 y Windows dibuja en UTF-16: sin convertir, las tildes salen mal.
   // La primera llamada dice cuántos caracteres hacen falta y la segunda convierte
   int bytes = static_cast<int>(texto.size());
   int largo = MultiByteToWideChar(CP_UTF8, 0, texto.c_str(), bytes, nullptr, 0);
   if (largo == 0)
   {
      return;   // texto vacío: no hay nada que dibujar
   }
   wchar_t* ancho = new wchar_t[largo];
   MultiByteToWideChar(CP_UTF8, 0, texto.c_str(), bytes, ancho, largo);

   // Se crea la fuente y se mide el texto; si no cabe en anchoMaximo, se prueba con una letra 1 píxel más
   // pequeña (paso 34b). Cada fuente que se descarta se devuelve a Windows antes de crear la siguiente
   HFONT fuente = nullptr;
   HGDIOBJ fuenteAnterior = nullptr;
   SIZE medida;
   while (true)
   {
      // El alto negativo indica la altura de la letra en píxeles, sin el espacio entre líneas.
      // CLEARTYPE_QUALITY suaviza los bordes de las letras con los subpíxeles de la pantalla
      fuente = CreateFontW(-letra, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                           OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                           DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
      fuenteAnterior = SelectObject(hdc, fuente);
      GetTextExtentPoint32W(hdc, ancho, largo, &medida);
      bool cabe = anchoMaximo <= 0 || medida.cx <= anchoMaximo;
      if (cabe || letra <= escalar(LETRA_MINIMA))   // el mínimo legible también se escala (paso 46)
      {
         break;   // esta fuente se queda para escribir
      }
      SelectObject(hdc, fuenteAnterior);
      DeleteObject(fuente);
      letra--;
   }
   SetTextColor(hdc, color);

   // Centrado: la mitad del texto medido a cada lado del punto
   TextOutW(hdc, x - medida.cx / 2, y - medida.cy / 2, ancho, largo);

   SelectObject(hdc, fuenteAnterior);
   DeleteObject(fuente);
   delete[] ancho;
}

#endif
