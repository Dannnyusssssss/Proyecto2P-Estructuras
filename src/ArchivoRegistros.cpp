// Archivo: ArchivoRegistros.cpp
// Contiene la implementación de la clase ArchivoRegistros (decisiones 42, 55 y 56).
// Es el único archivo del programa que usa <fstream> para registros.txt (regla 8).

#include "ArchivoRegistros.h"
#include "Validador.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <fstream>   // para leer y escribir registros.txt; solo en este archivo (regla 8)

// La numeración empieza en 0: la primera línea escrita será la 0001.
ArchivoRegistros::ArchivoRegistros(std::string ruta) : ruta(ruta), ultimoNumero(0)
{
}

// No hay punteros propios: cada operación abre y cierra el archivo por su cuenta.
ArchivoRegistros::~ArchivoRegistros()
{
}

int ArchivoRegistros::getUltimoNumero(void) const
{
   return ultimoNumero;
}

std::string ArchivoRegistros::getRuta(void) const
{
   return ruta;
}

// Formato nuevo (decisión 56): "0001 | NUEVO PROFESOR | cédula=... | nombre=... | apellido=...".
bool ArchivoRegistros::guardarProfesor(std::string cedula, std::string nombre, std::string apellido)
{
   return escribirLinea("NUEVO PROFESOR", "cédula=" + cedula + " | nombre=" + nombre + " | apellido=" + apellido);
}

// "0002 | ASIGNAR CLASE  | cédula=... (Nombre Apellido) | horario=07:00-09:00 | aula=A-101 | nrc=12345".
bool ArchivoRegistros::guardarClase(const SistemaAsistencia* sistema, std::string cedula, std::string horaInicio,
                                    std::string aula, std::string nrc)
{
   // La franja dura 2 horas: con "07:00", las horas son 7 y 7 + 2 = 9. horaInicio ya pasó por el Validador
   int inicio = std::stoi(horaInicio.substr(0, 2));
   std::ostringstream horario;
   horario << std::setw(2) << std::setfill('0') << inicio << ":00-"
           << std::setw(2) << std::setfill('0') << (inicio + 2) << ":00";
   // El NRC va al final y solo si existe (decisión 59): una franja sin NRC se guarda como antes
   std::string datos = cedulaConNombre(sistema, cedula) + " | horario=" + horario.str() + " | aula=" + aula;
   if (!nrc.empty())
   {
      datos += " | nrc=" + nrc;
   }
   return escribirLinea("ASIGNAR CLASE", datos);
}

// "0003 | MARCAR ENTRADA | cédula=... (Nombre Apellido) | fecha=2026-12-18 | hora=07:01".
bool ArchivoRegistros::guardarAsistencia(const SistemaAsistencia* sistema, bool entrada, std::string cedula,
                                         std::string fecha, std::string hora)
{
   return escribirLinea(entrada ? "MARCAR ENTRADA" : "MARCAR SALIDA",
                        cedulaConNombre(sistema, cedula) + " | fecha=" + fecha + " | hora=" + hora);
}

// Agrega una línea numerada al final del archivo.
bool ArchivoRegistros::escribirLinea(std::string tipo, std::string datos)
{
   // Se averigua si el archivo ya existe intentando abrirlo para leer; el bloque cierra
   // el ifstream al terminar, antes de abrir el mismo archivo para escribir
   bool existe = false;
   {
      std::ifstream prueba(ruta);
      existe = prueba.is_open();
   }

   // El Validador acepta como máximo 6 dígitos: una línea con un número mayor se guardaría,
   // pero se ignoraría al volver a abrir el programa. Es mejor no escribirla y avisar
   int numero = ultimoNumero + 1;
   if (numero > 999999)
   {
      return false;
   }

   // std::ios::app escribe siempre al final: las líneas anteriores no se tocan. Si no existe, lo crea
   std::ofstream archivo(ruta, std::ios::app);
   if (!archivo.is_open())
   {
      return false;
   }

   // Un archivo nuevo empieza con el encabezado que explica cada parte de una línea (decisión 56)
   if (!existe)
   {
      archivo << "# REGISTROS DEL SISTEMA DE ASISTENCIA DOCENTE\n"
              << "# Cada línea es una acción hecha en el sistema, en orden. Al abrir el programa se repiten todas.\n"
              << "#   N.º               número de la acción (si falta alguno, se borró una línea)\n"
              << "#   NUEVO PROFESOR    se registró un profesor\n"
              << "#   ASIGNAR CLASE     se asignó a un profesor una franja de 2 horas en un aula\n"
              << "#   MARCAR ENTRADA    el profesor registró su entrada\n"
              << "#   MARCAR SALIDA     el profesor registró su salida\n";
   }

   // Número con cuatro dígitos y ceros a la izquierda (1 -> "0001"). El tipo se rellena con espacios hasta
   // 14 letras (lo que mide "NUEVO PROFESOR") para que las columnas queden alineadas
   std::ostringstream numeroTexto;
   numeroTexto << std::setw(4) << std::setfill('0') << numero;
   std::string tipoAlineado = tipo;
   while (tipoAlineado.size() < 14)
   {
      tipoAlineado += ' ';
   }
   archivo << numeroTexto.str() << " | " << tipoAlineado << " | " << datos << "\n";

   // Lo escrito con << queda primero en un buffer; flush lo entrega al sistema en este momento, así un
   // disco lleno se detecta en la comprobación de abajo y no recién al cerrar el archivo
   archivo.flush();
   if (!archivo)
   {
      return false;   // no se escribió: no se gasta el número
   }
   ultimoNumero = numero;   // la línea quedó escrita: la siguiente usará el número que sigue
   return true;
}

// El nombre se busca en el árbol de profesores del sistema (búsqueda por cédula).
std::string ArchivoRegistros::cedulaConNombre(const SistemaAsistencia* sistema, std::string cedula) const
{
   std::string texto = "cédula=" + cedula;
   const Profesor* profesor = sistema->getArbolProfesores()->buscar(cedula);
   if (profesor != nullptr)
   {
      texto += " (" + profesor->getNombre() + " " + profesor->getApellido() + ")";
   }
   return texto;
}

// Saca el valor de un campo: en "... | aula=A-101 | ..." el campo "aula" da "A-101".
std::string ArchivoRegistros::valorCampo(std::string linea, std::string campo)
{
   // Se busca con "| " delante para no confundir un campo con otra palabra que termine igual
   std::string marca = "| " + campo + "=";
   std::size_t inicio = linea.find(marca);
   if (inicio == std::string::npos)
   {
      return "";   // la línea no tiene ese campo
   }
   inicio += marca.size();   // el valor empieza justo después del "="

   // El valor termina en el siguiente separador " |" o, si es el último campo, al final de la línea
   std::size_t fin = linea.find(" |", inicio);
   if (fin == std::string::npos)
   {
      return linea.substr(inicio);
   }
   return linea.substr(inicio, fin - inicio);
}

// La regex del Validador garantizó que después de "cédula=" o "cedula=" vienen 10 dígitos.
std::string ArchivoRegistros::cedulaDe(std::string linea)
{
   std::string nueva = "| cédula=";    // formato nuevo, con tilde
   std::string vieja = "| cedula=";    // formato anterior
   std::size_t posicion = linea.find(nueva);
   if (posicion != std::string::npos)
   {
      return linea.substr(posicion + nueva.size(), 10);
   }
   posicion = linea.find(vieja);
   if (posicion != std::string::npos)
   {
      return linea.substr(posicion + vieja.size(), 10);
   }
   return "";
}

// Los tres arreglos van en paralelo: la posición i describe la misma línea ignorada.
void ArchivoRegistros::anotarIgnorada(int*& numeros, bool*& delArchivo, std::string*& motivos, int& cantidad,
                                      int& capacidad, int numero, bool esDelArchivo, std::string motivo)
{
   // Si los arreglos están llenos se crean otros del doble, se copia todo y se liberan los viejos
   if (cantidad == capacidad)
   {
      int nuevaCapacidad = capacidad * 2;
      int* nuevosNumeros = new int[nuevaCapacidad];
      bool* nuevosDelArchivo = new bool[nuevaCapacidad];
      std::string* nuevosMotivos = new std::string[nuevaCapacidad];
      for (int i = 0; i < cantidad; i++)
      {
         *(nuevosNumeros + i) = *(numeros + i);
         *(nuevosDelArchivo + i) = *(delArchivo + i);
         *(nuevosMotivos + i) = *(motivos + i);
      }
      delete[] numeros;
      delete[] delArchivo;
      delete[] motivos;
      numeros = nuevosNumeros;     // los parámetros son referencias: quien llamó ve los arreglos nuevos
      delArchivo = nuevosDelArchivo;
      motivos = nuevosMotivos;
      capacidad = nuevaCapacidad;
   }
   *(numeros + cantidad) = numero;
   *(delArchivo + cantidad) = esDelArchivo;
   *(motivos + cantidad) = motivo;
   cantidad++;
}

// Agrupa por motivo: recorre las líneas en orden y, por cada una que todavía no se avisó, junta todas las
// que tienen el mismo motivo (y la misma clase de número) en un solo aviso.
void ArchivoRegistros::mostrarIgnoradas(const int* numeros, const bool* delArchivo, const std::string* motivos,
                                        int cantidad)
{
   bool* avisada = new bool[cantidad];   // marca las líneas que ya salieron en algún aviso
   for (int i = 0; i < cantidad; i++)
   {
      *(avisada + i) = false;
   }

   for (int i = 0; i < cantidad; i++)
   {
      if (*(avisada + i))
      {
         continue;
      }

      // Primera pasada: cuántas líneas comparten este motivo, para saber dónde va la "y"
      int total = 0;
      for (int j = i; j < cantidad; j++)
      {
         if (*(motivos + j) == *(motivos + i) && *(delArchivo + j) == *(delArchivo + i))
         {
            total++;
         }
      }

      // Segunda pasada: se escriben los números ("2", "2 y 3" o "2, 3 y 5") y se marcan como avisados
      std::ostringstream lista;
      int escritas = 0;
      for (int j = i; j < cantidad; j++)
      {
         if (*(motivos + j) == *(motivos + i) && *(delArchivo + j) == *(delArchivo + i))
         {
            if (escritas > 0)
            {
               lista << ((escritas == total - 1) ? " y " : ", ");   // antes del último va "y"
            }
            lista << *(numeros + j);
            escritas++;
            *(avisada + j) = true;
         }
      }

      // Singular o plural, y "del archivo" cuando el número es la línea física y no el N.º de la acción
      std::cout << "registros.txt: " << (total == 1 ? "Línea " : "Líneas ") << lista.str()
                << (*(delArchivo + i) ? " del archivo" : "") << (total == 1 ? " ignorada: " : " ignoradas: ")
                << *(motivos + i) << "." << std::endl;
   }

   delete[] avisada;
}

// Lee el archivo y vuelve a aplicar cada operación con los métodos normales del sistema.
int ArchivoRegistros::cargar(SistemaAsistencia* sistema)
{
   std::ifstream archivo(ruta);
   // Si no existe (primera vez que se usa el programa), el sistema simplemente empieza vacío
   if (!archivo.is_open())
   {
      return 0;
   }

   // Líneas ignoradas: se juntan aquí y se avisan al final, agrupadas por motivo. Empiezan con lugar para 4
   int capacidad = 4;
   int cantidad = 0;
   int* numeros = new int[capacidad];
   bool* delArchivo = new bool[capacidad];
   std::string* motivos = new std::string[capacidad];

   std::string linea;
   int numeroFisico = 0;   // línea del archivo, contando los comentarios (para las líneas sin N.º válido)
   int cargadas = 0;       // operaciones que el sistema aceptó

   while (std::getline(archivo, linea))
   {
      numeroFisico++;

      // Si el archivo se editó con un programa que usa fin de línea de Windows, getline deja un '\r' al final
      if (!linea.empty() && linea[linea.size() - 1] == '\r')
      {
         linea.erase(linea.size() - 1);
      }

      // Las líneas vacías y los comentarios (empiezan con #) no son operaciones
      if (linea.empty() || linea[0] == '#')
      {
         continue;
      }

      // La forma de la línea y cada dato se revisan con regex en el Validador (formato nuevo o anterior)
      if (!Validador::validarLineaRegistro(linea))
      {
         anotarIgnorada(numeros, delArchivo, motivos, cantidad, capacidad, numeroFisico, true, "formato inválido");
         continue;
      }

      // stoi es seguro: la regex garantizó que la línea empieza con 4 a 6 dígitos, que caben en un int
      int numero = std::stoi(linea.substr(0, linea.find(' ')));

      // Un número que no avanza (repetido o fuera de orden) indica que la línea se copió o se editó a mano
      if (numero <= ultimoNumero)
      {
         anotarIgnorada(numeros, delArchivo, motivos, cantidad, capacidad, numeroFisico, true,
                        "número repetido o fuera de orden");
         continue;
      }

      // Un salto en la numeración significa que se borraron líneas: se informa cuáles faltan
      if (numero == ultimoNumero + 2)
      {
         std::cout << "registros.txt: falta la acción N.º " << (ultimoNumero + 1) << " (se borró una línea)."
                   << std::endl;
      }
      else if (numero > ultimoNumero + 2)
      {
         std::cout << "registros.txt: faltan las acciones N.º " << (ultimoNumero + 1) << " a " << (numero - 1)
                   << " (se borraron líneas)." << std::endl;
      }
      // Desde aquí la numeración continúa a partir de esta línea, se acepte o no la operación
      ultimoNumero = numero;

      std::string cedula = cedulaDe(linea);
      std::string motivo;   // queda vacío si la operación se aplicó

      // El tipo se reconoce por el texto " | TIPO" (ningún dato puede contener "|"; lo impide el Validador).
      // Cada tipo tiene su nombre nuevo y el del formato anterior
      bool esProfesor = linea.find(" | NUEVO PROFESOR") != std::string::npos
                     || linea.find(" | PROFESOR") != std::string::npos;
      bool esClase = linea.find(" | ASIGNAR CLASE") != std::string::npos
                  || linea.find(" | FRANJA") != std::string::npos;

      if (esProfesor)
      {
         // Igual que en el menú: si el sistema lo rechaza, quien llamó sigue siendo dueño y lo libera (decisión 4)
         Profesor* profesor = new Profesor(cedula, valorCampo(linea, "nombre"), valorCampo(linea, "apellido"));
         if (!sistema->agregarProfesor(profesor))
         {
            delete profesor;
            motivo = "la cédula " + cedula + " ya estaba registrada";
         }
      }
      else if (!sistema->existeProfesor(cedula))
      {
         // Clase, entrada o salida de un profesor que no se cargó (por ejemplo, alguien borró su línea
         // NUEVO PROFESOR): no se intenta aplicar y se avisa con el motivo concreto
         motivo = "el profesor " + cedula + " no existe";
      }
      else if (esClase)
      {
         // Hora de inicio: "horario=07:00-09:00" (nuevo) o "inicio=07:00" (anterior); la franja dura 2 horas
         std::string horario = valorCampo(linea, "horario");
         if (horario.empty())
         {
            horario = valorCampo(linea, "inicio");
         }
         int horaInicio = std::stoi(horario.substr(0, 2));
         // NRC (decisión 59): las líneas sin "nrc=" (formato anterior o guardadas antes del NRC) dan ""
         // y la franja queda «sin NRC»
         FranjaHoraria* franja = new FranjaHoraria(new Hora(horaInicio, 0), new Hora(horaInicio + 2, 0),
                                                   valorCampo(linea, "aula"), cedula, valorCampo(linea, "nrc"));
         if (!sistema->agregarFranja(cedula, franja))
         {
            delete franja;   // rechazada: se libera junto con sus dos horas (decisión 4)
            motivo = "el profesor " + cedula + " ya tenía esa franja, el aula estaba ocupada o el NRC era de otro profesor";
         }
      }
      else
      {
         // Entrada o salida: el sistema solo consulta la hora, así que aquí se libera después
         bool entrada = linea.find(" | MARCAR ENTRADA") != std::string::npos
                     || linea.find(" | ENTRADA") != std::string::npos;
         Hora* hora = new Hora(valorCampo(linea, "hora"));
         std::string fecha = valorCampo(linea, "fecha");
         bool aceptada = entrada ? sistema->registrarEntrada(cedula, fecha, hora)
                                 : sistema->registrarSalida(cedula, fecha, hora);
         delete hora;
         if (!aceptada)
         {
            motivo = "la asistencia del profesor " + cedula
                   + " no cumple las reglas (repetida, sin entrada o fuera de horario)";
         }
      }

      if (motivo.empty())
      {
         cargadas++;
      }
      else
      {
         // Se avisa con el N.º de la acción, que es el que se ve al principio de la línea
         anotarIgnorada(numeros, delArchivo, motivos, cantidad, capacidad, numero, false, motivo);
      }
   }

   // Avisos agrupados y resumen, para que el usuario sepa qué se recuperó y qué no
   mostrarIgnoradas(numeros, delArchivo, motivos, cantidad);
   std::cout << "Se cargaron " << cargadas << " operaciones de registros.txt";
   if (cantidad > 0)
   {
      std::cout << " (" << cantidad << " ignoradas)";
   }
   std::cout << "." << std::endl;

   // Los arreglos eran solo para esta carga
   delete[] numeros;
   delete[] delArchivo;
   delete[] motivos;
   return cargadas;
}
