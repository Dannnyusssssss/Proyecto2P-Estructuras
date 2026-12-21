// Archivo: test_SistemaAsistencia.cpp
// Pruebas de unidad de la clase SistemaAsistencia: alta de profesores y franjas, registro de
// entrada y salida con las ventanas de 10 minutos, duplicados, flujo completo y listados.
// Ninguna prueba usa el reloj real: la fecha y la hora se pasan siempre como parámetros.
// Regla de memoria (decisión 4): si agregar... devuelve false, la prueba libera el objeto.

#include "doctest.h"
#include "SistemaAsistencia.h"
#include "Profesor.h"
#include "FranjaHoraria.h"
#include "Hora.h"
#include <iostream>
#include <sstream>
#include <string>

// Clase auxiliar de prueba con métodos static para preparar el sistema y registrar
// sin repetir la gestión de memoria en cada prueba.
class AyudaSistema
{
public:
   // Intenta agregar un profesor; si el sistema lo rechaza, lo libera aquí.
   static bool agregarProfesor(SistemaAsistencia* sistema, std::string cedula,
                               std::string nombre = "Juan", std::string apellido = "Pérez")
   {
      Profesor* profesor = new Profesor(cedula, nombre, apellido);
      bool aceptado = sistema->agregarProfesor(profesor);
      if (!aceptado)
      {
         delete profesor;
      }
      return aceptado;
   }

   // Intenta agregar la franja "HH:MM"-"HH:MM" al profesor; si se rechaza, la libera aquí.
   static bool agregarFranja(SistemaAsistencia* sistema, std::string cedula,
                             std::string inicio, std::string fin, std::string aula = "A-101")
   {
      FranjaHoraria* franja = new FranjaHoraria(new Hora(inicio), new Hora(fin), aula, cedula);
      bool aceptada = sistema->agregarFranja(cedula, franja);
      if (!aceptada)
      {
         delete franja;
      }
      return aceptada;
   }

   // Registra la entrada a la hora "HH:MM" y libera la hora (el sistema solo la consulta).
   static bool entrada(SistemaAsistencia* sistema, std::string cedula, std::string fecha, std::string hhmm)
   {
      Hora* hora = new Hora(hhmm);
      bool resultado = sistema->registrarEntrada(cedula, fecha, hora);
      delete hora;
      return resultado;
   }

   // Registra la salida a la hora "HH:MM" y libera la hora (el sistema solo la consulta).
   static bool salida(SistemaAsistencia* sistema, std::string cedula, std::string fecha, std::string hhmm)
   {
      Hora* hora = new Hora(hhmm);
      bool resultado = sistema->registrarSalida(cedula, fecha, hora);
      delete hora;
      return resultado;
   }

   // Crea un sistema con el profesor 1710034065 y la franja 07:00-09:00.
   static SistemaAsistencia* sistemaConFranja(void)
   {
      SistemaAsistencia* sistema = new SistemaAsistencia();
      agregarProfesor(sistema, "1710034065");
      agregarFranja(sistema, "1710034065", "07:00", "09:00");
      return sistema;
   }
};

// Clase auxiliar de prueba que redirige std::cout a un buffer mientras existe.
class CapturaSalidaSistema
{
public:
   // Guarda el buffer original de std::cout y lo reemplaza por el interno.
   CapturaSalidaSistema() : original(std::cout.rdbuf(buffer.rdbuf())) {}

   // Devuelve std::cout a su buffer original.
   ~CapturaSalidaSistema()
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

// ---------------------------------------------------------------------
// Constructor y destructor
// ---------------------------------------------------------------------

// Verifica que un sistema nuevo no tenga asistencias y que se destruya sin fallar.
TEST_CASE("SistemaAsistencia_constructor_vacio")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarAsistencias();
      impreso = captura.texto();
   }
   CHECK(impreso == "No hay asistencias registradas.\n");
   CHECK_NOTHROW(delete sistema);
}

// Verifica que destruir un sistema con profesores, franjas y asistencias no falle:
// el destructor libera todo en cascada.
TEST_CASE("SistemaAsistencia_destructor_conDatos")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:05");
   CHECK_NOTHROW(delete sistema);
}

// ---------------------------------------------------------------------
// agregarProfesor
// ---------------------------------------------------------------------

// Verifica que se acepte un profesor con cédula real y nombre y apellido válidos.
TEST_CASE("SistemaAsistencia_agregarProfesor_valido")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   CHECK(AyudaSistema::agregarProfesor(sistema, "1710034065", "Juan", "Pérez") == true);
   CHECK(AyudaSistema::agregarProfesor(sistema, "0926687856", "María José", "Ñañez") == true);
   delete sistema;
}

// Verifica que se rechace una segunda alta con la misma cédula.
TEST_CASE("SistemaAsistencia_agregarProfesor_cedulaDuplicada")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   CHECK(AyudaSistema::agregarProfesor(sistema, "1710034065", "Juan", "Pérez") == true);
   CHECK(AyudaSistema::agregarProfesor(sistema, "1710034065", "Ana", "López") == false);
   delete sistema;
}

// Verifica que se rechacen cédulas inválidas: verificador incorrecto, provincia inexistente y vacía.
TEST_CASE("SistemaAsistencia_agregarProfesor_cedulaInvalida")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   CHECK(AyudaSistema::agregarProfesor(sistema, "1710034066") == false);
   CHECK(AyudaSistema::agregarProfesor(sistema, "2510034065") == false);
   CHECK(AyudaSistema::agregarProfesor(sistema, "") == false);
   delete sistema;
}

// Verifica que se rechace un nombre con números.
TEST_CASE("SistemaAsistencia_agregarProfesor_nombreConNumeros")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   CHECK(AyudaSistema::agregarProfesor(sistema, "1710034065", "Juan3", "Pérez") == false);
   delete sistema;
}

// Verifica que se rechace un apellido inválido (vacío o con símbolos).
TEST_CASE("SistemaAsistencia_agregarProfesor_apellidoInvalido")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   CHECK(AyudaSistema::agregarProfesor(sistema, "1710034065", "Juan", "") == false);
   CHECK(AyudaSistema::agregarProfesor(sistema, "1710034065", "Juan", "Pérez!") == false);
   delete sistema;
}

// Verifica que agregar nullptr devuelva false sin fallar.
TEST_CASE("SistemaAsistencia_agregarProfesor_nulo")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   CHECK(sistema->agregarProfesor(nullptr) == false);
   delete sistema;
}

// Verifica que un profesor rechazado NO sea liberado por el sistema: la prueba aún puede usarlo.
TEST_CASE("SistemaAsistencia_agregarProfesor_rechazadoNoSeLibera")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   Profesor* invalido = new Profesor("123", "Juan", "Pérez");
   CHECK(sistema->agregarProfesor(invalido) == false);
   CHECK(invalido->getCedula() == "123");   // sigue vivo
   delete invalido;
   delete sistema;
}

// ---------------------------------------------------------------------
// agregarFranja
// ---------------------------------------------------------------------

// Verifica que se acepte una franja predefinida para un profesor existente.
TEST_CASE("SistemaAsistencia_agregarFranja_profesorExistente")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   CHECK(AyudaSistema::agregarFranja(sistema, "1710034065", "07:00", "09:00") == true);
   delete sistema;
}

// Verifica que se rechace la franja de un profesor que no está registrado.
TEST_CASE("SistemaAsistencia_agregarFranja_profesorInexistente")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   CHECK(AyudaSistema::agregarFranja(sistema, "1710034065", "07:00", "09:00") == false);
   delete sistema;
}

// Verifica que se rechace un aula con formato inválido.
TEST_CASE("SistemaAsistencia_agregarFranja_aulaInvalida")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   CHECK(AyudaSistema::agregarFranja(sistema, "1710034065", "07:00", "09:00", "A 101!") == false);
   CHECK(AyudaSistema::agregarFranja(sistema, "1710034065", "07:00", "09:00", "") == false);
   delete sistema;
}

// Verifica que el sistema respete las reglas del profesor: franja no predefinida y duplicada.
TEST_CASE("SistemaAsistencia_agregarFranja_rechazadaPorProfesor")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   CHECK(AyudaSistema::agregarFranja(sistema, "1710034065", "08:00", "10:00") == false);
   CHECK(AyudaSistema::agregarFranja(sistema, "1710034065", "07:00", "09:00") == true);
   CHECK(AyudaSistema::agregarFranja(sistema, "1710034065", "07:00", "09:00") == false);
   delete sistema;
}

// Verifica que agregar una franja nullptr devuelva false sin fallar.
TEST_CASE("SistemaAsistencia_agregarFranja_nula")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   CHECK(sistema->agregarFranja("1710034065", nullptr) == false);
   delete sistema;
}

// ---------------------------------------------------------------------
// agregarFranja: aula ocupada (decisión 25)
// Siempre con dos profesores distintos. El primero recibe la franja con el ayudante;
// para el segundo la franja se crea a mano, para poder revisarla y liberarla si se rechaza.
// Se guarda el puntero al segundo profesor solo para consultar sus franjas: el sistema es su dueño.
// ---------------------------------------------------------------------

// Verifica que se rechace la misma aula en la misma franja para otro profesor, que ese
// profesor no reciba la franja y que quien llamó la conserve (decisión 4).
TEST_CASE("SistemaAsistencia_agregarFranja_aulaOcupadaMismaFranja")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();   // 1710034065, 07:00-09:00, A-101
   Profesor* segundo = new Profesor("0926687856", "Ana", "López");
   REQUIRE(sistema->agregarProfesor(segundo) == true);              // el sistema pasa a ser su dueño

   FranjaHoraria* franja = new FranjaHoraria(new Hora(7, 0), new Hora(9, 0), "A-101", "0926687856");
   CHECK(sistema->agregarFranja("0926687856", franja) == false);    // A-101 ya está ocupada a las 07:00
   CHECK(segundo->getFranjas()->estaVacia() == true);               // el segundo no recibió la franja
   CHECK(franja->getAula() == "A-101");                             // la franja sigue intacta en manos de la prueba
   delete franja;                                                   // rechazada: la libera quien llamó
   delete sistema;
}

// Verifica que "a-101" se considere la misma aula que "A-101" (no distingue mayúsculas).
TEST_CASE("SistemaAsistencia_agregarFranja_aulaOcupadaDistintaMayuscula")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();   // 1710034065, 07:00-09:00, A-101
   Profesor* segundo = new Profesor("0926687856", "Ana", "López");
   REQUIRE(sistema->agregarProfesor(segundo) == true);

   FranjaHoraria* franja = new FranjaHoraria(new Hora(7, 0), new Hora(9, 0), "a-101", "0926687856");
   CHECK(sistema->agregarFranja("0926687856", franja) == false);    // a-101 es la misma aula que A-101
   CHECK(segundo->getFranjas()->estaVacia() == true);
   // Paso 38b: el aula se normaliza a mayúsculas al validarla, aunque la franja se rechace (misma aula)
   CHECK(franja->getAula() == "A-101");
   delete franja;
   delete sistema;
}

// Verifica que "C-301" se considere la misma aula que "c-301" (la letra en minúscula y en mayúscula).
TEST_CASE("SistemaAsistencia_agregarFranja_aulaOcupadaC301")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   REQUIRE(AyudaSistema::agregarFranja(sistema, "1710034065", "07:00", "09:00", "c-301") == true);
   Profesor* segundo = new Profesor("0926687856", "Ana", "López");
   REQUIRE(sistema->agregarProfesor(segundo) == true);

   FranjaHoraria* franja = new FranjaHoraria(new Hora(7, 0), new Hora(9, 0), "C-301", "0926687856");
   CHECK(sistema->agregarFranja("0926687856", franja) == false);    // C-301 es la misma aula que c-301
   CHECK(segundo->getFranjas()->estaVacia() == true);
   CHECK(franja->getAula() == "C-301");
   delete franja;
   delete sistema;
}

// Verifica que la misma aula sí se pueda usar en otra franja: a las 09:00 el aula está libre.
TEST_CASE("SistemaAsistencia_agregarFranja_mismaAulaOtraFranja")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();   // 1710034065, 07:00-09:00, A-101
   Profesor* segundo = new Profesor("0926687856", "Ana", "López");
   REQUIRE(sistema->agregarProfesor(segundo) == true);

   FranjaHoraria* franja = new FranjaHoraria(new Hora(9, 0), new Hora(11, 0), "A-101", "0926687856");
   bool aceptada = sistema->agregarFranja("0926687856", franja);
   CHECK(aceptada == true);                                         // otra franja: no hay choque
   CHECK(segundo->getFranjas()->getTamanio() == 1);                 // el segundo recibió la franja
   if (!aceptada)
   {
      delete franja;   // solo si se rechazara la conserva la prueba (evita una fuga si falla)
   }
   delete sistema;     // si se aceptó, la libera el profesor al destruirse el sistema
}

// Verifica que otra aula sí se pueda usar en la misma franja por otro profesor.
TEST_CASE("SistemaAsistencia_agregarFranja_otraAulaMismaFranja")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();   // 1710034065, 07:00-09:00, A-101
   Profesor* segundo = new Profesor("0926687856", "Ana", "López");
   REQUIRE(sistema->agregarProfesor(segundo) == true);

   FranjaHoraria* franja = new FranjaHoraria(new Hora(7, 0), new Hora(9, 0), "B-202", "0926687856");
   bool aceptada = sistema->agregarFranja("0926687856", franja);
   CHECK(aceptada == true);                                         // aulas distintas: no hay choque
   CHECK(segundo->getFranjas()->getTamanio() == 1);
   if (!aceptada)
   {
      delete franja;
   }
   delete sistema;
}

// ---------------------------------------------------------------------
// registrarEntrada
// ---------------------------------------------------------------------

// Verifica que se acepte la entrada a tiempo, en el límite inferior de la ventana (07:00).
TEST_CASE("SistemaAsistencia_registrarEntrada_aTiempoInicio")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   CHECK(AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:00") == true);
   delete sistema;
}

// Verifica que se acepte la entrada en el límite superior de la ventana (07:10, incluido).
TEST_CASE("SistemaAsistencia_registrarEntrada_aTiempoLimite")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   CHECK(AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:10") == true);
   delete sistema;
}

// Verifica que se rechace la entrada tarde (07:11): fuera de la ventana no se marca atrasado.
TEST_CASE("SistemaAsistencia_registrarEntrada_tarde")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   CHECK(AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:11") == false);
   delete sistema;
}

// Verifica que se rechace la entrada de una cédula que no está registrada.
TEST_CASE("SistemaAsistencia_registrarEntrada_profesorInexistente")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   CHECK(AyudaSistema::entrada(sistema, "0926687856", "2026-11-10", "07:05") == false);
   delete sistema;
}

// Verifica que se rechace la entrada a una hora en la que el profesor no tiene franja.
TEST_CASE("SistemaAsistencia_registrarEntrada_sinFranjaAEsaHora")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   CHECK(AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "11:00") == false);
   delete sistema;
}

// Verifica que se rechace una segunda entrada en la misma franja y fecha
// (no puede haber dos asistencias con la misma cédula + fecha + franja).
TEST_CASE("SistemaAsistencia_registrarEntrada_duplicada")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   CHECK(AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:01") == true);
   CHECK(AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:08") == false);
   delete sistema;
}

// Verifica que tampoco se pueda volver a registrar la entrada después de completar la asistencia.
TEST_CASE("SistemaAsistencia_registrarEntrada_trasCompleta")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:01");
   AyudaSistema::salida(sistema, "1710034065", "2026-11-10", "09:01");
   CHECK(AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:05") == false);
   delete sistema;
}

// Verifica que se rechace una fecha inválida (formato incorrecto o fecha inexistente).
TEST_CASE("SistemaAsistencia_registrarEntrada_fechaInvalida")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   CHECK(AyudaSistema::entrada(sistema, "1710034065", "03-11-2026", "07:05") == false);
   CHECK(AyudaSistema::entrada(sistema, "1710034065", "2026-02-29", "07:05") == false);
   CHECK(AyudaSistema::entrada(sistema, "1710034065", "", "07:05") == false);
   delete sistema;
}

// Verifica que con hora nullptr se rechace sin fallar.
TEST_CASE("SistemaAsistencia_registrarEntrada_horaNula")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   CHECK(sistema->registrarEntrada("1710034065", "2026-11-10", nullptr) == false);
   delete sistema;
}

// Verifica que la misma franja en fechas distintas genere asistencias distintas:
// la clave incluye la fecha, así que el día siguiente se puede volver a registrar.
TEST_CASE("SistemaAsistencia_registrarEntrada_otraFecha")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   CHECK(AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:05") == true);
   CHECK(AyudaSistema::entrada(sistema, "1710034065", "2026-11-04", "07:05") == true);
   delete sistema;
}

// ---------------------------------------------------------------------
// registrarSalida
// ---------------------------------------------------------------------

// Verifica que se acepte la salida a tiempo después de la entrada (límites 09:00 y 09:10).
TEST_CASE("SistemaAsistencia_registrarSalida_aTiempo")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:05");
   CHECK(AyudaSistema::salida(sistema, "1710034065", "2026-11-10", "09:10") == true);
   delete sistema;
}

// Verifica que se rechace la salida sin entrada previa en esa franja y fecha.
TEST_CASE("SistemaAsistencia_registrarSalida_sinEntrada")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   CHECK(AyudaSistema::salida(sistema, "1710034065", "2026-11-10", "09:00") == false);
   delete sistema;
}

// Verifica que la entrada de otra fecha no sirva para registrar la salida de hoy.
TEST_CASE("SistemaAsistencia_registrarSalida_entradaDeOtraFecha")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:05");
   CHECK(AyudaSistema::salida(sistema, "1710034065", "2026-11-04", "09:00") == false);
   delete sistema;
}

// Verifica que se rechace la salida fuera de la ventana: antes (08:59) y después (09:11).
TEST_CASE("SistemaAsistencia_registrarSalida_fueraDeVentana")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:05");
   CHECK(AyudaSistema::salida(sistema, "1710034065", "2026-11-10", "08:59") == false);
   CHECK(AyudaSistema::salida(sistema, "1710034065", "2026-11-10", "09:11") == false);
   // La asistencia sigue esperando la salida: dentro de la ventana todavía se acepta
   CHECK(AyudaSistema::salida(sistema, "1710034065", "2026-11-10", "09:00") == true);
   delete sistema;
}

// Verifica que se rechace una segunda salida: la asistencia ya está completa.
TEST_CASE("SistemaAsistencia_registrarSalida_duplicada")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:05");
   CHECK(AyudaSistema::salida(sistema, "1710034065", "2026-11-10", "09:01") == true);
   CHECK(AyudaSistema::salida(sistema, "1710034065", "2026-11-10", "09:05") == false);
   delete sistema;
}

// Verifica que se rechace la salida de un profesor inexistente, con fecha inválida o con hora nula.
TEST_CASE("SistemaAsistencia_registrarSalida_datosInvalidos")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:05");
   CHECK(AyudaSistema::salida(sistema, "0926687856", "2026-11-10", "09:00") == false);
   CHECK(AyudaSistema::salida(sistema, "1710034065", "2026-13-03", "09:00") == false);
   CHECK(sistema->registrarSalida("1710034065", "2026-11-10", nullptr) == false);
   delete sistema;
}

// ---------------------------------------------------------------------
// existeProfesor (decisión 28)
// ---------------------------------------------------------------------

// Verifica que en un sistema sin profesores ninguna cédula exista, aunque sea una cédula real.
TEST_CASE("SistemaAsistencia_existeProfesor_listaVacia")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   CHECK(sistema->existeProfesor("1710034065") == false);
   delete sistema;
}

// Verifica que, después de agregar un profesor, su cédula exista.
TEST_CASE("SistemaAsistencia_existeProfesor_registrado")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   REQUIRE(AyudaSistema::agregarProfesor(sistema, "1710034065") == true);
   CHECK(sistema->existeProfesor("1710034065") == true);
   delete sistema;
}

// Verifica que una cédula real pero distinta a la registrada no exista.
TEST_CASE("SistemaAsistencia_existeProfesor_cedulaDistinta")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   CHECK(sistema->existeProfesor("0926687856") == false);
   delete sistema;
}

// Verifica que la cédula vacía nunca exista, con la lista vacía y con profesores registrados.
TEST_CASE("SistemaAsistencia_existeProfesor_cedulaVacia")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   CHECK(sistema->existeProfesor("") == false);
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   CHECK(sistema->existeProfesor("") == false);
   delete sistema;
}

// Verifica que, con dos profesores registrados, existan ambas cédulas
// (la búsqueda encuentra tanto el primero como el último de la lista).
TEST_CASE("SistemaAsistencia_existeProfesor_dosProfesores")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   AyudaSistema::agregarProfesor(sistema, "0926687856", "Ana", "López");
   CHECK(sistema->existeProfesor("1710034065") == true);
   CHECK(sistema->existeProfesor("0926687856") == true);
   delete sistema;
}

// Verifica que un profesor rechazado por agregarProfesor (nombre con números) no quede registrado:
// existeProfesor solo mira la lista, y el rechazado nunca entró en ella.
TEST_CASE("SistemaAsistencia_existeProfesor_rechazadoNoExiste")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   CHECK(AyudaSistema::agregarProfesor(sistema, "1710034065", "Juan3") == false);
   CHECK(sistema->existeProfesor("1710034065") == false);
   delete sistema;
}

// ---------------------------------------------------------------------
// Fines de semana (decisión 26)
// En todas estas pruebas el profesor, la franja y la hora son válidos: el único motivo
// de rechazo posible es el día de la semana.
// ---------------------------------------------------------------------

// Verifica que se rechace la entrada en sábado (2026-11-07) aunque la hora esté en la ventana,
// y que el rechazo no deje creada ninguna asistencia.
TEST_CASE("SistemaAsistencia_registrarEntrada_sabado")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   CHECK(AyudaSistema::entrada(sistema, "1710034065", "2026-11-07", "07:05") == false);
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarAsistencias();
      impreso = captura.texto();
   }
   CHECK(impreso == "No hay asistencias registradas.\n");
   delete sistema;
}

// Verifica que se rechace la entrada en domingo (2026-11-08) y que no se cree ninguna asistencia.
TEST_CASE("SistemaAsistencia_registrarEntrada_domingo")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   CHECK(AyudaSistema::entrada(sistema, "1710034065", "2026-11-08", "07:05") == false);
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarAsistencias();
      impreso = captura.texto();
   }
   CHECK(impreso == "No hay asistencias registradas.\n");
   delete sistema;
}

// Verifica que la entrada en lunes (2026-11-09), con los mismos datos, sí se acepte:
// demuestra que el rechazo de las pruebas anteriores se debe solo al fin de semana.
TEST_CASE("SistemaAsistencia_registrarEntrada_lunes")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   CHECK(AyudaSistema::entrada(sistema, "1710034065", "2026-11-09", "07:05") == true);
   delete sistema;
}

// Verifica que se rechace la salida en sábado y en domingo, y que no se cree ninguna asistencia.
// Como en fin de semana no puede haber entrada, se intenta la salida directamente.
TEST_CASE("SistemaAsistencia_registrarSalida_finDeSemanaSinAsistencias")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   CHECK(AyudaSistema::salida(sistema, "1710034065", "2026-11-07", "09:05") == false);   // sábado
   CHECK(AyudaSistema::salida(sistema, "1710034065", "2026-11-08", "09:05") == false);   // domingo
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarAsistencias();
      impreso = captura.texto();
   }
   CHECK(impreso == "No hay asistencias registradas.\n");
   delete sistema;
}

// Verifica que, con una entrada registrada el viernes (2026-11-06), las salidas del sábado y del
// domingo se rechacen sin modificar la asistencia del viernes, que sigue esperando su salida.
TEST_CASE("SistemaAsistencia_registrarSalida_finDeSemanaNoModifica")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   CHECK(AyudaSistema::entrada(sistema, "1710034065", "2026-11-06", "07:05") == true);   // viernes
   CHECK(AyudaSistema::salida(sistema, "1710034065", "2026-11-07", "09:05") == false);   // sábado
   CHECK(AyudaSistema::salida(sistema, "1710034065", "2026-11-08", "09:05") == false);   // domingo
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarAsistencias();
      impreso = captura.texto();
   }
   // Solo existe la asistencia del viernes, todavía con la entrada y sin salida
   CHECK(impreso == "2026-11-06 | Cédula: 1710034065 | Franja: 07:00 | Entrada: 07:05 | "
                    "Salida: --:-- | Estado: Entrada registrada\n");
   delete sistema;
}

// ---------------------------------------------------------------------
// Flujo completo
// ---------------------------------------------------------------------

// Verifica el flujo completo con dos franjas consecutivas (7-9 y 9-11): cada franja se registra
// por separado. A las 09:02 la salida es de 7-9; a las 09:05 la entrada es de 9-11.
// Al final ambas asistencias deben aparecer completas.
TEST_CASE("SistemaAsistencia_flujoCompleto_franjasConsecutivas")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   REQUIRE(AyudaSistema::agregarProfesor(sistema, "1710034065", "Juan", "Pérez") == true);
   REQUIRE(AyudaSistema::agregarFranja(sistema, "1710034065", "07:00", "09:00", "A-101") == true);
   REQUIRE(AyudaSistema::agregarFranja(sistema, "1710034065", "09:00", "11:00", "B-202") == true);

   CHECK(AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:05") == true);   // entra a 7-9
   CHECK(AyudaSistema::salida(sistema, "1710034065", "2026-11-10", "09:02") == true);    // sale de 7-9
   CHECK(AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "09:05") == true);   // entra a 9-11
   CHECK(AyudaSistema::salida(sistema, "1710034065", "2026-11-10", "11:10") == true);    // sale de 9-11

   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarAsistencias();
      impreso = captura.texto();
   }
   CHECK(impreso ==
         "2026-11-10 | Cédula: 1710034065 | Franja: 07:00 | Entrada: 07:05 | Salida: 09:02 | Estado: Completa\n"
         "2026-11-10 | Cédula: 1710034065 | Franja: 09:00 | Entrada: 09:05 | Salida: 11:10 | Estado: Completa\n");
   delete sistema;
}

// ---------------------------------------------------------------------
// mostrarAsistencias y mostrarAsistenciaProfesor
// ---------------------------------------------------------------------

// Verifica que mostrarAsistencias muestre una asistencia con entrada y sin salida.
TEST_CASE("SistemaAsistencia_mostrarAsistencias_conRegistros")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:05");
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarAsistencias();
      impreso = captura.texto();
   }
   CHECK(impreso == "2026-11-10 | Cédula: 1710034065 | Franja: 07:00 | Entrada: 07:05 | "
                    "Salida: --:-- | Estado: Entrada registrada\n");
   delete sistema;
}

// Verifica que mostrarAsistenciaProfesor muestre solo las asistencias de esa cédula.
TEST_CASE("SistemaAsistencia_mostrarAsistenciaProfesor_filtraPorCedula")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   AyudaSistema::agregarProfesor(sistema, "0926687856", "Ana", "López");
   // Otra aula: A-101 ya la ocupa el primer profesor a las 07:00 (decisión 25)
   AyudaSistema::agregarFranja(sistema, "0926687856", "07:00", "09:00", "B-202");
   AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:05");
   AyudaSistema::entrada(sistema, "0926687856", "2026-11-10", "07:06");
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarAsistenciaProfesor("0926687856");
      impreso = captura.texto();
   }
   CHECK(impreso.find("0926687856") != std::string::npos);
   CHECK(impreso.find("1710034065") == std::string::npos);   // la otra cédula no aparece
   delete sistema;
}

// Verifica mostrarAsistencias con el reloj (paso 47): el mismo día, antes de las 09:10, la salida que falta
// de la franja 07:00 está "pendiente"; al día siguiente dice "no la marcó" y el estado es "Incompleta".
// La asistencia completa no cambia. La hora solo se consulta: la prueba la libera.
TEST_CASE("SistemaAsistencia_mostrarAsistencias_conReloj")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   AyudaSistema::entrada(sistema, "1710034065", "2026-11-09", "07:05");   // lunes: sale a tiempo
   AyudaSistema::salida(sistema, "1710034065", "2026-11-09", "09:02");
   AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:05");   // martes: sin salida
   Hora* ahora = new Hora("08:00");
   std::string mismoDia;
   std::string diaSiguiente;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarAsistencias("2026-11-10", ahora);
      mismoDia = captura.texto();
   }
   {
      CapturaSalidaSistema captura;
      sistema->mostrarAsistencias("2026-11-11", ahora);
      diaSiguiente = captura.texto();
   }
   CHECK(mismoDia == "2026-11-09 | Cédula: 1710034065 | Franja: 07:00 | Entrada: 07:05 | Salida: 09:02 | Estado: Completa\n"
                     "2026-11-10 | Cédula: 1710034065 | Franja: 07:00 | Entrada: 07:05 | "
                     "Salida: pendiente | Estado: Entrada registrada\n");
   CHECK(diaSiguiente.find("2026-11-10 | Cédula: 1710034065 | Franja: 07:00 | Entrada: 07:05 | "
                           "Salida: no la marcó | Estado: Incompleta\n") != std::string::npos);
   CHECK(diaSiguiente.find("Salida: 09:02 | Estado: Completa\n") != std::string::npos);
   delete ahora;
   delete sistema;
}

// Verifica mostrarAsistenciaProfesor con el reloj (paso 47): pasada la ventana de salida (09:11), la
// asistencia sin salida dice "no la marcó"; sin reloj (por defecto) sigue diciendo "--:--".
TEST_CASE("SistemaAsistencia_mostrarAsistenciaProfesor_conReloj")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:05");
   Hora* ahora = new Hora("09:11");
   std::string conReloj;
   std::string sinReloj;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarAsistenciaProfesor("1710034065", "2026-11-10", ahora);
      conReloj = captura.texto();
   }
   {
      CapturaSalidaSistema captura;
      sistema->mostrarAsistenciaProfesor("1710034065");
      sinReloj = captura.texto();
   }
   CHECK(conReloj.find("Salida: no la marcó | Estado: Incompleta\n") != std::string::npos);
   CHECK(sinReloj.find("Salida: --:-- | Estado: Entrada registrada\n") != std::string::npos);
   delete ahora;
   delete sistema;
}

// Verifica mostrarAsistenciasRegistro con el reloj (paso 47): se muestran en el orden en que se registraron
// (primero la del martes, luego la del lunes) y cada salida que falta se juzga por su propia fecha.
TEST_CASE("SistemaAsistencia_mostrarAsistenciasRegistro_conReloj")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:05");   // martes (hoy)
   AyudaSistema::entrada(sistema, "1710034065", "2026-11-09", "07:05");   // lunes (ya pasó)
   Hora* ahora = new Hora("08:00");
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarAsistenciasRegistro("2026-11-10", ahora);
      impreso = captura.texto();
   }
   CHECK(impreso == "2026-11-10 | Cédula: 1710034065 | Franja: 07:00 | Entrada: 07:05 | "
                    "Salida: pendiente | Estado: Entrada registrada\n"
                    "2026-11-09 | Cédula: 1710034065 | Franja: 07:00 | Entrada: 07:05 | "
                    "Salida: no la marcó | Estado: Incompleta\n");
   delete ahora;
   delete sistema;
}

// Verifica el mensaje cuando la cédula no tiene asistencias.
TEST_CASE("SistemaAsistencia_mostrarAsistenciaProfesor_sinRegistros")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarAsistenciaProfesor("1710034065");
      impreso = captura.texto();
   }
   CHECK(impreso == "No hay asistencias registradas para la cédula 1710034065.\n");
   delete sistema;
}

// ---------------------------------------------------------------------
// mostrarProfesores
// ---------------------------------------------------------------------

// Verifica el mensaje cuando no hay profesores registrados.
TEST_CASE("SistemaAsistencia_mostrarProfesores_vacio")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarProfesores();
      impreso = captura.texto();
   }
   CHECK(impreso == "No hay profesores registrados.\n");
   delete sistema;
}

// Verifica que se muestren todos los profesores en orden de registro, cada uno con sus franjas
// (o "Sin franjas asignadas"), usando el formato de Profesor::mostrar().
TEST_CASE("SistemaAsistencia_mostrarProfesores_conProfesores")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   AyudaSistema::agregarProfesor(sistema, "0926687856", "Ana", "López");
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarProfesores();
      impreso = captura.texto();
   }
   CHECK(impreso == "Cédula: 1710034065 | Nombre: Juan Pérez\n"
                    "  07:00 - 09:00 | Aula: A-101 | sin NRC\n"
                    "Cédula: 0926687856 | Nombre: Ana López\n"
                    "  Sin franjas asignadas\n");
   delete sistema;
}

// Verifica que un profesor rechazado no aparezca en la lista.
TEST_CASE("SistemaAsistencia_mostrarProfesores_noIncluyeRechazados")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034066", "Juan", "Pérez");   // verificador incorrecto
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarProfesores();
      impreso = captura.texto();
   }
   CHECK(impreso == "No hay profesores registrados.\n");
   delete sistema;
}

// ---------------------------------------------------------------------
// Árbol binario de profesores (ampliación, decisiones 33 y 34)
// ---------------------------------------------------------------------

// Clase auxiliar de prueba: registra las 7 cédulas de la sección 18.4 en ese orden.
class AyudaEstructuras
{
public:
   // Registra los 7 profesores; todos son válidos, así que el sistema los acepta.
   static void registrarSiete(SistemaAsistencia* sistema)
   {
      std::string cedulas[7] = {"1710034065", "0926687856", "2401178906", "0502341175",
                                "1309876546", "1804129532", "0104553219"};
      for (int i = 0; i < 7; i++)
      {
         AyudaSistema::agregarProfesor(sistema, *(cedulas + i));
      }
   }
};

// Verifica que buscarEnArbol encuentre un profesor y cuente las comparaciones del árbol:
// 1804129532 se encuentra en 3 (1710 -> 2401 -> 1804).
TEST_CASE("SistemaAsistencia_buscarEnArbol_encontrado")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaEstructuras::registrarSiete(sistema);
   int comparaciones = 0;
   CHECK(sistema->buscarEnArbol("1804129532", comparaciones));
   CHECK(comparaciones == 3);
   delete sistema;
}

// Verifica que una cédula no registrada no se encuentre en el árbol.
TEST_CASE("SistemaAsistencia_buscarEnArbol_inexistente")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaEstructuras::registrarSiete(sistema);
   int comparaciones = 0;
   CHECK_FALSE(sistema->buscarEnArbol("1710034066", comparaciones));
   CHECK(comparaciones > 0);   // sí recorrió un camino del árbol antes de rendirse
   delete sistema;
}

// Verifica que con el sistema vacío no se encuentre nada y no haya comparaciones.
TEST_CASE("SistemaAsistencia_buscarEnArbol_sistemaVacio")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   int comparaciones = -1;
   CHECK_FALSE(sistema->buscarEnArbol("1710034065", comparaciones));
   CHECK(comparaciones == 0);
   delete sistema;
}

// Verifica la sincronía (decisión 33): un profesor rechazado (cédula duplicada o inválida)
// no entra al árbol, así que el árbol sigue teniendo solo al primero.
TEST_CASE("SistemaAsistencia_buscarEnArbol_rechazadoNoSeIndexa")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   AyudaSistema::agregarProfesor(sistema, "1710034065");   // duplicado: rechazado
   AyudaSistema::agregarProfesor(sistema, "1710034066");   // verificador incorrecto: rechazado
   int comparaciones = 0;
   CHECK_FALSE(sistema->buscarEnArbol("1710034066", comparaciones));
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarArbol();
      impreso = captura.texto();
   }
   CHECK(impreso.find("Inorden:   1710034065\n") != std::string::npos);   // un solo profesor
   delete sistema;
}

// Verifica el mensaje de mostrarArbol cuando no hay profesores.
TEST_CASE("SistemaAsistencia_mostrarArbol_vacio")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarArbol();
      impreso = captura.texto();
   }
   CHECK(impreso == "No hay profesores registrados.\n");
   delete sistema;
}

// Verifica que mostrarArbol dibuje el árbol y muestre los tres recorridos de las 7 cédulas.
TEST_CASE("SistemaAsistencia_mostrarArbol_conProfesores")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaEstructuras::registrarSiete(sistema);
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarArbol();
      impreso = captura.texto();
   }
   CHECK(impreso.find("1710034065\n├── (izq) 0926687856\n") != std::string::npos);
   CHECK(impreso.find("Preorden:  1710034065 0926687856 0502341175 0104553219 1309876546 2401178906 1804129532\n")
         != std::string::npos);
   CHECK(impreso.find("Inorden:   0104553219 0502341175 0926687856 1309876546 1710034065 1804129532 2401178906\n")
         != std::string::npos);
   CHECK(impreso.find("Postorden: 0104553219 0502341175 1309876546 0926687856 1804129532 2401178906 1710034065\n")
         != std::string::npos);
   delete sistema;
}

// Verifica que existeProfesor (que ahora busca en el árbol) siga funcionando con varios profesores.
TEST_CASE("SistemaAsistencia_existeProfesor_conArbolSieteProfesores")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaEstructuras::registrarSiete(sistema);
   CHECK(sistema->existeProfesor("0104553219"));
   CHECK(sistema->existeProfesor("2401178906"));
   CHECK_FALSE(sistema->existeProfesor("0000000001"));
   delete sistema;
}

// ---------------------------------------------------------------------
// Trie de cédulas (ampliación, decisión 35)
// ---------------------------------------------------------------------

// Verifica el mensaje de mostrarTrie cuando no hay profesores.
TEST_CASE("SistemaAsistencia_mostrarTrie_vacio")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarTrie();
      impreso = captura.texto();
   }
   CHECK(impreso == "No hay profesores registrados.\n");
   delete sistema;
}

// Verifica que mostrarTrie dibuje el trie y liste las 7 cédulas ordenadas con radix.
TEST_CASE("SistemaAsistencia_mostrarTrie_cedulasOrdenadas")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaEstructuras::registrarSiete(sistema);
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarTrie();
      impreso = captura.texto();
   }
   CHECK(impreso.find("└── 2401178906 → 2401178906\n") != std::string::npos);
   CHECK(impreso.find("Cédulas ordenadas (radix): 0104553219 0502341175 0926687856 1309876546 "
                      "1710034065 1804129532 2401178906\n") != std::string::npos);
   delete sistema;
}

// Verifica la sincronía (decisión 33): un profesor rechazado no entra al trie.
TEST_CASE("SistemaAsistencia_mostrarTrie_rechazadoNoSeIndexa")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   AyudaSistema::agregarProfesor(sistema, "1710034065", "Juan3", "Pérez");   // duplicado y nombre inválido
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarTrie();
      impreso = captura.texto();
   }
   CHECK(impreso.find("Cédulas ordenadas (radix): 1710034065\n") != std::string::npos);
   delete sistema;
}

// ---------------------------------------------------------------------
// Búsqueda secuencial y binaria (ampliación, decisión 36)
// ---------------------------------------------------------------------

// Verifica las tres búsquedas de 1804129532 con las 7 cédulas registradas en orden:
// secuencial 6 (es el sexto registrado), binaria 2 (medio 1309, luego medio 1804) y árbol 3.
TEST_CASE("SistemaAsistencia_buscarSecuencialBinaria_compararComparaciones")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaEstructuras::registrarSiete(sistema);
   int secuencial = 0;
   int binaria = 0;
   int arbol = 0;
   CHECK(sistema->buscarSecuencial("1804129532", secuencial));
   CHECK(sistema->buscarBinaria("1804129532", binaria));
   CHECK(sistema->buscarEnArbol("1804129532", arbol));
   CHECK(secuencial == 6);
   CHECK(binaria == 2);
   CHECK(arbol == 3);
   delete sistema;
}

// Verifica el primero y el último en orden de registro con la búsqueda secuencial:
// 1710034065 se encuentra en 1 comparación y 0104553219 en 7.
TEST_CASE("SistemaAsistencia_buscarSecuencial_primeroYUltimo")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaEstructuras::registrarSiete(sistema);
   int comparaciones = 0;
   CHECK(sistema->buscarSecuencial("1710034065", comparaciones));
   CHECK(comparaciones == 1);
   CHECK(sistema->buscarSecuencial("0104553219", comparaciones));
   CHECK(comparaciones == 7);
   delete sistema;
}

// Verifica la búsqueda binaria en el medio (1309876546, posición 3: 1 comparación),
// en el primero del arreglo ordenado (0104553219: 3) y en el último (2401178906: 3).
TEST_CASE("SistemaAsistencia_buscarBinaria_medioPrimeroUltimo")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaEstructuras::registrarSiete(sistema);
   int comparaciones = 0;
   CHECK(sistema->buscarBinaria("1309876546", comparaciones));
   CHECK(comparaciones == 1);
   CHECK(sistema->buscarBinaria("0104553219", comparaciones));
   CHECK(comparaciones == 3);
   CHECK(sistema->buscarBinaria("2401178906", comparaciones));
   CHECK(comparaciones == 3);
   delete sistema;
}

// Verifica que una cédula no registrada no se encuentre con ninguna de las tres:
// la secuencial revisa los 7 y la binaria descarta mitades hasta quedarse sin elementos (3).
TEST_CASE("SistemaAsistencia_buscarSecuencialBinaria_inexistente")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaEstructuras::registrarSiete(sistema);
   int secuencial = 0;
   int binaria = 0;
   int arbol = 0;
   CHECK_FALSE(sistema->buscarSecuencial("1710034066", secuencial));
   CHECK_FALSE(sistema->buscarBinaria("1710034066", binaria));
   CHECK_FALSE(sistema->buscarEnArbol("1710034066", arbol));
   CHECK(secuencial == 7);
   CHECK(binaria == 3);
   delete sistema;
}

// Verifica que con el sistema vacío ninguna búsqueda encuentre nada ni haga comparaciones.
TEST_CASE("SistemaAsistencia_buscarSecuencialBinaria_sistemaVacio")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   int secuencial = -1;
   int binaria = -1;
   CHECK_FALSE(sistema->buscarSecuencial("1710034065", secuencial));
   CHECK_FALSE(sistema->buscarBinaria("1710034065", binaria));
   CHECK(secuencial == 0);
   CHECK(binaria == 0);
   delete sistema;
}

// Verifica las búsquedas con un solo profesor: 1 comparación si está; si no está, la secuencial
// y la binaria hacen también 1 comparación antes de rendirse.
TEST_CASE("SistemaAsistencia_buscarSecuencialBinaria_unSoloProfesor")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   int comparaciones = 0;
   CHECK(sistema->buscarSecuencial("1710034065", comparaciones));
   CHECK(comparaciones == 1);
   CHECK(sistema->buscarBinaria("1710034065", comparaciones));
   CHECK(comparaciones == 1);
   CHECK_FALSE(sistema->buscarSecuencial("0926687856", comparaciones));
   CHECK(comparaciones == 1);
   CHECK_FALSE(sistema->buscarBinaria("0926687856", comparaciones));
   CHECK(comparaciones == 1);
   delete sistema;
}

// Verifica la sincronía (decisión 33): un profesor rechazado por duplicado no entra a los índices,
// así que la binaria (que usa el trie) sigue viendo un solo profesor.
TEST_CASE("SistemaAsistencia_buscarBinaria_rechazadoNoSeIndexa")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   CHECK_FALSE(AyudaSistema::agregarProfesor(sistema, "1710034065", "Ana", "López"));   // duplicado
   int comparaciones = 0;
   CHECK(sistema->buscarBinaria("1710034065", comparaciones));
   CHECK(comparaciones == 1);   // con dos copias el medio no sería el único elemento
   CHECK(sistema->buscarSecuencial("1710034065", comparaciones));
   CHECK(comparaciones == 1);
   delete sistema;
}

// ---------------------------------------------------------------------
// Hash abierto de asistencias (ampliación, decisión 37)
// ---------------------------------------------------------------------

// Verifica existeAsistencia antes y después de registrar la entrada (sincronía, decisión 33).
TEST_CASE("SistemaAsistencia_existeAsistencia_antesYDespuesDeEntrada")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   CHECK_FALSE(sistema->existeAsistencia("1710034065", "2026-11-10", "07:00"));
   CHECK(AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:05"));
   CHECK(sistema->existeAsistencia("1710034065", "2026-11-10", "07:00"));
   delete sistema;
}

// Verifica que la misma cédula y franja con otra fecha no exista (la fecha es parte de la clave).
TEST_CASE("SistemaAsistencia_existeAsistencia_otraFecha")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:05");
   CHECK_FALSE(sistema->existeAsistencia("1710034065", "2026-11-04", "07:00"));
   CHECK_FALSE(sistema->existeAsistencia("1710034065", "2026-11-10", "09:00"));   // otra franja
   CHECK_FALSE(sistema->existeAsistencia("0926687856", "2026-11-10", "07:00"));   // otra cédula
   delete sistema;
}

// Verifica que una entrada rechazada (tarde) no se indexe en el hash.
TEST_CASE("SistemaAsistencia_existeAsistencia_entradaRechazadaNoSeIndexa")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   CHECK_FALSE(AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:11"));
   CHECK_FALSE(sistema->existeAsistencia("1710034065", "2026-11-10", "07:00"));
   delete sistema;
}

// Verifica el mensaje de mostrarHashAsistencias sin asistencias.
TEST_CASE("SistemaAsistencia_mostrarHashAsistencias_vacio")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarHashAsistencias();
      impreso = captura.texto();
   }
   CHECK(impreso == "No hay asistencias registradas.\n");
   delete sistema;
}

// Verifica el formato de mostrarHashAsistencias (paso 47) con una asistencia, que cae en la casilla 2
// (ver funcionHash): resumen con el factor de carga en 2 decimales (1/11 = 0.09), la casilla más llena,
// el bloque de la casilla 2 con la asistencia en una línea corta y las demás casillas como "(vacía)".
TEST_CASE("SistemaAsistencia_mostrarHashAsistencias_conAsistencia")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:05");
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarHashAsistencias();
      impreso = captura.texto();
   }
   CHECK(impreso == "Hash abierto de asistencias (encadenamiento)\n"
                    "Capacidad: 11 casillas · Asistencias: 1 · Factor de carga: 0.09\n"
                    "Casilla más llena: 02 (1 asistencia)\n"
                    "\n"
                    "Casilla 00 (vacía)\n"
                    "Casilla 01 (vacía)\n"
                    "Casilla 02 (1 asistencia)\n"
                    "  1710034065 · 2026-11-10 · 07:00\n"
                    "Casilla 03 (vacía)\n"
                    "Casilla 04 (vacía)\n"
                    "Casilla 05 (vacía)\n"
                    "Casilla 06 (vacía)\n"
                    "Casilla 07 (vacía)\n"
                    "Casilla 08 (vacía)\n"
                    "Casilla 09 (vacía)\n"
                    "Casilla 10 (vacía)\n");
   delete sistema;
}

// Clase auxiliar de prueba (paso 47): mide lo que ocupa en pantalla la línea más larga de un texto.
// En UTF-8 solo los bytes de continuación (0x80 a 0xBF) no empiezan un carácter, así que "·" cuenta 1.
class MedidaSistema
{
public:
   static int anchoMaximo(const std::string& texto)
   {
      int maximo = 0;
      int actual = 0;
      for (std::string::size_type i = 0; i < texto.size(); i++)
      {
         unsigned char byte = static_cast<unsigned char>(texto[i]);
         if (byte == '\n')
         {
            actual = 0;   // empieza otra línea
         }
         else if (byte < 0x80 || byte > 0xBF)
         {
            actual++;     // primer byte de un carácter
            if (actual > maximo)
            {
               maximo = actual;
            }
         }
      }
      return maximo;
   }
};

// Verifica mostrarHashAsistencias con 12 asistencias en 11 casillas: alguna casilla tiene que guardar
// al menos 2 (principio del palomar), así que la casilla más llena se muestra en plural; el factor de
// carga es 12/11 = 1.09; cada asistencia aparece una vez en su bloque y todo entra en 72 columnas.
TEST_CASE("SistemaAsistencia_mostrarHashAsistencias_doceAsistencias")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   // 12 días laborables seguidos de noviembre de 2026 (sin fines de semana ni feriados)
   std::string fechas[12] = {"2026-11-09", "2026-11-10", "2026-11-11", "2026-11-12", "2026-11-13", "2026-11-16",
                             "2026-11-17", "2026-11-18", "2026-11-19", "2026-11-20", "2026-11-23", "2026-11-24"};
   for (int i = 0; i < 12; i++)
   {
      REQUIRE(AyudaSistema::entrada(sistema, "1710034065", fechas[i], "07:05"));
   }
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarHashAsistencias();
      impreso = captura.texto();
   }
   CHECK(impreso.find("Capacidad: 11 casillas · Asistencias: 12 · Factor de carga: 1.09\n") != std::string::npos);
   // La línea de la casilla más llena termina en plural ("... (2 asistencias)" o más)
   std::string::size_type inicio = impreso.find("Casilla más llena: ");
   REQUIRE(inicio != std::string::npos);
   std::string linea = impreso.substr(inicio, impreso.find('\n', inicio) - inicio);
   CHECK(linea.find(" asistencias)") != std::string::npos);
   for (int i = 0; i < 12; i++)
   {
      CHECK(impreso.find("  1710034065 · " + fechas[i] + " · 07:00\n") != std::string::npos);
   }
   CHECK(MedidaSistema::anchoMaximo(impreso) <= 72);
   delete sistema;
}

// ---------------------------------------------------------------------
// Hash cerrado de aulas ocupadas (ampliación, decisión 37)
// ---------------------------------------------------------------------

// Verifica que el aula asignada quede ocupada en su franja y que se encuentre con otra
// mayúscula (a-101), devolviendo la cédula del profesor.
TEST_CASE("SistemaAsistencia_aulaOcupada_otraMayuscula")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();   // 1710034065, 07:00, A-101
   std::string cedula;
   CHECK(sistema->aulaOcupada("A-101", "07:00", cedula));
   CHECK(cedula == "1710034065");
   cedula = "";
   CHECK(sistema->aulaOcupada("a-101", "07:00", cedula));
   CHECK(cedula == "1710034065");
   delete sistema;
}

// Verifica que la misma aula en otra franja, y otra aula en la misma franja, estén libres.
TEST_CASE("SistemaAsistencia_aulaOcupada_otraFranjaYOtraAula")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   std::string cedula = "sin cambio";
   CHECK_FALSE(sistema->aulaOcupada("A-101", "09:00", cedula));
   CHECK_FALSE(sistema->aulaOcupada("B-201", "07:00", cedula));
   CHECK(cedula == "sin cambio");
   delete sistema;
}

// Verifica la sincronía (decisión 33): una franja rechazada por aula ocupada no cambia el
// hash; el aula sigue a nombre del primer profesor.
TEST_CASE("SistemaAsistencia_aulaOcupada_franjaRechazadaNoSeIndexa")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   AyudaSistema::agregarProfesor(sistema, "0926687856", "Ana", "López");
   CHECK_FALSE(AyudaSistema::agregarFranja(sistema, "0926687856", "07:00", "09:00", "a-101"));
   std::string cedula;
   CHECK(sistema->aulaOcupada("A-101", "07:00", cedula));
   CHECK(cedula == "1710034065");
   delete sistema;
}

// Verifica mostrarHashAulas sin franjas y con una franja (A-101#07:00 cae en la casilla 0).
TEST_CASE("SistemaAsistencia_mostrarHashAulas_vacioYConFranja")
{
   SistemaAsistencia* vacio = new SistemaAsistencia();
   SistemaAsistencia* conFranja = AyudaSistema::sistemaConFranja();
   std::string impresoVacio;
   std::string impresoFranja;
   {
      CapturaSalidaSistema captura;
      vacio->mostrarHashAulas();
      impresoVacio = captura.texto();
   }
   {
      CapturaSalidaSistema captura;
      conFranja->mostrarHashAulas();
      impresoFranja = captura.texto();
   }
   CHECK(impresoVacio == "No hay franjas asignadas.\n");
   CHECK(impresoFranja.find("[00] A-101#07:00 -> 1710034065 (en su casilla)\n") != std::string::npos);
   CHECK(impresoFranja.find("Cada aula a una hora se guarda en la casilla que calcula la función hash; "
                            "si está ocupada, pasa a la siguiente libre (sondeo lineal)\n") != std::string::npos);
   delete vacio;
   delete conFranja;
}

// Verifica que el aula se guarde en mayúsculas en el hash aunque se asigne en minúsculas.
TEST_CASE("SistemaAsistencia_mostrarHashAulas_aulaEnMayusculas")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   AyudaSistema::agregarFranja(sistema, "1710034065", "09:00", "11:00", "c-301");
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarHashAulas();
      impreso = captura.texto();
   }
   CHECK(impreso.find("C-301#09:00 -> 1710034065") != std::string::npos);
   delete sistema;
}

// ---------------------------------------------------------------------
// Consultas para explicar un rechazo (decisión 50)
// ---------------------------------------------------------------------

// Verifica tieneFranjas sin profesor, con profesor sin franjas y con una franja asignada.
TEST_CASE("SistemaAsistencia_tieneFranjas_casos")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   CHECK_FALSE(sistema->tieneFranjas("1710034065"));
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   CHECK_FALSE(sistema->tieneFranjas("1710034065"));
   AyudaSistema::agregarFranja(sistema, "1710034065", "07:00", "09:00");
   CHECK(sistema->tieneFranjas("1710034065"));
   delete sistema;
}

// Verifica tieneFranja (decisión 62): false sin profesor, false con profesor sin franjas, true con la
// franja asignada (07:00) y false con otra franja (09:00). La consulta no modifica nada: después se puede
// asignar la de las 09:00 y la de las 07:00 sigue rechazándose por duplicada.
TEST_CASE("SistemaAsistencia_tieneFranja_casos")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   CHECK_FALSE(sistema->tieneFranja("1710034065", "07:00"));
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   CHECK_FALSE(sistema->tieneFranja("1710034065", "07:00"));
   AyudaSistema::agregarFranja(sistema, "1710034065", "07:00", "09:00");
   CHECK(sistema->tieneFranja("1710034065", "07:00"));
   CHECK_FALSE(sistema->tieneFranja("1710034065", "09:00"));
   CHECK(AyudaSistema::agregarFranja(sistema, "1710034065", "09:00", "11:00", "A-102") == true);
   CHECK(sistema->tieneFranja("1710034065", "09:00"));
   CHECK(AyudaSistema::agregarFranja(sistema, "1710034065", "07:00", "09:00", "B-201") == false);
   delete sistema;
}

// Verifica que tieneFranja mire solo las franjas de ese profesor: la franja de otro profesor no cuenta,
// y una cédula vacía o una hora vacía devuelven false.
TEST_CASE("SistemaAsistencia_tieneFranja_otroProfesorYVacios")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();   // 1710034065, 07:00, A-101
   AyudaSistema::agregarProfesor(sistema, "0926687856");
   CHECK_FALSE(sistema->tieneFranja("0926687856", "07:00"));
   CHECK_FALSE(sistema->tieneFranja("", "07:00"));
   CHECK_FALSE(sistema->tieneFranja("1710034065", ""));
   delete sistema;
}

// Verifica los límites de la ventana de entrada (07:00 y 07:10 sí, 06:59 y 07:11 no), el profesor
// inexistente y la hora nula. Si no hay ventana, el texto de salida no cambia.
TEST_CASE("SistemaAsistencia_ventanaEntradaAbierta_limites")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   Hora* antes = new Hora(6, 59);
   Hora* primera = new Hora(7, 0);
   Hora* ultima = new Hora(7, 10);
   Hora* tarde = new Hora(7, 11);
   std::string inicio = "sin cambio";
   CHECK_FALSE(sistema->ventanaEntradaAbierta("1710034065", antes, inicio));
   CHECK_FALSE(sistema->ventanaEntradaAbierta("1710034065", tarde, inicio));
   CHECK_FALSE(sistema->ventanaEntradaAbierta("0926687856", primera, inicio));
   CHECK_FALSE(sistema->ventanaEntradaAbierta("1710034065", nullptr, inicio));
   CHECK(inicio == "sin cambio");
   CHECK(sistema->ventanaEntradaAbierta("1710034065", primera, inicio));
   CHECK(inicio == "07:00");
   CHECK(sistema->ventanaEntradaAbierta("1710034065", ultima, inicio));
   delete antes;
   delete primera;
   delete ultima;
   delete tarde;
   delete sistema;
}

// Verifica los límites de la ventana de salida (09:00 y 09:10 sí, 08:59 y 09:11 no). La franja se
// identifica por su hora de inicio (07:00), aunque la ventana empiece a las 09:00.
TEST_CASE("SistemaAsistencia_ventanaSalidaAbierta_limites")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   Hora* antes = new Hora(8, 59);
   Hora* primera = new Hora(9, 0);
   Hora* ultima = new Hora(9, 10);
   Hora* tarde = new Hora(9, 11);
   std::string inicio = "sin cambio";
   CHECK_FALSE(sistema->ventanaSalidaAbierta("1710034065", antes, inicio));
   CHECK_FALSE(sistema->ventanaSalidaAbierta("1710034065", tarde, inicio));
   CHECK_FALSE(sistema->ventanaSalidaAbierta("0926687856", primera, inicio));
   CHECK_FALSE(sistema->ventanaSalidaAbierta("1710034065", nullptr, inicio));
   CHECK(inicio == "sin cambio");
   CHECK(sistema->ventanaSalidaAbierta("1710034065", primera, inicio));
   CHECK(inicio == "07:00");
   CHECK(sistema->ventanaSalidaAbierta("1710034065", ultima, inicio));
   delete antes;
   delete primera;
   delete ultima;
   delete tarde;
   delete sistema;
}

// Verifica asistenciaCompleta y tieneSalidaPendiente en los tres momentos: sin registro, con
// entrada (falta la salida) y completa. En otra fecha no hay nada pendiente.
TEST_CASE("SistemaAsistencia_asistenciaCompletaYPendiente_tresEstados")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   CHECK_FALSE(sistema->asistenciaCompleta("1710034065", "2026-11-10", "07:00"));
   CHECK_FALSE(sistema->tieneSalidaPendiente("1710034065", "2026-11-10"));

   AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:05");
   CHECK_FALSE(sistema->asistenciaCompleta("1710034065", "2026-11-10", "07:00"));
   CHECK(sistema->tieneSalidaPendiente("1710034065", "2026-11-10"));
   CHECK_FALSE(sistema->tieneSalidaPendiente("1710034065", "2026-11-04"));

   AyudaSistema::salida(sistema, "1710034065", "2026-11-10", "09:05");
   CHECK(sistema->asistenciaCompleta("1710034065", "2026-11-10", "07:00"));
   CHECK_FALSE(sistema->tieneSalidaPendiente("1710034065", "2026-11-10"));
   CHECK_FALSE(sistema->tieneSalidaPendiente("0926687856", "2026-11-10"));   // no registrado
   delete sistema;
}

// ---------------------------------------------------------------------
// Feriados nacionales (decisión 58, paso 37)
// ---------------------------------------------------------------------

// Verifica que no se registre la entrada en un feriado nacional que cae entre semana: 3 de noviembre de 2026
// (martes, Independencia de Cuenca), 25 de diciembre de 2026 (viernes, Navidad) y lunes de Carnaval
// (2026-02-16). Profesor, franja y hora son válidos: solo el feriado lo bloquea, y tras el rechazo no queda
// ninguna asistencia creada.
TEST_CASE("SistemaAsistencia_registrarEntrada_feriado")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   CHECK(AyudaSistema::entrada(sistema, "1710034065", "2026-11-03", "07:05") == false);
   CHECK(AyudaSistema::entrada(sistema, "1710034065", "2026-12-25", "07:05") == false);
   CHECK(AyudaSistema::entrada(sistema, "1710034065", "2026-02-16", "07:05") == false);
   CHECK_FALSE(sistema->existeAsistencia("1710034065", "2026-11-03", "07:00"));
   CHECK_FALSE(sistema->existeAsistencia("1710034065", "2026-12-25", "07:00"));
   CHECK_FALSE(sistema->existeAsistencia("1710034065", "2026-02-16", "07:00"));
   delete sistema;
}

// Verifica que el día laborable siguiente a un feriado funcione con los mismos datos: el miércoles
// 2026-11-04 (después del feriado del 3) y el miércoles de ceniza 2026-02-18 (después de Carnaval).
// Prueba que solo el feriado bloquea, no la semana en que cae.
TEST_CASE("SistemaAsistencia_registrarEntrada_diaDespuesDelFeriado")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   CHECK(AyudaSistema::entrada(sistema, "1710034065", "2026-11-04", "07:05") == true);
   CHECK(AyudaSistema::entrada(sistema, "1710034065", "2026-02-18", "07:05") == true);
   CHECK(sistema->existeAsistencia("1710034065", "2026-11-04", "07:00"));
   delete sistema;
}

// Verifica que tampoco se registre la salida en feriado (Viernes Santo 2026-04-03, dentro de la ventana de
// salida) y que no se cree ni cambie ninguna asistencia; el día laborable siguiente la salida funciona tras
// su entrada.
TEST_CASE("SistemaAsistencia_registrarSalida_feriado")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   CHECK(AyudaSistema::salida(sistema, "1710034065", "2026-04-03", "09:05") == false);
   CHECK_FALSE(sistema->existeAsistencia("1710034065", "2026-04-03", "07:00"));
   CHECK(AyudaSistema::entrada(sistema, "1710034065", "2026-04-06", "07:05") == true);   // lunes
   CHECK(AyudaSistema::salida(sistema, "1710034065", "2026-04-06", "09:05") == true);
   delete sistema;
}

// Verifica que en un feriado no se ofrezca ninguna próxima ventana, aunque la hora sea temprana.
TEST_CASE("SistemaAsistencia_proximaVentana_feriado")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   Hora* temprano = new Hora(6, 30);
   CHECK(sistema->proximaVentana("1710034065", "2026-11-03", temprano, true) == "");
   CHECK(sistema->proximaVentana("1710034065", "2026-11-04", temprano, true) == "07:00 - 07:10");
   delete temprano;
   delete sistema;
}

// Verifica proximaVentana de entrada: elige la más temprana aunque las franjas se asignaran en otro
// orden, incluye una ventana abierta hasta su último minuto, salta las ya registradas y devuelve ""
// cuando ya no queda ninguna ese día, en fin de semana o con una cédula no registrada.
TEST_CASE("SistemaAsistencia_proximaVentana_entrada")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   AyudaSistema::agregarFranja(sistema, "1710034065", "15:00", "17:00");
   AyudaSistema::agregarFranja(sistema, "1710034065", "07:00", "09:00");
   Hora* temprano = new Hora(6, 30);
   Hora* limite = new Hora(7, 10);
   Hora* pasada = new Hora(7, 11);
   Hora* noche = new Hora(20, 0);
   CHECK(sistema->proximaVentana("1710034065", "2026-11-10", temprano, true) == "07:00 - 07:10");
   CHECK(sistema->proximaVentana("1710034065", "2026-11-10", limite, true) == "07:00 - 07:10");
   CHECK(sistema->proximaVentana("1710034065", "2026-11-10", pasada, true) == "15:00 - 15:10");
   CHECK(sistema->proximaVentana("1710034065", "2026-11-10", noche, true) == "");
   CHECK(sistema->proximaVentana("1710034065", "2026-11-07", temprano, true) == "");   // sábado
   CHECK(sistema->proximaVentana("0926687856", "2026-11-10", temprano, true) == "");
   CHECK(sistema->proximaVentana("1710034065", "2026-11-10", nullptr, true) == "");

   // Con la entrada de las 07:00 ya hecha, la siguiente es la de las 15:00
   AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:05");
   CHECK(sistema->proximaVentana("1710034065", "2026-11-10", limite, true) == "15:00 - 15:10");
   delete temprano;
   delete limite;
   delete pasada;
   delete noche;
   delete sistema;
}

// Verifica proximaVentana de salida: solo cuenta una franja con entrada y sin salida.
TEST_CASE("SistemaAsistencia_proximaVentana_salida")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   Hora* hora = new Hora(8, 0);
   CHECK(sistema->proximaVentana("1710034065", "2026-11-10", hora, false) == "");
   AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:05");
   CHECK(sistema->proximaVentana("1710034065", "2026-11-10", hora, false) == "09:00 - 09:10");
   AyudaSistema::salida(sistema, "1710034065", "2026-11-10", "09:05");
   CHECK(sistema->proximaVentana("1710034065", "2026-11-10", hora, false) == "");
   delete hora;
   delete sistema;
}

// ---------------------------------------------------------------------
// Grafo de profesores y aulas (decisiones 38 y 53)
// ---------------------------------------------------------------------

// Verifica el grafo armado desde las franjas: Juan y Ana comparten el aula c-301 (escrita distinto), así
// que forman un grupo; Rosa está sola en A-102 y forma otro. Las aulas se buscan sin mirar mayúsculas.
TEST_CASE("SistemaAsistencia_grafo_desdeFranjas")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065", "Juan");
   AyudaSistema::agregarProfesor(sistema, "0926687856", "Ana");
   AyudaSistema::agregarProfesor(sistema, "0104553219", "Rosa");
   AyudaSistema::agregarFranja(sistema, "1710034065", "07:00", "09:00", "C-301");
   AyudaSistema::agregarFranja(sistema, "0926687856", "09:00", "11:00", "c-301");
   AyudaSistema::agregarFranja(sistema, "0104553219", "07:00", "09:00", "A-102");

   CHECK(sistema->bfsGrafo("c-301") == "C-301, 1710034065, 0926687856");
   CHECK(sistema->dfsGrafo("1710034065") == "1710034065, C-301, 0926687856");
   CHECK(sistema->caminoGrafo("1710034065", "0926687856") == "1710034065 -> C-301 -> 0926687856");
   CHECK(sistema->caminoGrafo("1710034065", "a-102") == "");   // está en otro grupo
   CHECK(sistema->bfsGrafo("B-999") == "");                    // no existe
   CHECK(sistema->gruposGrafo() == 2);
   delete sistema;
}

// Verifica el sistema vacío (0 grupos) y un profesor sin franjas, que queda como vértice aislado.
TEST_CASE("SistemaAsistencia_grafo_vacioYAislado")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   CHECK(sistema->gruposGrafo() == 0);
   CHECK(sistema->bfsGrafo("1710034065") == "");
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   CHECK(sistema->gruposGrafo() == 1);
   CHECK(sistema->bfsGrafo("1710034065") == "1710034065");
   delete sistema;
}

// Verifica que agregarFranja rechace las aulas que no tienen el formato A-101 (paso 42): con nombre de cédula,
// con el formato anterior ("LAB3"), con 2 o 4 dígitos y sin guion. Ninguna llega al grafo y el profesor de
// la cédula sigue sin conexiones (antes un aula con nombre de cédula necesitaba el prefijo "AULA-").
TEST_CASE("SistemaAsistencia_agregarFranja_aulaFormatoInvalido")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   AyudaSistema::agregarProfesor(sistema, "0926687856");
   CHECK(AyudaSistema::agregarFranja(sistema, "0926687856", "07:00", "09:00", "1710034065") == false);
   CHECK(AyudaSistema::agregarFranja(sistema, "0926687856", "07:00", "09:00", "LAB3") == false);
   CHECK(AyudaSistema::agregarFranja(sistema, "0926687856", "07:00", "09:00", "A-10") == false);
   CHECK(AyudaSistema::agregarFranja(sistema, "0926687856", "07:00", "09:00", "A-1010") == false);
   CHECK(AyudaSistema::agregarFranja(sistema, "0926687856", "07:00", "09:00", "A101") == false);
   CHECK(sistema->getCantidadClases() == 0);
   CHECK(sistema->bfsGrafo("1710034065") == "1710034065");
   CHECK(sistema->bfsGrafo("0926687856") == "0926687856");
   delete sistema;
}

// Verifica mostrarGrafo sin profesores y con una franja: título, matriz y grupos.
TEST_CASE("SistemaAsistencia_mostrarGrafo_vacioYConFranja")
{
   SistemaAsistencia* vacio = new SistemaAsistencia();
   SistemaAsistencia* conFranja = AyudaSistema::sistemaConFranja();
   std::string impresoVacio;
   std::string impresoFranja;
   {
      CapturaSalidaSistema captura;
      vacio->mostrarGrafo();
      impresoVacio = captura.texto();
   }
   {
      CapturaSalidaSistema captura;
      conFranja->mostrarGrafo();
      impresoFranja = captura.texto();
   }
   CHECK(impresoVacio == "No hay profesores registrados.\n");
   // Matriz con el formato del paso 47: vértices numerados desde 1 y la leyenda debajo
   CHECK(impresoFranja.find("    12\n 1  ·1\n 2  1·\n") != std::string::npos);
   CHECK(impresoFranja.find(" 1 = 1710034065                      2 = A-101\n") != std::string::npos);
   CHECK(MedidaSistema::anchoMaximo(impresoFranja) <= 72);
   CHECK(impresoFranja.find("1710034065\n└── A-101\n") != std::string::npos);
   CHECK(impresoFranja.find("Grupos que no comparten NRC ni aulas: 1\n") != std::string::npos);
   delete vacio;
   delete conFranja;
}

// ---------------------------------------------------------------------
// Datos para la ventana (decisión 51) y ramas ASCII (decisión 52)
// ---------------------------------------------------------------------

// Verifica que getArbolProfesores entregue el árbol del sistema: vacío al empezar y con cada profesor aceptado.
TEST_CASE("SistemaAsistencia_getArbolProfesores_reflejaProfesores")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   CHECK(sistema->getArbolProfesores()->estaVacio());
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   AyudaSistema::agregarProfesor(sistema, "1710034065");   // duplicado: se rechaza
   CHECK(sistema->getArbolProfesores()->getTamanio() == 1);
   delete sistema;
}

// Verifica construirGrafo: un vértice por profesor y por aula, y la arista de la franja.
TEST_CASE("SistemaAsistencia_construirGrafo_unaFranja")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   Grafo* grafo = new Grafo();
   sistema->construirGrafo(grafo);
   CHECK(grafo->getCantidad() == 2);
   CHECK(grafo->existeArista("1710034065", "A-101"));
   delete grafo;
   delete sistema;
}

// Verifica que en modo básico el árbol, el trie y el grafo no usen ningún carácter de rama Unicode.
// Todos esos caracteres empiezan por "\xE2" en UTF-8; las tildes empiezan por "\xC3" y no cuentan.
TEST_CASE("SistemaAsistencia_mostrar_ramasAscii")
{
   SistemaAsistencia* sistema = AyudaSistema::sistemaConFranja();
   AyudaSistema::agregarProfesor(sistema, "0926687856");
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarArbol(false);
      sistema->mostrarTrie(false);
      sistema->mostrarGrafo(false);
      impreso = captura.texto();
   }
   CHECK(impreso.find("`-- (izq) 0926687856") != std::string::npos);
   CHECK(impreso.find(" -> 1710034065") != std::string::npos);
   CHECK(impreso.find("`-- A-101") != std::string::npos);
   CHECK(impreso.find("\xE2") == std::string::npos);
   delete sistema;
}

// ---------------------------------------------------------------------
// NRC (decisiones 59 y 62)
// ---------------------------------------------------------------------

// Crea una franja de 2 horas desde horaInicio (7, 9, ...) con el aula y el NRC dados.
// Quien llama es su dueño hasta que agregarFranja la acepte.
class AyudaNrc
{
public:
   static FranjaHoraria* franja(std::string cedula, int horaInicio, std::string aula, std::string nrc)
   {
      return new FranjaHoraria(new Hora(horaInicio, 0), new Hora(horaInicio + 2, 0), aula, cedula, nrc);
   }
};

// Verifica que un NRC no pueda pertenecer a dos profesores distintos: la segunda franja (otra hora y otra
// aula, así que solo choca el NRC) se rechaza, el segundo profesor no la recibe y quien llamó la libera.
TEST_CASE("SistemaAsistencia_agregarFranja_nrcDeOtroProfesor")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   AyudaSistema::agregarProfesor(sistema, "0926687856", "Ana", "López");
   CHECK(sistema->agregarFranja("1710034065", AyudaNrc::franja("1710034065", 7, "A-101", "12345")) == true);
   FranjaHoraria* otra = AyudaNrc::franja("0926687856", 9, "B-201", "12345");
   CHECK(sistema->agregarFranja("0926687856", otra) == false);
   CHECK_FALSE(sistema->tieneFranjas("0926687856"));
   delete otra;   // rechazada: quien llamó sigue siendo su dueño (decisión 4)
   delete sistema;
}

// Verifica que el mismo profesor sí pueda tener el mismo NRC en otra franja (la misma clase en otro horario).
TEST_CASE("SistemaAsistencia_agregarFranja_mismoNrcMismoProfesor")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   CHECK(sistema->agregarFranja("1710034065", AyudaNrc::franja("1710034065", 7, "A-101", "12345")) == true);
   CHECK(sistema->agregarFranja("1710034065", AyudaNrc::franja("1710034065", 11, "A-101", "12345")) == true);
   CHECK(sistema->tieneFranja("1710034065", "11:00"));
   delete sistema;
}

// Verifica que las franjas sin NRC no choquen entre sí: dos profesores con NRC vacío se aceptan
// (así se cargan las líneas antiguas de registros.txt).
TEST_CASE("SistemaAsistencia_agregarFranja_sinNrcDosProfesores")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   AyudaSistema::agregarProfesor(sistema, "0926687856", "Ana", "López");
   CHECK(sistema->agregarFranja("1710034065", AyudaNrc::franja("1710034065", 7, "A-101", "")) == true);
   CHECK(sistema->agregarFranja("0926687856", AyudaNrc::franja("0926687856", 9, "B-201", "")) == true);
   delete sistema;
}

// Verifica que un NRC con formato inválido (4 dígitos o letras) se rechace aunque nadie lo tenga.
TEST_CASE("SistemaAsistencia_agregarFranja_nrcInvalido")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   FranjaHoraria* corta = AyudaNrc::franja("1710034065", 7, "A-101", "1234");
   FranjaHoraria* letras = AyudaNrc::franja("1710034065", 7, "A-101", "12a45");
   CHECK(sistema->agregarFranja("1710034065", corta) == false);
   CHECK(sistema->agregarFranja("1710034065", letras) == false);
   CHECK_FALSE(sistema->tieneFranjas("1710034065"));
   delete corta;
   delete letras;
   delete sistema;
}

// Verifica nrcAsignado: false sin franjas, true con la cédula del dueño tras asignarlo, false con otro NRC
// (sin cambiar la cédula recibida) y false con el NRC vacío aunque haya franjas sin NRC.
TEST_CASE("SistemaAsistencia_nrcAsignado_casos")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   std::string cedula = "sin cambio";
   CHECK_FALSE(sistema->nrcAsignado("12345", cedula));
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   AyudaSistema::agregarProfesor(sistema, "0926687856", "Ana", "López");
   sistema->agregarFranja("1710034065", AyudaNrc::franja("1710034065", 7, "A-101", ""));
   sistema->agregarFranja("0926687856", AyudaNrc::franja("0926687856", 9, "B-201", "54321"));
   CHECK_FALSE(sistema->nrcAsignado("12345", cedula));
   CHECK(cedula == "sin cambio");
   CHECK_FALSE(sistema->nrcAsignado("", cedula));
   CHECK(cedula == "sin cambio");
   CHECK(sistema->nrcAsignado("54321", cedula));
   CHECK(cedula == "0926687856");
   delete sistema;
}

// ---------------------------------------------------------------------
// Aula en mayúsculas (paso 38b)
// ---------------------------------------------------------------------

// Verifica que una franja aceptada guarde el aula en mayúsculas ("c-301" -> "C-301"), que así salga en el
// listado de profesores y que se encuentre ocupada con cualquier forma de escribirla.
TEST_CASE("SistemaAsistencia_agregarFranja_aulaEnMayusculas")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   FranjaHoraria* franja = new FranjaHoraria(new Hora(7, 0), new Hora(9, 0), "c-301", "1710034065", "12345");
   REQUIRE(sistema->agregarFranja("1710034065", franja) == true);
   CHECK(franja->getAula() == "C-301");   // la franja ahora es del profesor; solo se consulta
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarProfesores();
      impreso = captura.texto();
   }
   CHECK(impreso.find("07:00 - 09:00 | Aula: C-301 | NRC: 12345") != std::string::npos);
   CHECK(impreso.find("c-301") == std::string::npos);
   std::string ocupante;
   CHECK(sistema->aulaOcupada("c-301", "07:00", ocupante));
   delete sistema;
}

// ---------------------------------------------------------------------
// Grafo con NRC (decisión 60, paso 39)
// ---------------------------------------------------------------------

// Verifica el grafo con NRC: Juan dicta el 12345 en A-101 (dos franjas, un solo vértice NRC) y Ana el 54321
// en A-101 a otra hora. Vértices: 2 profesores, 2 NRC y 1 aula; aristas profesor–NRC y NRC–aula, sin la
// arista directa profesor–aula. El BFS desde el aula muestra a quién afecta cerrarla.
TEST_CASE("SistemaAsistencia_grafo_conNrc")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065", "Juan");
   AyudaSistema::agregarProfesor(sistema, "0926687856", "Ana");
   sistema->agregarFranja("1710034065", AyudaNrc::franja("1710034065", 7, "A-101", "12345"));
   sistema->agregarFranja("1710034065", AyudaNrc::franja("1710034065", 9, "a-101", "12345"));
   sistema->agregarFranja("0926687856", AyudaNrc::franja("0926687856", 11, "A-101", "54321"));

   Grafo* grafo = new Grafo();
   sistema->construirGrafo(grafo);
   CHECK(grafo->getCantidad() == 5);
   CHECK(grafo->contarAristas() == 4);
   CHECK(grafo->existeArista("1710034065", "NRC 12345"));
   CHECK(grafo->existeArista("NRC 12345", "A-101"));
   CHECK(grafo->existeArista("0926687856", "NRC 54321"));
   CHECK(grafo->existeArista("NRC 54321", "A-101"));
   CHECK_FALSE(grafo->existeArista("1710034065", "A-101"));   // la conexión pasa por el NRC
   delete grafo;

   CHECK(sistema->bfsGrafo("a-101") == "A-101, NRC 12345, NRC 54321, 1710034065, 0926687856");
   CHECK(sistema->caminoGrafo("1710034065", "0926687856")
         == "1710034065 -> NRC 12345 -> A-101 -> NRC 54321 -> 0926687856");
   CHECK(sistema->gruposGrafo() == 1);
   delete sistema;
}

// Verifica que un NRC se busque escribiendo solo sus 5 dígitos o el nombre del vértice, y que un NRC que no
// existe no se encuentre.
TEST_CASE("SistemaAsistencia_grafo_buscarNrc")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065", "Juan");
   sistema->agregarFranja("1710034065", AyudaNrc::franja("1710034065", 7, "C-301", "12345"));
   CHECK(sistema->bfsGrafo("12345") == "NRC 12345, 1710034065, C-301");
   CHECK(sistema->dfsGrafo("nrc 12345") == "NRC 12345, 1710034065, C-301");
   CHECK(sistema->caminoGrafo("12345", "c-301") == "NRC 12345 -> C-301");
   CHECK(sistema->bfsGrafo("99999") == "");
   delete sistema;
}

// Verifica que el aula, el NRC y la cédula sean vértices distintos: con el formato A-101 (paso 42) un aula ya no
// puede llamarse con 5 dígitos como un NRC (antes se probaba el aula "20304"); un aula así se rechaza.
TEST_CASE("SistemaAsistencia_grafo_aulaYNrcDistintos")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065", "Juan");
   FranjaHoraria* numerica = AyudaNrc::franja("1710034065", 9, "20304", "12345");
   CHECK(sistema->agregarFranja("1710034065", numerica) == false);   // aula de 5 dígitos: formato inválido
   delete numerica;   // rechazada: la prueba la libera (decisión 4)
   sistema->agregarFranja("1710034065", AyudaNrc::franja("1710034065", 7, "A-101", "12345"));
   CHECK(sistema->bfsGrafo("A-101") == "A-101, NRC 12345, 1710034065");
   CHECK(sistema->bfsGrafo("20304") == "");
   delete sistema;
}

// Verifica la mezcla: una franja con NRC y otra sin NRC (cargada de una línea antigua). La sin NRC no crea
// vértice NRC y une directo al profesor con su aula; la otra pasa por su NRC.
TEST_CASE("SistemaAsistencia_grafo_franjaSinNrc")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065", "Juan");
   sistema->agregarFranja("1710034065", AyudaNrc::franja("1710034065", 7, "A-101", ""));
   sistema->agregarFranja("1710034065", AyudaNrc::franja("1710034065", 9, "B-201", "12345"));
   Grafo* grafo = new Grafo();
   sistema->construirGrafo(grafo);
   CHECK(grafo->getCantidad() == 4);   // profesor, A-101, B-201 y un solo NRC
   CHECK(grafo->existeArista("1710034065", "A-101"));
   CHECK(grafo->existeArista("1710034065", "NRC 12345"));
   CHECK(grafo->existeArista("NRC 12345", "B-201"));
   CHECK_FALSE(grafo->existeArista("1710034065", "B-201"));
   delete grafo;
   delete sistema;
}

// ---------------------------------------------------------------------
// Listados ordenados con Shellsort (decisión 61, paso 40)
// ---------------------------------------------------------------------

// Verifica que "Ver todas las asistencias" salga por fecha y hora de inicio aunque se registren desordenadas:
// se registra primero el martes 09:00, luego el lunes 07:00, luego el martes 07:00 y el lunes 09:00.
TEST_CASE("SistemaAsistencia_mostrarAsistencias_ordenadas")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   AyudaSistema::agregarFranja(sistema, "1710034065", "07:00", "09:00", "A-101");
   AyudaSistema::agregarFranja(sistema, "1710034065", "09:00", "11:00", "A-102");
   REQUIRE(AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "09:05"));
   REQUIRE(AyudaSistema::entrada(sistema, "1710034065", "2026-11-09", "07:05"));
   REQUIRE(AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:05"));
   REQUIRE(AyudaSistema::entrada(sistema, "1710034065", "2026-11-09", "09:05"));
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarAsistencias();
      impreso = captura.texto();
   }
   std::size_t a = impreso.find("2026-11-09 | Cédula: 1710034065 | Franja: 07:00");
   std::size_t b = impreso.find("2026-11-09 | Cédula: 1710034065 | Franja: 09:00");
   std::size_t c = impreso.find("2026-11-10 | Cédula: 1710034065 | Franja: 07:00");
   std::size_t d = impreso.find("2026-11-10 | Cédula: 1710034065 | Franja: 09:00");
   REQUIRE(a != std::string::npos);
   REQUIRE(b != std::string::npos);
   REQUIRE(c != std::string::npos);
   REQUIRE(d != std::string::npos);
   CHECK(a < b);
   CHECK(b < c);
   CHECK(c < d);
   delete sistema;
}

// Verifica que "Ver asistencias de un profesor" muestre solo las suyas, también ordenadas, y que ordenar no
// cambie la lista del sistema (las asistencias siguen existiendo y se pueden volver a mostrar).
TEST_CASE("SistemaAsistencia_mostrarAsistenciaProfesor_ordenadas")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   AyudaSistema::agregarProfesor(sistema, "0926687856", "Ana", "López");
   AyudaSistema::agregarFranja(sistema, "1710034065", "07:00", "09:00", "A-101");
   AyudaSistema::agregarFranja(sistema, "0926687856", "07:00", "09:00", "B-201");
   REQUIRE(AyudaSistema::entrada(sistema, "1710034065", "2026-11-11", "07:05"));
   REQUIRE(AyudaSistema::entrada(sistema, "0926687856", "2026-11-09", "07:05"));
   REQUIRE(AyudaSistema::entrada(sistema, "1710034065", "2026-11-09", "07:05"));
   std::string impreso;
   std::string otraVez;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarAsistenciaProfesor("1710034065");
      impreso = captura.texto();
   }
   {
      CapturaSalidaSistema captura;
      sistema->mostrarAsistenciaProfesor("1710034065");
      otraVez = captura.texto();
   }
   CHECK(impreso.find("0926687856") == std::string::npos);   // solo las de esa cédula
   std::size_t lunes = impreso.find("2026-11-09");
   std::size_t miercoles = impreso.find("2026-11-11");
   REQUIRE(lunes != std::string::npos);
   REQUIRE(miercoles != std::string::npos);
   CHECK(lunes < miercoles);
   CHECK(otraVez == impreso);
   CHECK(sistema->existeAsistencia("0926687856", "2026-11-09", "07:00"));
   delete sistema;
}

// ---------------------------------------------------------------------
// Consultas para las pantallas del menú (decisión 64, paso 42)
// ---------------------------------------------------------------------

// Verifica los contadores con el sistema vacío: todo en 0 y el hash de aulas con su capacidad inicial (11).
TEST_CASE("SistemaAsistencia_contadores_vacio")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   CHECK(sistema->getCantidadProfesores() == 0);
   CHECK(sistema->getCantidadClases() == 0);
   CHECK(sistema->getCantidadAsistencias() == 0);
   int ocupadas = -1;
   int capacidad = -1;
   sistema->ocupacionAulas(ocupadas, capacidad);
   CHECK(ocupadas == 0);
   CHECK(capacidad == 11);
   CHECK(sistema->comparacionesShellsort() == 0);
   delete sistema;
}

// Verifica los contadores con datos: dos profesores, tres clases (dos de uno y una del otro), dos asistencias.
// Una franja rechazada no cuenta como clase ni ocupa el aula.
TEST_CASE("SistemaAsistencia_contadores_conDatos")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   AyudaSistema::agregarProfesor(sistema, "0926687856", "Ana", "López");
   AyudaSistema::agregarFranja(sistema, "1710034065", "07:00", "09:00", "A-101");
   AyudaSistema::agregarFranja(sistema, "1710034065", "09:00", "11:00", "A-102");
   AyudaSistema::agregarFranja(sistema, "0926687856", "07:00", "09:00", "B-201");
   CHECK_FALSE(AyudaSistema::agregarFranja(sistema, "0926687856", "07:00", "09:00", "A-101"));   // ya la tiene
   REQUIRE(AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:05"));
   REQUIRE(AyudaSistema::entrada(sistema, "0926687856", "2026-11-10", "07:05"));
   CHECK(sistema->getCantidadProfesores() == 2);
   CHECK(sistema->getCantidadClases() == 3);
   CHECK(sistema->getCantidadAsistencias() == 2);
   int ocupadas = 0;
   int capacidad = 0;
   sistema->ocupacionAulas(ocupadas, capacidad);
   CHECK(ocupadas == 3);
   CHECK(capacidad == 11);
   delete sistema;
}

// Verifica comparacionesShellsort: con una sola asistencia es 0; con varias coincide con lo que cuenta
// Ordenamiento sobre el mismo arreglo, y no cambia el orden de la lista (la consulta ordena una copia).
TEST_CASE("SistemaAsistencia_comparacionesShellsort")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   AyudaSistema::agregarFranja(sistema, "1710034065", "07:00", "09:00", "A-101");
   AyudaSistema::agregarFranja(sistema, "1710034065", "09:00", "11:00", "A-102");
   REQUIRE(AyudaSistema::entrada(sistema, "1710034065", "2026-11-11", "09:05"));
   CHECK(sistema->comparacionesShellsort() == 0);   // una sola asistencia
   REQUIRE(AyudaSistema::entrada(sistema, "1710034065", "2026-11-10", "07:05"));
   REQUIRE(AyudaSistema::entrada(sistema, "1710034065", "2026-11-09", "09:05"));
   // 3 elementos: salto 1 solamente; el arreglo está al revés, así que cada inserción compara hasta el inicio
   // (1 + 2 = 3 comparaciones)
   CHECK(sistema->comparacionesShellsort() == 3);
   std::string antes;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarAsistenciasRegistro();
      antes = captura.texto();
   }
   // La lista sigue en el orden de registro: primero la del 11, luego la del 10 y la del 09
   CHECK(antes.find("2026-11-11") < antes.find("2026-11-10"));
   CHECK(antes.find("2026-11-10") < antes.find("2026-11-09"));
   delete sistema;
}

// Verifica mostrarAsistenciasRegistro con la lista vacía.
TEST_CASE("SistemaAsistencia_mostrarAsistenciasRegistro_vacia")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   std::string impreso;
   {
      CapturaSalidaSistema captura;
      sistema->mostrarAsistenciasRegistro();
      impreso = captura.texto();
   }
   CHECK(impreso == "No hay asistencias registradas.\n");
   delete sistema;
}

// Verifica que el sistema rechace un profesor cuyo nombre no parece real (decisión 65): agregarProfesor usa
// validarNombre, así que la regla se cumple aunque no se pase por el menú. Quien llamó libera el profesor.
TEST_CASE("SistemaAsistencia_agregarProfesor_nombreNoReal")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   Profesor* profesor = new Profesor("1710034065", "Dwdwdw", "Pérez");
   CHECK(sistema->agregarProfesor(profesor) == false);
   delete profesor;   // rechazado: la prueba sigue siendo su dueña (decisión 4)
   CHECK_FALSE(sistema->existeProfesor("1710034065"));
   delete sistema;
}

// Verifica que getTrieCedulas entregue el trie del sistema (paso 45): vacío al empezar y con un nodo de dibujo más
// la raíz por el primer profesor; un profesor rechazado no lo cambia.
TEST_CASE("SistemaAsistencia_getTrieCedulas_reflejaProfesores")
{
   SistemaAsistencia* sistema = new SistemaAsistencia();
   CHECK(sistema->getTrieCedulas()->getCantidad() == 0);
   CHECK(sistema->getTrieCedulas()->contarNodos() == 0);
   AyudaSistema::agregarProfesor(sistema, "1710034065");
   CHECK(sistema->getTrieCedulas()->getCantidad() == 1);
   CHECK(sistema->getTrieCedulas()->contarNodos() == 2);
   Profesor* repetido = new Profesor("1710034065", "Ana", "Ruiz");
   CHECK(sistema->agregarProfesor(repetido) == false);
   delete repetido;
   CHECK(sistema->getTrieCedulas()->getCantidad() == 1);
   delete sistema;
}
