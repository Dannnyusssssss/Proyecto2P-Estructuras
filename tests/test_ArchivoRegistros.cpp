// Archivo: test_ArchivoRegistros.cpp
// Pruebas de unidad de la clase ArchivoRegistros (decisiones 55 y 56). Cada prueba usa su propio
// archivo *.tmp, que se borra al terminar, así nunca toca el registros.txt real.
// Este archivo de pruebas usa <fstream> (para preparar archivos de ejemplo y leer lo escrito) y
// <cstdio> (std::remove, para borrarlos); el programa solo los usa en ArchivoRegistros.cpp.

#include "doctest.h"
#include "ArchivoRegistros.h"
#include "SistemaAsistencia.h"
#include "Profesor.h"
#include "FranjaHoraria.h"
#include "Hora.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include <cstdio>
#include <string>

// Clase auxiliar de prueba que redirige std::cout a un buffer mientras existe.
class CapturaSalidaRegistros
{
public:
   // Guarda el buffer original de std::cout y lo reemplaza por el interno.
   CapturaSalidaRegistros() : original(std::cout.rdbuf(buffer.rdbuf())) {}

   // Devuelve std::cout a su buffer original.
   ~CapturaSalidaRegistros()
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

// Clase auxiliar de prueba: un archivo temporal que se crea con un contenido (o vacío, sin crearlo)
// y se borra al destruirse, aunque la prueba falle a la mitad.
class ArchivoTemporal
{
public:
   // Guarda la ruta y, si contenido no es vacío, crea el archivo con ese texto.
   ArchivoTemporal(std::string ruta, std::string contenido) : ruta(ruta)
   {
      std::remove(ruta.c_str());   // por si quedó de una ejecución anterior que se cortó
      if (!contenido.empty())
      {
         std::ofstream archivo(ruta);
         archivo << contenido;
      }
   }

   // Borra el archivo.
   ~ArchivoTemporal()
   {
      std::remove(ruta.c_str());
   }

   // Devuelve todo el texto que tiene el archivo ahora ("" si no existe).
   std::string leer(void) const
   {
      std::ifstream archivo(ruta);
      std::ostringstream texto;
      texto << archivo.rdbuf();
      return texto.str();
   }

private:
   std::string ruta;   // ruta del archivo temporal
};

// ---------------------------------------------------------------------
// Constructor y archivo ausente
// ---------------------------------------------------------------------

// Verifica que el constructor guarde la ruta y empiece la numeración en 0.
TEST_CASE("ArchivoRegistros_constructor_rutaYNumero")
{
   ArchivoRegistros* registros = new ArchivoRegistros("prueba_constructor.tmp");
   CHECK(registros->getRuta() == "prueba_constructor.tmp");
   CHECK(registros->getUltimoNumero() == 0);
   delete registros;
}

// Verifica que cargar un archivo que no existe no aplique nada ni muestre avisos: es la primera vez
// que se usa el programa y el sistema empieza vacío.
TEST_CASE("ArchivoRegistros_cargar_archivoAusente")
{
   ArchivoTemporal temporal("prueba_ausente.tmp", "");
   ArchivoRegistros* registros = new ArchivoRegistros("prueba_ausente.tmp");
   SistemaAsistencia* sistema = new SistemaAsistencia();
   std::string salida;
   int cargadas = 0;
   {
      CapturaSalidaRegistros captura;
      cargadas = registros->cargar(sistema);
      salida = captura.texto();
   }
   CHECK(cargadas == 0);
   CHECK(salida == "");
   CHECK(registros->getUltimoNumero() == 0);
   CHECK_FALSE(sistema->existeProfesor("1710034065"));
   delete sistema;
   delete registros;
}

// ---------------------------------------------------------------------
// Guardar con el formato nuevo y volver a cargar
// ---------------------------------------------------------------------

// Verifica el formato legible exacto de las cuatro acciones (con el nombre entre paréntesis y el tipo
// alineado a 14 letras) y que el archivo nuevo empiece con el encabezado que explica cada parte.
TEST_CASE("ArchivoRegistros_guardar_formatoNuevo")
{
   ArchivoTemporal temporal("prueba_guardar.tmp", "");
   ArchivoRegistros* registros = new ArchivoRegistros("prueba_guardar.tmp");
   SistemaAsistencia* sistema = new SistemaAsistencia();
   // El nombre entre paréntesis sale del sistema, así que el profesor debe estar registrado
   REQUIRE(sistema->agregarProfesor(new Profesor("1710034065", "Juan", "Pérez")));

   CHECK(registros->guardarProfesor("1710034065", "Juan", "Pérez"));
   CHECK(registros->guardarClase(sistema, "1710034065", "07:00", "A-101"));
   CHECK(registros->guardarAsistencia(sistema, true, "1710034065", "2026-11-10", "07:05"));
   CHECK(registros->guardarAsistencia(sistema, false, "1710034065", "2026-11-10", "09:05"));
   CHECK(registros->getUltimoNumero() == 4);

   std::string texto = temporal.leer();
   CHECK(texto.find("# REGISTROS DEL SISTEMA DE ASISTENCIA DOCENTE\n") == 0);   // primera línea
   CHECK(texto.find("#   NUEVO PROFESOR    se registró un profesor\n") != std::string::npos);
   CHECK(texto.find("0001 | NUEVO PROFESOR | cédula=1710034065 | nombre=Juan | apellido=Pérez\n")
         != std::string::npos);
   CHECK(texto.find("0002 | ASIGNAR CLASE  | cédula=1710034065 (Juan Pérez) | horario=07:00-09:00 | aula=A-101\n")
         != std::string::npos);
   CHECK(texto.find("0003 | MARCAR ENTRADA | cédula=1710034065 (Juan Pérez) | fecha=2026-11-10 | hora=07:05\n")
         != std::string::npos);
   CHECK(texto.find("0004 | MARCAR SALIDA  | cédula=1710034065 (Juan Pérez) | fecha=2026-11-10 | hora=09:05\n")
         != std::string::npos);
   delete sistema;
   delete registros;
}

// Verifica que si el profesor no está en el sistema la línea se escriba igual, sin el paréntesis:
// el nombre es solo para leer.
TEST_CASE("ArchivoRegistros_guardarClase_sinNombre")
{
   ArchivoTemporal temporal("prueba_sin_nombre.tmp", "");
   ArchivoRegistros* registros = new ArchivoRegistros("prueba_sin_nombre.tmp");
   SistemaAsistencia* sistema = new SistemaAsistencia();
   CHECK(registros->guardarClase(sistema, "1710034065", "19:00", "C-301"));
   CHECK(temporal.leer().find("0001 | ASIGNAR CLASE  | cédula=1710034065 | horario=19:00-21:00 | aula=C-301\n")
         != std::string::npos);
   delete sistema;
   delete registros;
}

// Verifica que guardar y cargar dé lo mismo: lo que se escribió con un sistema se reproduce completo en
// otro sistema vacío (profesor, franja, entrada y salida) y la numeración continúa donde quedó.
TEST_CASE("ArchivoRegistros_guardarYCargar_daLoMismo")
{
   ArchivoTemporal temporal("prueba_ida_vuelta.tmp", "");
   {
      ArchivoRegistros* registros = new ArchivoRegistros("prueba_ida_vuelta.tmp");
      SistemaAsistencia* sistema = new SistemaAsistencia();
      REQUIRE(sistema->agregarProfesor(new Profesor("1710034065", "Juan", "Pérez")));
      registros->guardarProfesor("1710034065", "Juan", "Pérez");
      registros->guardarClase(sistema, "1710034065", "07:00", "A-101");
      registros->guardarAsistencia(sistema, true, "1710034065", "2026-11-10", "07:05");
      registros->guardarAsistencia(sistema, false, "1710034065", "2026-11-10", "09:05");
      delete sistema;
      delete registros;
   }

   ArchivoRegistros* registros = new ArchivoRegistros("prueba_ida_vuelta.tmp");
   SistemaAsistencia* sistema = new SistemaAsistencia();
   std::string salida;
   int cargadas = 0;
   {
      CapturaSalidaRegistros captura;
      cargadas = registros->cargar(sistema);
      salida = captura.texto();
   }
   CHECK(cargadas == 4);
   CHECK(salida == "Se cargaron 4 operaciones de registros.txt.\n");
   CHECK(sistema->existeProfesor("1710034065"));
   CHECK(sistema->existeAsistencia("1710034065", "2026-11-10", "07:00"));
   std::string ocupante;
   CHECK(sistema->aulaOcupada("A-101", "07:00", ocupante));
   CHECK(ocupante == "1710034065");
   CHECK(registros->getUltimoNumero() == 4);

   // La siguiente acción continúa la numeración
   CHECK(registros->guardarProfesor("0926687856", "Ana", "Ruiz"));
   CHECK(temporal.leer().find("0005 | NUEVO PROFESOR | cédula=0926687856") != std::string::npos);
   delete sistema;
   delete registros;
}

// ---------------------------------------------------------------------
// Formato anterior
// ---------------------------------------------------------------------

// Verifica que las líneas del formato anterior (PROFESOR, FRANJA, ENTRADA, SALIDA) se sigan cargando, y
// que al guardar después se use el formato nuevo con la numeración que sigue.
TEST_CASE("ArchivoRegistros_cargar_formatoAnterior")
{
   ArchivoTemporal temporal("prueba_anterior.tmp",
      "# Registros del sistema de asistencia docente\n"
      "# Cada línea es una operación: número | tipo | datos. No editar a mano.\n"
      "0001 | PROFESOR | cedula=1710034065 | nombre=Juan | apellido=Pérez\n"
      "0002 | FRANJA   | cedula=1710034065 | inicio=07:00 | aula=A-101\n"
      "0003 | ENTRADA  | cedula=1710034065 | fecha=2026-11-10 | hora=07:04\n"
      "0004 | SALIDA   | cedula=1710034065 | fecha=2026-11-10 | hora=09:02\n");
   ArchivoRegistros* registros = new ArchivoRegistros("prueba_anterior.tmp");
   SistemaAsistencia* sistema = new SistemaAsistencia();
   std::string salida;
   int cargadas = 0;
   {
      CapturaSalidaRegistros captura;
      cargadas = registros->cargar(sistema);
      salida = captura.texto();
   }
   CHECK(cargadas == 4);
   CHECK(salida == "Se cargaron 4 operaciones de registros.txt.\n");
   CHECK(sistema->existeAsistencia("1710034065", "2026-11-10", "07:00"));

   CHECK(registros->guardarClase(sistema, "1710034065", "09:00", "B-201"));
   CHECK(temporal.leer().find("0005 | ASIGNAR CLASE  | cédula=1710034065 (Juan Pérez) | horario=09:00-11:00 | aula=B-201\n")
         != std::string::npos);
   delete sistema;
   delete registros;
}

// Verifica que un mismo archivo pueda mezclar los dos formatos (las líneas viejas arriba y las nuevas
// abajo, como queda tras actualizar el programa).
TEST_CASE("ArchivoRegistros_cargar_formatosMezclados")
{
   ArchivoTemporal temporal("prueba_mezcla.tmp",
      "0001 | PROFESOR | cedula=1710034065 | nombre=Juan | apellido=Pérez\n"
      "0002 | ASIGNAR CLASE  | cédula=1710034065 (Juan Pérez) | horario=07:00-09:00 | aula=A-101\n"
      "0003 | ENTRADA  | cedula=1710034065 | fecha=2026-11-10 | hora=07:04\n"
      "0004 | MARCAR SALIDA  | cédula=1710034065 (Juan Pérez) | fecha=2026-11-10 | hora=09:02\n");
   ArchivoRegistros* registros = new ArchivoRegistros("prueba_mezcla.tmp");
   SistemaAsistencia* sistema = new SistemaAsistencia();
   int cargadas = 0;
   {
      CapturaSalidaRegistros captura;
      cargadas = registros->cargar(sistema);
   }
   CHECK(cargadas == 4);
   delete sistema;
   delete registros;
}

// ---------------------------------------------------------------------
// Líneas ignoradas y avisos
// ---------------------------------------------------------------------

// Verifica el caso pedido: alguien borró la línea NUEVO PROFESOR, así que las líneas de ese profesor no se
// pueden aplicar. Se avisa el motivo claro y se agrupan en un solo aviso por profesor, aunque las líneas no
// sean seguidas (2, 3 y 5); otro profesor ausente tiene su propio aviso. También se avisa el N.º que falta.
TEST_CASE("ArchivoRegistros_cargar_profesorNoExisteAgrupado")
{
   ArchivoTemporal temporal("prueba_sin_profesor.tmp",
      "# REGISTROS DEL SISTEMA DE ASISTENCIA DOCENTE\n"
      "0002 | ASIGNAR CLASE  | cédula=1710034065 (Juan Pérez) | horario=07:00-09:00 | aula=A-101\n"
      "0003 | MARCAR ENTRADA | cédula=1710034065 (Juan Pérez) | fecha=2026-11-10 | hora=07:04\n"
      "0004 | ASIGNAR CLASE  | cédula=0926687856 (Ana Ruiz) | horario=09:00-11:00 | aula=B-201\n"
      "0005 | MARCAR SALIDA  | cédula=1710034065 (Juan Pérez) | fecha=2026-11-10 | hora=09:02\n");
   ArchivoRegistros* registros = new ArchivoRegistros("prueba_sin_profesor.tmp");
   SistemaAsistencia* sistema = new SistemaAsistencia();
   std::string salida;
   int cargadas = 0;
   {
      CapturaSalidaRegistros captura;
      cargadas = registros->cargar(sistema);
      salida = captura.texto();
   }
   CHECK(cargadas == 0);
   CHECK(salida == "registros.txt: falta la acción N.º 1 (se borró una línea).\n"
                   "registros.txt: Líneas 2, 3 y 5 ignoradas: el profesor 1710034065 no existe.\n"
                   "registros.txt: Línea 4 ignorada: el profesor 0926687856 no existe.\n"
                   "Se cargaron 0 operaciones de registros.txt (4 ignoradas).\n");
   CHECK_FALSE(sistema->existeAsistencia("1710034065", "2026-11-10", "07:00"));
   delete sistema;
   delete registros;
}

// Verifica el ejemplo literal: con solo dos líneas ignoradas del mismo profesor el aviso usa "y".
TEST_CASE("ArchivoRegistros_cargar_profesorNoExisteDosLineas")
{
   ArchivoTemporal temporal("prueba_dos_lineas.tmp",
      "0002 | ASIGNAR CLASE  | cédula=1710034065 (Juan Pérez) | horario=07:00-09:00 | aula=A-101\n"
      "0003 | MARCAR ENTRADA | cédula=1710034065 (Juan Pérez) | fecha=2026-11-10 | hora=07:01\n");
   ArchivoRegistros* registros = new ArchivoRegistros("prueba_dos_lineas.tmp");
   SistemaAsistencia* sistema = new SistemaAsistencia();
   std::string salida;
   {
      CapturaSalidaRegistros captura;
      registros->cargar(sistema);
      salida = captura.texto();
   }
   CHECK(salida.find("registros.txt: Líneas 2 y 3 ignoradas: el profesor 1710034065 no existe.\n")
         != std::string::npos);
   delete sistema;
   delete registros;
}

// Verifica que muchas líneas ignoradas (más que la capacidad inicial de 4) se guarden todas al crecer los
// arreglos y salgan en un solo aviso.
TEST_CASE("ArchivoRegistros_cargar_muchasIgnoradasCrece")
{
   std::string contenido;
   for (int i = 1; i <= 6; i++)
   {
      contenido += "000" + std::to_string(i)
                 + " | MARCAR ENTRADA | cédula=1710034065 | fecha=2026-11-10 | hora=07:0" + std::to_string(i) + "\n";
   }
   ArchivoTemporal temporal("prueba_muchas.tmp", contenido);
   ArchivoRegistros* registros = new ArchivoRegistros("prueba_muchas.tmp");
   SistemaAsistencia* sistema = new SistemaAsistencia();
   std::string salida;
   {
      CapturaSalidaRegistros captura;
      registros->cargar(sistema);
      salida = captura.texto();
   }
   CHECK(salida == "registros.txt: Líneas 1, 2, 3, 4, 5 y 6 ignoradas: el profesor 1710034065 no existe.\n"
                   "Se cargaron 0 operaciones de registros.txt (6 ignoradas).\n");
   delete sistema;
   delete registros;
}

// Verifica una línea con el formato roto (se avisa con su línea física, porque no tiene N.º válido) y
// un salto en la numeración (se avisa el N.º que falta). Las demás líneas se cargan.
TEST_CASE("ArchivoRegistros_cargar_lineaRotaYSalto")
{
   ArchivoTemporal temporal("prueba_rota.tmp",
      "# comentario\n"
      "0001 | NUEVO PROFESOR | cédula=1710034065 | nombre=Juan | apellido=Pérez\n"
      "esto no es una línea de registros\n"
      "0003 | NUEVO PROFESOR | cédula=0926687856 | nombre=Ana | apellido=Ruiz\n");
   ArchivoRegistros* registros = new ArchivoRegistros("prueba_rota.tmp");
   SistemaAsistencia* sistema = new SistemaAsistencia();
   std::string salida;
   int cargadas = 0;
   {
      CapturaSalidaRegistros captura;
      cargadas = registros->cargar(sistema);
      salida = captura.texto();
   }
   CHECK(cargadas == 2);
   CHECK(salida == "registros.txt: falta la acción N.º 2 (se borró una línea).\n"
                   "registros.txt: Línea 3 del archivo ignorada: formato inválido.\n"
                   "Se cargaron 2 operaciones de registros.txt (1 ignoradas).\n");
   CHECK(registros->getUltimoNumero() == 3);
   delete sistema;
   delete registros;
}

// Verifica los demás motivos: un N.º repetido (línea física), una cédula ya registrada y una clase que
// el sistema rechaza (la misma franja dos veces); cada uno con su propio aviso. También el salto de varios
// números seguidos.
TEST_CASE("ArchivoRegistros_cargar_otrosMotivos")
{
   ArchivoTemporal temporal("prueba_motivos.tmp",
      "0001 | NUEVO PROFESOR | cédula=1710034065 | nombre=Juan | apellido=Pérez\n"
      "0001 | NUEVO PROFESOR | cédula=0926687856 | nombre=Ana | apellido=Ruiz\n"
      "0002 | NUEVO PROFESOR | cédula=1710034065 | nombre=Juan | apellido=Pérez\n"
      "0003 | ASIGNAR CLASE  | cédula=1710034065 | horario=07:00-09:00 | aula=A-101\n"
      "0007 | ASIGNAR CLASE  | cédula=1710034065 | horario=07:00-09:00 | aula=B-202\n");
   ArchivoRegistros* registros = new ArchivoRegistros("prueba_motivos.tmp");
   SistemaAsistencia* sistema = new SistemaAsistencia();
   std::string salida;
   int cargadas = 0;
   {
      CapturaSalidaRegistros captura;
      cargadas = registros->cargar(sistema);
      salida = captura.texto();
   }
   CHECK(cargadas == 2);
   CHECK(salida == "registros.txt: faltan las acciones N.º 4 a 6 (se borraron líneas).\n"
                   "registros.txt: Línea 2 del archivo ignorada: número repetido o fuera de orden.\n"
                   "registros.txt: Línea 2 ignorada: la cédula 1710034065 ya estaba registrada.\n"
                   "registros.txt: Línea 7 ignorada: el profesor 1710034065 ya tenía esa franja, el aula estaba ocupada o el NRC era de otro profesor.\n"
                   "Se cargaron 2 operaciones de registros.txt (3 ignoradas).\n");
   CHECK_FALSE(sistema->existeProfesor("0926687856"));   // su línea tenía el N.º repetido
   delete sistema;
   delete registros;
}

// Verifica que si el archivo no se puede escribir (la carpeta no existe) guardar devuelva false y no gaste
// el número: la operación queda solo en memoria.
TEST_CASE("ArchivoRegistros_guardar_noSePuedeEscribir")
{
   ArchivoRegistros* registros = new ArchivoRegistros("carpeta_que_no_existe/prueba.tmp");
   CHECK_FALSE(registros->guardarProfesor("1710034065", "Juan", "Pérez"));
   CHECK(registros->getUltimoNumero() == 0);
   delete registros;
}

// ---------------------------------------------------------------------
// NRC (decisión 59)
// ---------------------------------------------------------------------

// Verifica que guardarClase escriba el NRC al final y que al cargar la franja vuelva con su NRC.
TEST_CASE("ArchivoRegistros_guardarYCargar_conNrc")
{
   ArchivoTemporal temporal("prueba_nrc.tmp", "");
   {
      ArchivoRegistros* registros = new ArchivoRegistros("prueba_nrc.tmp");
      SistemaAsistencia* sistema = new SistemaAsistencia();
      REQUIRE(sistema->agregarProfesor(new Profesor("1710034065", "Juan", "Pérez")));
      registros->guardarProfesor("1710034065", "Juan", "Pérez");
      CHECK(registros->guardarClase(sistema, "1710034065", "07:00", "A-101", "12345"));
      delete sistema;
      delete registros;
   }
   CHECK(temporal.leer().find(
            "0002 | ASIGNAR CLASE  | cédula=1710034065 (Juan Pérez) | horario=07:00-09:00 | aula=A-101 | nrc=12345\n")
         != std::string::npos);

   ArchivoRegistros* registros = new ArchivoRegistros("prueba_nrc.tmp");
   SistemaAsistencia* sistema = new SistemaAsistencia();
   std::string salida;
   {
      CapturaSalidaRegistros captura;
      CHECK(registros->cargar(sistema) == 2);
      salida = captura.texto();
   }
   CHECK(salida == "Se cargaron 2 operaciones de registros.txt.\n");
   std::string dueno;
   CHECK(sistema->nrcAsignado("12345", dueno));
   CHECK(dueno == "1710034065");
   delete sistema;
   delete registros;
}

// Verifica que las líneas sin NRC (formato anterior y formato nuevo de antes del NRC) se carguen con
// NRC vacío: la franja queda «sin NRC» y no bloquea a otro profesor.
TEST_CASE("ArchivoRegistros_cargar_lineasSinNrc")
{
   ArchivoTemporal temporal("prueba_sin_nrc.tmp",
      "0001 | PROFESOR | cedula=1710034065 | nombre=Juan | apellido=Pérez\n"
      "0002 | FRANJA   | cedula=1710034065 | inicio=07:00 | aula=A-101\n"
      "0003 | ASIGNAR CLASE  | cédula=1710034065 (Juan Pérez) | horario=09:00-11:00 | aula=B-201\n");
   ArchivoRegistros* registros = new ArchivoRegistros("prueba_sin_nrc.tmp");
   SistemaAsistencia* sistema = new SistemaAsistencia();
   {
      CapturaSalidaRegistros captura;
      CHECK(registros->cargar(sistema) == 3);
   }
   Profesor* profesor = sistema->getArbolProfesores()->buscar("1710034065");
   REQUIRE(profesor != nullptr);
   CHECK(profesor->getFranjas()->getTamanio() == 2);
   CHECK(profesor->getFranjas()->obtener(0)->getNrc() == "");
   CHECK(profesor->getFranjas()->obtener(1)->getNrc() == "");
   std::string dueno;
   CHECK_FALSE(sistema->nrcAsignado("", dueno));
   delete sistema;
   delete registros;
}
