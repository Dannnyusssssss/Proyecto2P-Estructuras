// Archivo: MenuVentana.cpp
// Contiene los métodos privados de la clase Menu que dibujan el árbol y el grafo en una ventana
// de Windows (decisión 51). Es el ÚNICO archivo del proyecto que incluye <windows.h>.
// Aquí solo se dibuja: los datos los entregan ArbolBinario y Grafo, y las posiciones y el tamaño de
// la letra los calculan métodos static de Menu que están en Menu.cpp y tienen pruebas de unidad.

#include "Menu.h"
#include "Validador.h"
#include <iostream>

// Fuera de Windows este archivo queda vacío: solo hay consola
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

// Abre la ventana y no vuelve hasta que el usuario la cierra.
void Menu::abrirVentana(int dibujo)
{
   dibujoActual = dibujo;   // pintarVentana lo consulta cada vez que hay que dibujar
   HINSTANCE programa = GetModuleHandleW(nullptr);

   // La clase de ventana describe su comportamiento; lo principal es lpfnWndProc, la función a la que
   // Windows llama con cada mensaje (cambió de tamaño, hay que dibujar, se pulsó una tecla...)
   WNDCLASSEXW clase = {};
   clase.cbSize = sizeof(clase);
   clase.hInstance = programa;
   clase.hCursor = LoadCursorW(nullptr, reinterpret_cast<LPCWSTR>(IDC_ARROW));
   clase.lpszClassName = L"VentanaAsistencia";

   // Se usa una lambda porque Windows exige una función suelta y el proyecto no usa funciones globales.
   // No captura nada: el Menu se recupera del dato que se guardó en la propia ventana
   clase.lpfnWndProc = [](HWND ventana, UINT mensaje, WPARAM w, LPARAM l) -> LRESULT
   {
      switch (mensaje)
      {
      case WM_SIZE:
         // Cambió de tamaño: se marca toda el área como pendiente, y Windows enviará WM_PAINT
         InvalidateRect(ventana, nullptr, FALSE);
         return 0;

      case WM_ERASEBKGND:
         return 1;   // pintarVentana pinta su propio fondo; borrarlo antes produciría parpadeo

      case WM_PAINT:
      {
         const Menu* menu = reinterpret_cast<const Menu*>(GetWindowLongPtrW(ventana, GWLP_USERDATA));
         if (menu != nullptr)
         {
            menu->pintarVentana(ventana);
            return 0;
         }
         break;   // la ventana todavía se está creando: se atiende de la forma normal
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
                                  dibujo == DIBUJO_ARBOL ? L"Árbol binario de profesores"
                                                         : L"Grafo de profesores y aulas",
                                  WS_OVERLAPPEDWINDOW, (pantallaAncho - ancho) / 2, (pantallaAlto - alto) / 2,
                                  ancho, alto, nullptr, nullptr, programa, nullptr);
   if (ventana == nullptr)
   {
      std::cout << "Aviso: no se pudo abrir la ventana; el dibujo queda solo en la consola." << std::endl;
      UnregisterClassW(clase.lpszClassName, programa);
      return;
   }

   std::cout << "Ventana abierta: ciérrela (o pulse Esc en ella) para volver al menú." << std::endl;

   // Se guarda el puntero al menú dentro de la ventana antes de mostrarla, para que WM_PAINT lo encuentre.
   // La ventana no es su dueña: solo lo consulta mientras este método está en ejecución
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
void Menu::pintarVentana(void* ventana) const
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
void Menu::dibujarContenido(void* contexto, int ancho, int alto) const
{
   HDC hdc = static_cast<HDC>(contexto);

   RECT area = {0, 0, ancho, alto};
   HBRUSH fondo = CreateSolidBrush(modoAvanzado ? RGB(244, 247, 251) : RGB(255, 255, 255));
   FillRect(hdc, &area, fondo);
   DeleteObject(fondo);
   SetBkMode(hdc, TRANSPARENT);   // el texto no pinta un recuadro detrás de las letras

   // Los 50 píxeles de arriba son para el título; el resto, para el dibujo
   std::string titulo = (dibujoActual == DIBUJO_ARBOL) ? "Árbol binario de búsqueda (por cédula)"
                                                       : "Grafo de profesores y aulas";
   escribirTexto(hdc, ancho / 2, 24, 20, titulo, modoAvanzado ? RGB(31, 45, 71) : RGB(0, 0, 0));

   if (dibujoActual == DIBUJO_ARBOL)
   {
      dibujarArbol(hdc, ancho, alto);
   }
   else
   {
      dibujarGrafo(hdc, ancho, alto);
   }
}

// La posición horizontal de cada nodo es su lugar en el inorden y la vertical es su nivel: así el hijo
// izquierdo queda siempre a la izquierda de su padre y dos nodos nunca caen en el mismo punto.
void Menu::dibujarArbol(void* contexto, int ancho, int alto) const
{
   HDC hdc = static_cast<HDC>(contexto);
   const ArbolBinario<Profesor>* arbol = sistema->getArbolProfesores();
   int total = arbol->getTamanio();
   int niveles = arbol->getAltura();
   const int arriba = 50;    // espacio del título
   const int margen = 30;    // separación con los bordes de la ventana

   // Arreglos temporales que llena el árbol; son de este método y se liberan al final
   std::string* claves = new std::string[total];
   int* nivelDe = new int[total];
   int* padreDe = new int[total];
   arbol->obtenerNodos(claves, nivelDe, padreDe);

   // Entre dos nodos del mismo nivel siempre hay al menos otro en el inorden, así que cada caja
   // puede ocupar más de una columna (1.6) sin tocar a su vecina. Las cédulas tienen 10 letras
   int anchoCelda = (total > 0) ? (ancho - 2 * margen) * 16 / (10 * total) : ancho;
   int altoCelda = (niveles > 0) ? (alto - arriba) / niveles : alto;
   int letra = tamanoLetra(anchoCelda, altoCelda, 10);

   // Primero las ramas, para que las cajas queden encima de las líneas
   HPEN rama = CreatePen(PS_SOLID, modoAvanzado ? 2 : 1, modoAvanzado ? RGB(150, 165, 190) : RGB(0, 0, 0));
   HGDIOBJ lapizAnterior = SelectObject(hdc, rama);
   for (int i = 0; i < total; i++)
   {
      int padre = *(padreDe + i);
      if (padre != -1)   // la raíz no tiene padre
      {
         MoveToEx(hdc, posicionEnArea(padre, total, ancho, margen),
                  arriba + posicionEnArea(*(nivelDe + padre), niveles, alto - arriba, 0), nullptr);
         LineTo(hdc, posicionEnArea(i, total, ancho, margen),
                arriba + posicionEnArea(*(nivelDe + i), niveles, alto - arriba, 0));
      }
   }
   SelectObject(hdc, lapizAnterior);
   DeleteObject(rama);

   for (int i = 0; i < total; i++)
   {
      // La raíz va en un color más oscuro para ubicarla enseguida
      unsigned long color = (*(padreDe + i) == -1) ? RGB(24, 64, 130) : RGB(46, 111, 204);
      dibujarCaja(hdc, posicionEnArea(i, total, ancho, margen),
                  arriba + posicionEnArea(*(nivelDe + i), niveles, alto - arriba, 0),
                  letra, *(claves + i), color, true);
   }

   delete[] claves;
   delete[] nivelDe;
   delete[] padreDe;
}

// Los profesores van en una columna y las aulas en otra, porque una arista siempre une a un
// profesor con un aula: ninguna línea pasa por encima de vértices de su misma columna.
void Menu::dibujarGrafo(void* contexto, int ancho, int alto) const
{
   HDC hdc = static_cast<HDC>(contexto);
   Grafo* grafo = new Grafo();
   sistema->construirGrafo(grafo);   // con las franjas de este momento
   int total = grafo->getCantidad();
   const int arriba = 90;   // espacio del título y de los nombres de las columnas

   // Primera pasada: a qué columna va cada vértice y qué fila le toca en ella.
   // El grafo no mezcla nombres: un vértice con forma de cédula válida es siempre un profesor
   bool* esProfesor = new bool[total];
   int* fila = new int[total];
   int profesores = 0;
   int aulas = 0;
   int letras = 10;   // largo del nombre más largo (una cédula tiene 10)
   for (int i = 0; i < total; i++)
   {
      std::string nombre = grafo->getNombre(i);
      *(esProfesor + i) = Validador::validarCedula(nombre);
      if (*(esProfesor + i))
      {
         *(fila + i) = profesores;
         profesores++;
      }
      else
      {
         *(fila + i) = aulas;
         aulas++;
      }
      if (static_cast<int>(nombre.size()) > letras)
      {
         letras = static_cast<int>(nombre.size());
      }
   }

   // Centro de cada columna: a un cuarto y a tres cuartos del ancho
   int xProfesor = posicionEnArea(0, 2, ancho, 0);
   int xAula = posicionEnArea(1, 2, ancho, 0);
   int filas = (profesores > aulas) ? profesores : aulas;
   int letra = tamanoLetra(ancho / 2, (filas > 0) ? (alto - arriba) / filas : alto, letras);

   unsigned long colorTexto = modoAvanzado ? RGB(31, 45, 71) : RGB(0, 0, 0);
   escribirTexto(hdc, xProfesor, 66, 16, "Profesores", colorTexto);
   escribirTexto(hdc, xAula, 66, 16, "Aulas", colorTexto);

   // Aristas primero, para que las cajas tapen las puntas. Solo se mira j > i porque la matriz es
   // simétrica: cada arista se dibuja una vez
   HPEN linea = CreatePen(PS_SOLID, modoAvanzado ? 2 : 1, modoAvanzado ? RGB(150, 165, 190) : RGB(0, 0, 0));
   HGDIOBJ lapizAnterior = SelectObject(hdc, linea);
   for (int i = 0; i < total; i++)
   {
      for (int j = i + 1; j < total; j++)
      {
         if (grafo->existeArista(i, j))
         {
            MoveToEx(hdc, *(esProfesor + i) ? xProfesor : xAula,
                     arriba + posicionEnArea(*(fila + i), *(esProfesor + i) ? profesores : aulas, alto - arriba, 0),
                     nullptr);
            LineTo(hdc, *(esProfesor + j) ? xProfesor : xAula,
                   arriba + posicionEnArea(*(fila + j), *(esProfesor + j) ? profesores : aulas, alto - arriba, 0));
         }
      }
   }
   SelectObject(hdc, lapizAnterior);
   DeleteObject(linea);

   // Profesores con esquinas redondeadas y aulas rectas: se distinguen también en blanco y negro
   for (int i = 0; i < total; i++)
   {
      bool profesor = *(esProfesor + i);
      dibujarCaja(hdc, profesor ? xProfesor : xAula,
                  arriba + posicionEnArea(*(fila + i), profesor ? profesores : aulas, alto - arriba, 0),
                  letra, grafo->getNombre(i), profesor ? RGB(46, 111, 204) : RGB(30, 130, 90), profesor);
   }

   delete[] esProfesor;
   delete[] fila;
   delete grafo;
}

// Caja centrada en (x, y) con el texto dentro, de un tamaño proporcional a la letra.
void Menu::dibujarCaja(void* contexto, int x, int y, int letra, std::string texto,
                       unsigned long color, bool redondeada) const
{
   HDC hdc = static_cast<HDC>(contexto);
   int medioAncho = (static_cast<int>(texto.size()) * letra * 6 / 10 + letra) / 2;   // 0.6 por letra más el borde
   int medioAlto = letra * 9 / 10;

   // Modo avanzado: caja de color con texto blanco. Modo básico: caja blanca con borde y texto negros
   HBRUSH relleno = CreateSolidBrush(modoAvanzado ? color : RGB(255, 255, 255));
   HPEN borde = CreatePen(PS_SOLID, 1, modoAvanzado ? color : RGB(0, 0, 0));
   HGDIOBJ rellenoAnterior = SelectObject(hdc, relleno);
   HGDIOBJ bordeAnterior = SelectObject(hdc, borde);
   int curva = redondeada ? letra : 0;   // con 0 las esquinas quedan rectas
   RoundRect(hdc, x - medioAncho, y - medioAlto, x + medioAncho, y + medioAlto, curva, curva);
   SelectObject(hdc, rellenoAnterior);
   SelectObject(hdc, bordeAnterior);
   DeleteObject(relleno);
   DeleteObject(borde);

   escribirTexto(hdc, x, y, letra, texto, modoAvanzado ? RGB(255, 255, 255) : RGB(0, 0, 0));
}

// Escribe el texto centrado en (x, y) con una letra de ese alto en píxeles.
void Menu::escribirTexto(void* contexto, int x, int y, int letra, std::string texto, unsigned long color) const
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

   // El alto negativo indica la altura de la letra en píxeles, sin el espacio entre líneas
   HFONT fuente = CreateFontW(-letra, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                              OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                              DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
   HGDIOBJ fuenteAnterior = SelectObject(hdc, fuente);
   SetTextColor(hdc, color);

   // Se mide el texto para centrarlo: la mitad a cada lado del punto
   SIZE medida;
   GetTextExtentPoint32W(hdc, ancho, largo, &medida);
   TextOutW(hdc, x - medida.cx / 2, y - medida.cy / 2, ancho, largo);

   SelectObject(hdc, fuenteAnterior);
   DeleteObject(fuente);
   delete[] ancho;
}

#endif
