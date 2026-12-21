// Archivo: test_Menu.cpp
// Pruebas de unidad de la clase Menu. Solo se prueba la parte sin interacción
// (construcción, destrucción y motivoRechazo); los cálculos de la ventana se prueban en test_VentanaGrafica.cpp.
// Los menús, la lectura de datos y el uso de la fecha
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
                             std::string fecha = "2026-11-10", std::string cedula = "1710034065")
   {
      Hora* hora = new Hora(hhmm);
      std::string texto = Menu::motivoRechazo(sistema, cedula, fecha, hora, entrada);
      delete hora;
      return texto;
   }

   // Registra una entrada o una salida en el martes 2026-11-10 y devuelve si el sistema la aceptó.
   static bool registrar(SistemaAsistencia* sistema, std::string hhmm, bool entrada)
   {
      Hora* hora = new Hora(hhmm);
      bool aceptada = entrada ? sistema->registrarEntrada("1710034065", "2026-11-10", hora)
                              : sistema->registrarSalida("1710034065", "2026-11-10", hora);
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
   CHECK(AyudaMenu::motivo(sistema, "07:05", true, "2026-11-10", "0926687856")
         == "el profesor no tiene franjas asignadas.");
   delete sistema;
}

// Verifica el motivo del feriado nacional (decisión 58): con el nombre del feriado, en entrada y salida.
// Va después del fin de semana: el 25 de diciembre de 2027 es sábado, así que gana el aviso del fin de semana.
// Y va después del profesor: una cédula no registrada sigue dando ese motivo.
TEST_CASE("Menu_motivoRechazo_feriado")
{
   SistemaAsistencia* sistema = AyudaMenu::sistemaDosFranjas();
   CHECK(AyudaMenu::motivo(sistema, "07:05", true, "2026-11-03")
         == "hoy es feriado nacional: Independencia de Cuenca. No se puede registrar asistencia.");
   CHECK(AyudaMenu::motivo(sistema, "09:05", false, "2026-12-25")
         == "hoy es feriado nacional: Navidad. No se puede registrar asistencia.");
   CHECK(AyudaMenu::motivo(sistema, "07:05", true, "2027-12-25")
         == "no se puede registrar asistencia en sábado ni domingo.");
   CHECK(AyudaMenu::motivo(sistema, "07:05", true, "2026-11-03", "0502341175")
         == "el profesor no está registrado.");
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
