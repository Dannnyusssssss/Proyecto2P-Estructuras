/***********************************************************************
 * Module:  Validador.cpp
 * Author:  gdann
 * Modified: martes, 3 de noviembre de 2026 9:47:10
 * Purpose: Implementation of the class Validador
 ***********************************************************************/

// Archivo: Validador.cpp
// Contiene la implementación de la clase Validador.
// Cada expresión regular se declara static const dentro de su método para que
// se construya una sola vez y no en cada llamada.

#include "Validador.h"
#include <regex>

////////////////////////////////////////////////////////////////////////
// Name:       Validador::validarCedula(std::string cedula)
// Purpose:    Implementation of Validador::validarCedula()
// Parameters:
// - cedula
// Return:     bool
////////////////////////////////////////////////////////////////////////

// Valida una cédula ecuatoriana con el algoritmo oficial de módulo 10.
bool Validador::validarCedula(std::string cedula)
{
   // Paso 1 - Formato: exactamente 10 dígitos.
   // Acepta "1710034065". Rechaza vacío, 9 u 11 dígitos, letras, espacios o guiones.
   static const std::regex formato(R"(^\d{10}$)");
   if (!std::regex_match(cedula, formato))
   {
      return false;
   }

   // Paso 2 - Provincia: los dos primeros dígitos entre 01 y 24, o 30 (registrados en el exterior).
   // 0[1-9] cubre 01-09, 1\d cubre 10-19, 2[0-4] cubre 20-24.
   // Rechaza 00, 25-29 y 31-99.
   static const std::regex provincia(R"(^(0[1-9]|1\d|2[0-4]|30)\d{8}$)");
   if (!std::regex_match(cedula, provincia))
   {
      return false;
   }

   // Paso 3 - Tercer dígito menor que 6 (0 a 5 corresponde a persona natural).
   // Rechaza 6, 7, 8 y 9 en la tercera posición.
   static const std::regex tercerDigito(R"(^\d{2}[0-5]\d{7}$)");
   if (!std::regex_match(cedula, tercerDigito))
   {
      return false;
   }

   // Paso 4 - Dígito verificador. Una regex no puede hacer cuentas, por eso este paso es aritmético.
   // A estas alturas la regex ya garantizó que los 10 caracteres son dígitos.
   int suma = 0;
   for (int i = 0; i < 9; i++)   // se recorren solo los primeros 9 dígitos
   {
      // Restar '0' convierte el carácter del dígito en su valor numérico ('7' - '0' = 7)
      int digito = cedula[i] - '0';

      // Las posiciones impares (1.ª, 3.ª, 5.ª, 7.ª, 9.ª) son los índices pares 0, 2, 4, 6, 8:
      // esas se multiplican por 2; las posiciones pares se multiplican por 1 (quedan igual).
      if (i % 2 == 0)
      {
         digito = digito * 2;

         // Si el producto pasa de 9 se le resta 9 (equivale a sumar sus dos cifras: 14 -> 1+4 = 5)
         if (digito > 9)
         {
            digito = digito - 9;
         }
      }

      // Se acumulan todos los resultados
      suma = suma + digito;
   }

   // El verificador es lo que le falta a la suma para llegar a la siguiente decena.
   // El % 10 final hace que, si la suma ya es múltiplo de 10, el verificador sea 0 y no 10.
   int verificador = (10 - (suma % 10)) % 10;

   // La cédula es real solo si el verificador calculado coincide con el décimo dígito
   int decimoDigito = cedula[9] - '0';
   return verificador == decimoDigito;
}

////////////////////////////////////////////////////////////////////////
// Name:       Validador::validarNombre(std::string nombre)
// Purpose:    Implementation of Validador::validarNombre()
// Parameters:
// - nombre
// Return:     bool
////////////////////////////////////////////////////////////////////////

// Valida un nombre o apellido: es válido si no hay ningún motivo para rechazarlo (decisión 65).
bool Validador::validarNombre(std::string nombre)
{
   return motivoNombre(nombre).empty();
}

// Agregado en el paso 43 (decisión 65).
// Primero el formato con la regex de siempre; después cada palabra con las reglas del idioma.
std::string Validador::motivoNombre(std::string nombre)
{
   if (nombre.empty())
   {
      return "está vacío";
   }
   // Una "letra" es una de A-Z, a-z o una vocal con tilde, ñ o ü.
   // Las letras con tilde ocupan 2 bytes en UTF-8, por eso van como alternativas (|)
   // y no dentro de [ ], donde la regex las partiría en bytes sueltos.
   // Estructura: una palabra de letras, seguida de cero o más grupos "un espacio + palabra".
   // Acepta "Juan", "María José", "Ñañez".
   // Rechaza vacío, solo espacios, espacios al inicio o al final, dos espacios seguidos,
   // dígitos ("Juan3") y símbolos.
   static const std::regex patron(
      R"(^(?:[A-Za-z]|á|é|í|ó|ú|Á|É|Í|Ó|Ú|ñ|Ñ|ü|Ü)+)"
      R"((?: (?:[A-Za-z]|á|é|í|ó|ú|Á|É|Í|Ó|Ú|ñ|Ñ|ü|Ü)+)*$)");
   if (!std::regex_match(nombre, patron))
   {
      return "use solo letras, separando las palabras con un espacio";
   }

   // Las reglas se revisan en minúsculas, así "Aaa" y "aaa" cuentan igual como letra repetida
   std::string minusculas = convertirLetras(nombre, false);
   // Se recorre palabra por palabra: cada una termina en un espacio o en el final del texto.
   // Pasar a minúsculas no cambia la cantidad de bytes, así que las posiciones sirven en los dos textos
   std::string::size_type inicio = 0;
   while (inicio <= minusculas.size())
   {
      std::string::size_type fin = minusculas.find(' ', inicio);
      if (fin == std::string::npos)
      {
         fin = minusculas.size();   // la última palabra llega hasta el final
      }
      std::string motivo = motivoPalabra(minusculas.substr(inicio, fin - inicio));
      if (!motivo.empty())
      {
         // El motivo nombra la palabra tal como se escribió, para que se sepa cuál falló
         return "«" + nombre.substr(inicio, fin - inicio) + "» " + motivo;
      }
      inicio = fin + 1;   // salta el espacio; después de la última palabra queda fuera del texto y termina
   }
   return "";
}

// Agregado en el paso 43 (decisión 65).
// Cada regla es una expresión regular sobre la palabra en minúsculas. Una "letra" es a-z o una de á é í ó ú ñ ü,
// que ocupan 2 bytes en UTF-8 y por eso van como alternativas (|) y no dentro de [ ].
std::string Validador::motivoPalabra(std::string palabra)
{
   // Regla 1: entre 2 y 20 letras. Una sola letra ("J") se distingue de una palabra demasiado larga
   static const std::regex largoValido(R"(^(?:[a-z]|á|é|í|ó|ú|ñ|ü){2,20}$)");
   static const std::regex unaLetra(R"(^(?:[a-z]|á|é|í|ó|ú|ñ|ü)$)");
   if (!std::regex_match(palabra, largoValido))
   {
      return std::regex_match(palabra, unaLetra) ? "tiene menos de 2 letras" : "tiene más de 20 letras";
   }

   // Regla 2: al menos una vocal en algún lugar (regex_search busca dentro de la palabra). Rechaza "Xyz"
   static const std::regex vocal(R"([aeiou]|á|é|í|ó|ú|ü)");
   if (!std::regex_search(palabra, vocal))
   {
      return "no tiene vocales";
   }

   // Regla 3: una letra seguida de sí misma dos veces más. \1 repite exactamente lo que capturó el grupo,
   // también si es una letra de 2 bytes. Rechaza "Juuuan" y "Ñññ"; acepta "Llosa" (solo 2 seguidas)
   static const std::regex letraTriple(R"(((?:[a-z]|á|é|í|ó|ú|ñ|ü))\1\1)");
   if (std::regex_search(palabra, letraTriple))
   {
      return "tiene una letra repetida 3 veces seguidas";
   }

   // Regla 4: cinco consonantes seguidas (cualquier letra que no sea vocal, incluidas la y y la ñ).
   // Acepta "Schmidt" (s, c, h, m: 4 seguidas) y rechaza "Kstrnaj" (k, s, t, r, n: 5)
   static const std::regex cincoConsonantes(R"((?:[b-df-hj-np-tv-z]|ñ){5})");
   if (std::regex_search(palabra, cincoConsonantes))
   {
      return "tiene más de 4 consonantes seguidas";
   }

   // Regla 5: un grupo de 1 a 3 letras que se repite 3 veces seguidas ("sa" en "sasasa", "dw" en "dwdwdw",
   // "lan" en "lanlanlan"). El grupo de una letra ya lo atrapó la regla 3, con un motivo más claro
   static const std::regex grupoTriple(R"(((?:[a-z]|á|é|í|ó|ú|ñ|ü){1,3})\1\1)");
   if (std::regex_search(palabra, grupoTriple))
   {
      return "repite un grupo de letras 3 veces seguidas";
   }
   return "";
}

// Agregado en el paso 43 (decisión 65); partículas en el paso 44.
// Todo a minúsculas y luego la primera letra de cada palabra a mayúscula, salvo las partículas que no van al inicio.
std::string Validador::normalizarNombre(std::string nombre)
{
   // Partículas de los nombres compuestos ("María de los Ángeles", "De la Cruz"): van en minúscula, salvo que
   // sean la primera palabra. Es una regla del idioma, no una lista de nombres (decisión 47)
   static const std::regex particula(R"(^(?:de|del|la|las|los)$)");
   std::string minusculas = convertirLetras(nombre, false);
   std::string resultado;
   std::string::size_type inicio = 0;
   // Se recorre palabra por palabra, como en motivoNombre: cada una termina en un espacio o en el final
   while (inicio < minusculas.size())
   {
      std::string::size_type fin = minusculas.find(' ', inicio);
      if (fin == std::string::npos)
      {
         fin = minusculas.size();
      }
      std::string palabra = minusculas.substr(inicio, fin - inicio);
      if (inicio > 0 && std::regex_match(palabra, particula))
      {
         resultado += palabra;   // partícula en medio del nombre: queda toda en minúscula
      }
      else if (!palabra.empty())
      {
         // Una letra con tilde, ñ o ü empieza con el byte 0xC3 y ocupa 2 bytes; las demás, 1
         std::string::size_type largo = (static_cast<unsigned char>(palabra[0]) == 0xC3) ? 2 : 1;
         resultado += convertirLetras(palabra.substr(0, largo), true) + palabra.substr(largo);
      }
      if (fin < minusculas.size())
      {
         resultado += ' ';   // el espacio que separa esta palabra de la siguiente
      }
      inicio = fin + 1;
   }
   return resultado;
}

// Agregado en el paso 43.
// Sin <cctype> (regla 8, que además no conoce las letras con tilde): A-Z con la distancia ASCII y las letras de
// 2 bytes buscándolas en dos textos paralelos, donde cada mayúscula está en la misma posición que su minúscula.
std::string Validador::convertirLetras(std::string texto, bool aMayusculas)
{
   const std::string mayusculas = "ÁÉÍÓÚÑÜ";   // 7 letras de 2 bytes cada una
   const std::string minusculas = "áéíóúñü";   // en el mismo orden
   const std::string& desde = aMayusculas ? minusculas : mayusculas;
   const std::string& hacia = aMayusculas ? mayusculas : minusculas;
   std::string resultado;
   std::string::size_type i = 0;
   while (i < texto.size())
   {
      if (static_cast<unsigned char>(texto[i]) == 0xC3 && i + 1 < texto.size())
      {
         // Letra de 2 bytes: si está en la lista de origen, se cambia por la de la misma posición.
         // La posición debe ser par para no confundir el segundo byte de una letra con el primero de otra
         std::string letra = texto.substr(i, 2);
         std::string::size_type posicion = desde.find(letra);
         bool encontrada = posicion != std::string::npos && posicion % 2 == 0;
         resultado += encontrada ? hacia.substr(posicion, 2) : letra;
         i += 2;
         continue;
      }
      char c = texto[i];
      // En ASCII cada minúscula está 32 posiciones después de su mayúscula ('a' - 'A')
      if (aMayusculas && c >= 'a' && c <= 'z')
      {
         c = c - ('a' - 'A');
      }
      else if (!aMayusculas && c >= 'A' && c <= 'Z')
      {
         c = c + ('a' - 'A');
      }
      resultado += c;
      i++;
   }
   return resultado;
}

////////////////////////////////////////////////////////////////////////
// Name:       Validador::validarHora(std::string horaIngresada)
// Purpose:    Implementation of Validador::validarHora()
// Parameters:
// - horaIngresada
// Return:     bool
////////////////////////////////////////////////////////////////////////

// Valida una hora en formato HH:MM de 24 horas.
bool Validador::validarHora(std::string horaIngresada)
{
   // Horas: [01]\d cubre 00-19 y 2[0-3] cubre 20-23. Minutos: [0-5]\d cubre 00-59.
   // Acepta "07:10" y "23:59".
   // Rechaza "24:00", "07:60", "7:10" (falta el cero a la izquierda) y "ab:cd".
   static const std::regex patron(R"(^([01]\d|2[0-3]):[0-5]\d$)");
   return std::regex_match(horaIngresada, patron);
}

////////////////////////////////////////////////////////////////////////
// Name:       Validador::validarFecha(std::string fecha)
// Purpose:    Implementation of Validador::validarFecha()
// Parameters:
// - fecha
// Return:     bool
////////////////////////////////////////////////////////////////////////

// Valida una fecha en formato AAAA-MM-DD, incluidos los días de cada mes y el año bisiesto.
bool Validador::validarFecha(std::string fecha)
{
   // Paso 1 - Formato: 4 dígitos, guion, 2 dígitos, guion, 2 dígitos.
   // Acepta "2026-11-10". Rechaza "03-11-2026" (orden invertido), "2026/11/03",
   // "2026-1-3" (sin ceros a la izquierda) y el texto vacío.
   static const std::regex formato(R"(^\d{4}-\d{2}-\d{2}$)");
   if (!std::regex_match(fecha, formato))
   {
      return false;
   }

   // Paso 2 - Mes entre 01 y 12: 0[1-9] cubre 01-09 y 1[0-2] cubre 10-12.
   // Rechaza "00" y "13" en adelante.
   static const std::regex mes(R"(^\d{4}-(0[1-9]|1[0-2])-\d{2}$)");
   if (!std::regex_match(fecha, mes))
   {
      return false;
   }

   // Paso 3 - Día entre 01 y el máximo del mes. Tres alternativas según el mes:
   //  - meses de 31 días (01, 03, 05, 07, 08, 10, 12): días 01-31
   //  - meses de 30 días (04, 06, 09, 11): días 01-30
   //  - febrero (02): días 01-29 (si el 29 es válido se decide en el paso 4)
   // Rechaza el día 00, "2026-04-31", "2026-02-30" y "2026-01-32".
   static const std::regex diaDelMes(
      R"(^\d{4}-(?:)"
      R"((?:0[13578]|1[02])-(?:0[1-9]|[12]\d|3[01]))"
      R"(|(?:0[469]|11)-(?:0[1-9]|[12]\d|30))"
      R"(|02-(?:0[1-9]|1\d|2\d))"
      R"()$)");
   if (!std::regex_match(fecha, diaDelMes))
   {
      return false;
   }

   // Paso 4 - Año bisiesto. Solo importa si la fecha es un 29 de febrero:
   // cualquier otra fecha que llegó hasta aquí ya es válida.
   static const std::regex veintinueveFebrero(R"(^\d{4}-02-29$)");
   if (!std::regex_match(fecha, veintinueveFebrero))
   {
      return true;
   }

   // Una regex no puede calcular divisibilidad, por eso este paso es aritmético.
   // El paso 1 garantizó que los 4 primeros caracteres son dígitos, así que stoi no falla.
   int anio = std::stoi(fecha.substr(0, 4));

   // Un año es bisiesto si es múltiplo de 4, salvo los múltiplos de 100 que no lo sean de 400
   // (2024 sí, 2026 no, 2100 no, 2000 sí)
   bool bisiesto = (anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0);

   // El 29 de febrero solo existe en los años bisiestos
   return bisiesto;
}

////////////////////////////////////////////////////////////////////////
// Name:       Validador::validarAula(std::string aula)
// Purpose:    Implementation of Validador::validarAula()
// Parameters:
// - aula
// Return:     bool
////////////////////////////////////////////////////////////////////////

// Valida el nombre de un aula.
bool Validador::validarAula(std::string aula)
{
   // Formato fijo (paso 42): una letra mayúscula, un guion y exactamente 3 dígitos.
   // Acepta "A-101", "B-201", "Z-000".
   // Rechaza minúsculas ("a-101": quien llama la pasa antes a mayúsculas con enMayusculas), vacío, sin guion
   // ("A101"), más o menos dígitos ("A-10", "A-1010"), dos letras ("AB-101"), espacios y símbolos.
   static const std::regex patron(R"(^[A-Z]-\d{3}$)");
   return std::regex_match(aula, patron);
}

// Agregado en la decisión 37 (antes en SistemaAsistencia; movido a Validador antes del paso 40).
// Recorre la copia del aula y pasa cada minúscula a mayúscula.
std::string Validador::enMayusculas(std::string aula)
{
   for (std::string::size_type i = 0; i < aula.length(); i++)
   {
      // En ASCII las minúsculas están 32 posiciones después de las mayúsculas;
      // números y guiones no se tocan
      if (aula[i] >= 'a' && aula[i] <= 'z')
      {
         aula[i] = aula[i] - ('a' - 'A');
      }
   }
   return aula;   // se modificó la copia recibida por valor, no el aula original
}

// Agregado en el hito 20 (decisión 59).
// Valida el NRC de una clase.
bool Validador::validarNRC(std::string nrc)
{
   // Exactamente 5 dígitos, de principio (^) a fin ($).
   // Acepta "12345" y "01234" (el NRC es un código, así que el cero inicial vale).
   // Rechaza "1234" y "123456" (otra cantidad), "12a45" (letras), " 12345" (espacios) y el texto vacío.
   static const std::regex patron(R"(^\d{5}$)");
   return std::regex_match(nrc, patron);
}

////////////////////////////////////////////////////////////////////////
// Name:       Validador::validarOpcionMenu(std::string opcion)
// Purpose:    Implementation of Validador::validarOpcionMenu()
// Parameters:
// - opcion
// Return:     bool
////////////////////////////////////////////////////////////////////////

// Valida que la opción escrita en un menú sea un número.
bool Validador::validarOpcionMenu(std::string opcion)
{
   // Dos alternativas, sin signo ni espacios:
   //  - "0" exactamente (la opción de volver o salir)
   //  - [1-9][0-9]?: un número de 1 o 2 dígitos cuyo primer dígito no es cero
   // Así cada opción tiene una sola forma de escribirse: "1" sí, pero "01", "001" y "00" no
   // (antes "01" se aceptaba como "1" y "001" no, lo que era incoherente).
   // El límite de dos dígitos evita textos enormes que desbordarían al convertirlos a int.
   // Acepta "0", "1", "7", "10", "99".
   // Rechaza "01", "00", "001" (ceros a la izquierda), "100" (3 dígitos), "a", "", "-1", " 1" y "1 ".
   static const std::regex patron(R"(^(0|[1-9][0-9]?)$)");
   return std::regex_match(opcion, patron);
}

// Agregado en la ampliación (decisión 51).
// Valida la respuesta a una pregunta de sí o no.
bool Validador::validarSiNo(std::string respuesta)
{
   // Exactamente una letra de las cuatro de la lista.
   // Acepta "s", "S", "n", "N". Rechaza "", "si", "no", "x", " s" y "1".
   static const std::regex patron("^[sSnN]$");
   return std::regex_match(respuesta, patron);
}

////////////////////////////////////////////////////////////////////////
// Name:       Validador::esFinDeSemana(std::string fecha)
// Purpose:    Implementation of Validador::esFinDeSemana()
// Parameters:
// - fecha
// Return:     bool
////////////////////////////////////////////////////////////////////////

// Indica si una fecha válida cae en sábado o domingo.
// El día de la semana se calcula con aritmética (algoritmo de Sakamoto) porque una regex
// no puede hacerlo, y no se usa <ctime> porque mktime falla en Windows con fechas anteriores a 1970.
bool Validador::esFinDeSemana(std::string fecha)
{
   // Paso 1 - La fecha debe existir en el calendario; una fecha inválida no es fin de semana
   if (!validarFecha(fecha))
   {
      return false;
   }

   // Paso 2 - Separar año, mes y día. validarFecha garantizó el formato AAAA-MM-DD,
   // así que las posiciones son fijas y stoi no falla
   int anio = std::stoi(fecha.substr(0, 4));   // caracteres 0-3: año
   int mes = std::stoi(fecha.substr(5, 2));    // caracteres 5-6: mes (1 a 12)
   int dia = std::stoi(fecha.substr(8, 2));    // caracteres 8-9: día del mes

   // Paso 3 - Tabla de desplazamiento de cada mes (arreglo simple de C++, no std::array).
   // Cada valor corrige cuántos días de la semana se "corre" el primer día de ese mes
   int tabla[12] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};

   // Paso 4 - Enero y febrero se cuentan como parte del año anterior,
   // así el día bisiesto (29 de febrero) queda al final del año y no altera los meses siguientes
   if (mes < 3)
   {
      anio = anio - 1;
   }

   // Paso 5 - Fórmula de Sakamoto:
   //  - anio: cada año común corre el día de la semana en 1
   //  - anio / 4 - anio / 100 + anio / 400: un día extra por cada año bisiesto transcurrido
   //  - *(tabla + mes - 1): desplazamiento del mes. Se accede con aritmética de punteros:
   //    "tabla" apunta a la primera casilla y se avanza mes - 1 casillas (el arreglo empieza en 0)
   //  - dia: el día dentro del mes
   // El resto de dividir entre 7 da el día de la semana: 0 = domingo, 1 = lunes, ... , 6 = sábado
   int diaSemana = (anio + anio / 4 - anio / 100 + anio / 400 + *(tabla + mes - 1) + dia) % 7;

   // Paso 6 - Fin de semana: domingo (0) o sábado (6)
   return diaSemana == 0 || diaSemana == 6;
}

////////////////////////////////////////////////////////////////////////
// Name:       Validador::validarLineaRegistro(std::string linea)
// Purpose:    Implementation of Validador::validarLineaRegistro()
// Parameters:
// - linea
// Return:     bool
////////////////////////////////////////////////////////////////////////

// Valida una línea de registros.txt en el formato nuevo (decisión 56) o en el anterior (decisión 42). Primero la regex revisa la forma de la línea
// y separa cada valor en un grupo; después cada valor pasa por su propio validador, para que una
// línea editada a mano con una cédula o una fecha falsa también se rechace.
bool Validador::validarLineaRegistro(std::string linea)
{
   // Las cuatro formas empiezan igual: un número de 4 a 6 dígitos, " | ", el tipo y
   // espacios de relleno (los tipos se alinean a 8 letras), y otra vez " | ".
   // El máximo de 6 dígitos (999999) garantiza que el número quepa en un int: sin él, un número
   // enorme escrito a mano (99999999999) haría fallar a std::stoi y cerraría el programa al iniciar.
   // Después vienen los campos de cada tipo, siempre en el mismo orden y con "nombre=valor".

   // PROFESOR: cédula de 10 dígitos, nombre y apellido (cualquier texto sin "|", se revisa después).
   // Acepta "0001 | PROFESOR | cedula=1710034065 | nombre=Juan | apellido=Pérez".
   static const std::regex profesor(
      R"(^\d{4,6} \| PROFESOR *\| cedula=(\d{10}) \| nombre=([^|]+) \| apellido=([^|]+)$)");

   // FRANJA: cédula, hora de inicio de uno de los 7 bloques (07:00 ... 19:00) y aula.
   // Acepta "0002 | FRANJA   | cedula=1710034065 | inicio=07:00 | aula=A-101".
   // Rechaza "inicio=08:00" (no es un bloque) o "inicio=07:30".
   static const std::regex franja(
      R"(^\d{4,6} \| FRANJA *\| cedula=(\d{10}) \| inicio=(07|09|11|13|15|17|19):00 \| aula=([^|\s]+)$)");

   // ENTRADA y SALIDA: cédula, fecha y hora (las dos se revisan después con sus validadores).
   // Acepta "0003 | ENTRADA  | cedula=1710034065 | fecha=2026-11-10 | hora=07:04".
   static const std::regex asistencia(
      R"(^\d{4,6} \| (?:ENTRADA|SALIDA) *\| cedula=(\d{10}) \| fecha=([^|\s]+) \| hora=([^|\s]+)$)");

   // --- Formato nuevo (decisión 56): tipos con nombres legibles y "cédula=" con tilde ---
   // En ASIGNAR CLASE, MARCAR ENTRADA y MARCAR SALIDA, después de la cédula puede venir el nombre del profesor
   // entre paréntesis: " (Danny Sivinta)". Es solo para leer: se acepta cualquier texto sin "|" ni paréntesis
   // y no se usa al cargar. El grupo (?: ...)? lo hace opcional sin crear un grupo de captura.

   // NUEVO PROFESOR: igual que PROFESOR. Acepta
   // "0001 | NUEVO PROFESOR | cédula=1728771138 | nombre=Danny | apellido=Sivinta".
   static const std::regex nuevoProfesor(
      R"(^\d{4,6} \| NUEVO PROFESOR *\| cédula=(\d{10}) \| nombre=([^|]+) \| apellido=([^|]+)$)");

   // ASIGNAR CLASE: cédula, horario "inicio-fin" de uno de los 7 bloques, aula y, al final, el NRC
   // opcional de 5 dígitos (decisión 59). Acepta
   // "0002 | ASIGNAR CLASE  | cédula=1728771138 (Danny Sivinta) | horario=07:00-09:00 | aula=A-101 | nrc=12345"
   // y la misma línea sin "| nrc=..." (las líneas guardadas antes del NRC se cargan con NRC vacío).
   // Rechaza "horario=08:00-10:00" (no es un bloque) y "nrc=1234" (no son 5 dígitos).
   // Que el fin sea el inicio + 2 se revisa después.
   static const std::regex asignarClase(
      R"(^\d{4,6} \| ASIGNAR CLASE *\| cédula=(\d{10})(?: \([^|()]+\))? \| )"
      R"(horario=(07|09|11|13|15|17|19):00-(\d{2}):00 \| aula=([^|\s]+)(?: \| nrc=\d{5})?$)");

   // MARCAR ENTRADA y MARCAR SALIDA: cédula, fecha y hora. Acepta
   // "0003 | MARCAR ENTRADA | cédula=1728771138 (Danny Sivinta) | fecha=2026-12-18 | hora=07:01".
   static const std::regex marcar(
      R"(^\d{4,6} \| MARCAR (?:ENTRADA|SALIDA) *\| cédula=(\d{10})(?: \([^|()]+\))? \| )"
      R"(fecha=([^|\s]+) \| hora=([^|\s]+)$)");

   std::smatch grupos;   // los valores que la regex separó: grupos[1], grupos[2], grupos[3]

   // Formato nuevo: los mismos validadores que el anterior
   if (std::regex_match(linea, grupos, nuevoProfesor))
   {
      return validarCedula(grupos[1].str()) && validarNombre(grupos[2].str())
          && validarNombre(grupos[3].str());
   }
   if (std::regex_match(linea, grupos, asignarClase))
   {
      // La franja dura exactamente 2 horas: "07:00-09:00" sí, "07:00-11:00" no (aritmética, no regex)
      int inicio = std::stoi(grupos[2].str());
      int fin = std::stoi(grupos[3].str());
      return validarCedula(grupos[1].str()) && fin == inicio + 2 && validarAula(enMayusculas(grupos[4].str()));
   }
   if (std::regex_match(linea, grupos, marcar))
   {
      return validarCedula(grupos[1].str()) && validarFecha(grupos[2].str())
          && validarHora(grupos[3].str());
   }

   // --- Formato anterior (decisión 42): se sigue cargando, pero ya no se escribe ---

   // Línea de profesor: la cédula debe ser real y el nombre y apellido, nombres válidos
   if (std::regex_match(linea, grupos, profesor))
   {
      return validarCedula(grupos[1].str()) && validarNombre(grupos[2].str())
          && validarNombre(grupos[3].str());
   }
   // Línea de franja: la hora ya la limitó la regex; faltan la cédula y el aula
   if (std::regex_match(linea, grupos, franja))
   {
      return validarCedula(grupos[1].str()) && validarAula(enMayusculas(grupos[3].str()));
   }
   // Línea de entrada o salida: cédula real, fecha existente y hora válida
   if (std::regex_match(linea, grupos, asistencia))
   {
      return validarCedula(grupos[1].str()) && validarFecha(grupos[2].str())
          && validarHora(grupos[3].str());
   }
   // No coincide con ninguna forma: tipo desconocido, campos faltantes o en otro orden, o vacía
   return false;
}
