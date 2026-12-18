// Archivo: test_Menu.cpp
// Pruebas de unidad de la clase Menu. Solo se prueba la parte sin interacción
// (construcción, destrucción y métodos static de cálculo); los menús, la lectura de datos y el uso de la fecha
// y hora actuales se verifican manualmente ejecutando el programa.

#include "doctest.h"
#include "Menu.h"
#include "Profesor.h"
#include "FranjaHoraria.h"
#include "Hora.h"
#include <string>

// Clase auxiliar de prueba: prepara un sistema y pide el motivo de rechazo liberando la hora.
class AyudaMenu
{
public:
   // Crea un sistema con el profesor 1710034065 y las franjas 07:00-09:00 y 09:00-11:00.
   static SistemaAsistencia* sistemaDosFranjas(void)
   {
      SistemaAsistencia* sistema = new SistemaAsistencia();
      sistema->agregarProfesor(new Profesor("1710034065", "Juan", "Pérez"));
      sistema->agregarFranja("1710034065", new FranjaHoraria(new Hora(7, 0), new Hora(9, 0), "A-101", "1710034065"));
      sistema->agregarFranja("1710034065", new FranjaHoraria(new Hora(9, 0), new Hora(11, 0), "A-101", "1710034065"));
      return sistema;
   }

   // Devuelve el motivo para esa hora "HH:MM" en la fecha indicada (por defecto, un martes).
   static std::string motivo(const SistemaAsistencia* sistema, std::string hhmm, bool entrada,
                             std::string fecha = "2026-11-03", std::string cedula = "1710034065")
   {
      Hora* hora = new Hora(hhmm);
      std::string texto = Menu::motivoRechazo(sistema, cedula, fecha, hora, entrada);
      delete hora;
      return texto;
   }

   // Registra una entrada o una salida en el martes 2026-11-03 y devuelve si el sistema la aceptó.
   static bool registrar(SistemaAsistencia* sistema, std::string hhmm, bool entrada)
   {
      Hora* hora = new Hora(hhmm);
      bool aceptada = entrada ? sistema->registrarEntrada("1710034065", "2026-11-03", hora)
                              : sistema->registrarSalida("1710034065", "2026-11-03", hora);
      delete hora;
      return aceptada;
   }
};

// Verifica que crear y destruir un Menu no falle: el constructor crea el SistemaAsistencia
// y el destructor lo libera (sin leer del teclado).
TEST_CASE("Menu_constructorDestructor_sinFugas")
{
   Menu* menu = nullptr;
   CHECK_NOTHROW(menu = new Menu());
   CHECK(menu != nullptr);
   CHECK_NOTHROW(delete menu);
}

// Verifica que se puedan crear y destruir varios menús seguidos: cada uno tiene su propio
// sistema, así que no comparten memoria ni hay doble delete.
TEST_CASE("Menu_constructorDestructor_variasInstancias")
{
   Menu* primero = new Menu();
   Menu* segundo = new Menu();
   CHECK(primero != segundo);
   CHECK_NOTHROW(delete primero);
   CHECK_NOTHROW(delete segundo);
}

// ---------------------------------------------------------------------
// motivoRechazo (decisión 50)
// ---------------------------------------------------------------------

// Verifica el orden de las causas generales: profesor no registrado antes que fin de semana, fin de
// semana antes que la falta de franjas, y profesor sin franjas. Ninguna ofrece una próxima ventana.
TEST_CASE("Menu_motivoRechazo_causasGenerales")
{
   SistemaAsistencia* sistema = AyudaMenu::sistemaDosFranjas();
   sistema->agregarProfesor(new Profesor("0926687856", "Ana", "Salazar"));   // sin franjas
   CHECK(AyudaMenu::motivo(sistema, "07:05", true, "2026-11-07", "0502341175")
         == "el profesor no está registrado.");
   CHECK(AyudaMenu::motivo(sistema, "07:05", true, "2026-11-07")
         == "no se puede registrar asistencia en sábado ni domingo.");
   CHECK(AyudaMenu::motivo(sistema, "09:05", false, "2026-11-08", "0926687856")
         == "no se puede registrar asistencia en sábado ni domingo.");
   CHECK(AyudaMenu::motivo(sistema, "07:05", true, "2026-11-03", "0926687856")
         == "el profesor no tiene franjas asignadas.");
   delete sistema;
}

// Verifica los motivos de la entrada: sin motivo a tiempo (límites 07:00 y 07:10), fuera de ventana
// (07:11) con la próxima ventana, y entrada repetida.
TEST_CASE("Menu_motivoRechazo_entrada")
{
   SistemaAsistencia* sistema = AyudaMenu::sistemaDosFranjas();
   CHECK(AyudaMenu::motivo(sistema, "07:00", true) == "");
   CHECK(AyudaMenu::motivo(sistema, "07:10", true) == "");
   CHECK(AyudaMenu::motivo(sistema, "07:11", true)
         == "a las 07:11 no tiene ninguna ventana de entrada abierta (se abre al empezar la clase y dura "
            "10 minutos). Próxima ventana de hoy: entrada de 09:00 - 09:10.");
   CHECK(AyudaMenu::registrar(sistema, "07:05", true));
   CHECK(AyudaMenu::motivo(sistema, "07:06", true)
         == "ya registró la entrada de la franja de las 07:00. Próxima ventana de hoy: entrada de 09:00 - 09:10.");
   // Por la noche ya no queda ninguna ventana: el mensaje termina en el motivo
   CHECK(AyudaMenu::motivo(sistema, "20:00", true)
         == "a las 20:00 no tiene ninguna ventana de entrada abierta (se abre al empezar la clase y dura "
            "10 minutos).");
   delete sistema;
}

// Verifica los motivos de la salida: nada pendiente, sin entrada en la franja que termina, fuera de
// ventana y salida repetida. Sin ventanas de salida se ofrece la próxima de entrada.
TEST_CASE("Menu_motivoRechazo_salida")
{
   SistemaAsistencia* sistema = AyudaMenu::sistemaDosFranjas();
   CHECK(AyudaMenu::motivo(sistema, "08:00", false)
         == "no tiene ninguna entrada registrada que esté esperando su salida. "
            "Próxima ventana de hoy: entrada de 09:00 - 09:10.");
   CHECK(AyudaMenu::motivo(sistema, "09:05", false)
         == "no registró la entrada de la franja de las 07:00, así que no puede registrar su salida. "
            "Próxima ventana de hoy: entrada de 09:00 - 09:10.");
   CHECK(AyudaMenu::registrar(sistema, "07:05", true));
   CHECK(AyudaMenu::motivo(sistema, "08:59", false)
         == "a las 08:59 no tiene ninguna ventana de salida abierta (se abre al terminar la clase y dura "
            "10 minutos). Próxima ventana de hoy: salida de 09:00 - 09:10.");
   CHECK(AyudaMenu::motivo(sistema, "09:10", false) == "");
   CHECK(AyudaMenu::registrar(sistema, "09:05", false));
   CHECK(AyudaMenu::motivo(sistema, "09:06", false)
         == "ya registró la salida de la franja de las 07:00. Próxima ventana de hoy: entrada de 09:00 - 09:10.");
   delete sistema;
}

// Verifica que el motivo del menú nunca contradiga al sistema: en cada minuto del día, una entrada o
// una salida sin motivo de rechazo se acepta, y una con motivo se rechaza.
TEST_CASE("Menu_motivoRechazo_coincideConElSistema")
{
   bool coincide = true;
   for (int minuto = 0; minuto < 24 * 60; minuto++)
   {
      for (int tipo = 0; tipo < 2; tipo++)
      {
         // Sistema nuevo en cada vuelta, con la entrada de las 07:05 hecha
         SistemaAsistencia* sistema = AyudaMenu::sistemaDosFranjas();
         AyudaMenu::registrar(sistema, "07:05", true);
         Hora* hora = new Hora(minuto / 60, minuto % 60);
         bool sinMotivo = AyudaMenu::motivo(sistema, hora->toString(), tipo == 1) == "";
         bool aceptada = AyudaMenu::registrar(sistema, hora->toString(), tipo == 1);
         coincide = coincide && (sinMotivo == aceptada);
         delete hora;
         delete sistema;
      }
   }
   CHECK(coincide);
}

// ---------------------------------------------------------------------
// Tarjeta gráfica y cálculos de la ventana (decisiones 51 y 52)
// ---------------------------------------------------------------------

// Verifica que NVIDIA, AMD y RADEON activen el modo avanzado sin importar las mayúsculas, también
// cuando aparecen junto a otra tarjeta.
TEST_CASE("Menu_esModoAvanzado_marcasAceptadas")
{
   CHECK(Menu::esModoAvanzado("NVIDIA GeForce RTX 3060"));
   CHECK(Menu::esModoAvanzado("nvidia quadro"));
   CHECK(Menu::esModoAvanzado("AMD Custom GPU"));
   CHECK(Menu::esModoAvanzado("Radeon RX 580"));
   CHECK(Menu::esModoAvanzado("Intel(R) UHD Graphics / NVIDIA GeForce MX250"));
}

// Verifica que otras tarjetas y un nombre vacío (no se pudo leer) usen el modo básico.
TEST_CASE("Menu_esModoAvanzado_otras")
{
   CHECK_FALSE(Menu::esModoAvanzado("Intel(R) UHD Graphics"));
   CHECK_FALSE(Menu::esModoAvanzado("Microsoft Basic Display Adapter"));
   CHECK_FALSE(Menu::esModoAvanzado(""));
}

// Verifica los centros de 4 partes en 800 píxeles, con y sin margen, un solo elemento (al centro) y
// total 0 (no divide para cero).
TEST_CASE("Menu_posicionEnArea_centros")
{
   CHECK(Menu::posicionEnArea(0, 4, 800, 0) == 100);
   CHECK(Menu::posicionEnArea(1, 4, 800, 0) == 300);
   CHECK(Menu::posicionEnArea(3, 4, 800, 0) == 700);
   CHECK(Menu::posicionEnArea(0, 4, 800, 40) == 130);   // 40 + 720 / 8
   CHECK(Menu::posicionEnArea(0, 1, 800, 40) == 400);
   CHECK(Menu::posicionEnArea(0, 0, 800, 40) == 400);
}

// Verifica que la posición sea proporcional al tamaño (al doble de ancho, el doble de lejos) y que todas
// las posiciones queden ordenadas y dentro del área, sea grande o pequeña.
TEST_CASE("Menu_posicionEnArea_seAdaptaAlTamano")
{
   CHECK(Menu::posicionEnArea(2, 7, 1400, 0) == 2 * Menu::posicionEnArea(2, 7, 700, 0));
   bool correcto = true;
   for (int tamano = 200; tamano <= 2000; tamano += 100)
   {
      int anterior = 0;
      for (int i = 0; i < 7; i++)
      {
         int posicion = Menu::posicionEnArea(i, 7, tamano, 30);
         correcto = correcto && posicion > anterior && posicion > 30 && posicion < tamano - 30;
         anterior = posicion;
      }
   }
   CHECK(correcto);
}

// Verifica el tamaño de la letra: límite inferior 8, límite superior 22, limitado por el ancho
// (144 * 10 / 72 = 20) y limitado por el alto (45 / 3 = 15).
TEST_CASE("Menu_tamanoLetra_limites")
{
   CHECK(Menu::tamanoLetra(10, 500, 10) == 8);
   CHECK(Menu::tamanoLetra(0, 0, 10) == 8);
   CHECK(Menu::tamanoLetra(2000, 2000, 10) == 22);
   CHECK(Menu::tamanoLetra(144, 500, 10) == 20);
   CHECK(Menu::tamanoLetra(2000, 45, 10) == 15);
}
