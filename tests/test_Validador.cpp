// Archivo: test_Validador.cpp
// Pruebas de unidad de la clase Validador: casos válidos, inválidos, límite y vacíos
// de cada uno de sus seis métodos.

#include "doctest.h"
#include "Validador.h"

// ---------------------------------------------------------------------
// validarCedula
// ---------------------------------------------------------------------

// Verifica dos cédulas reales de distintas provincias (Pichincha y Guayas):
// pasan las tres regex y el dígito verificador calculado coincide con el décimo.
TEST_CASE("Validador_validarCedula_validas")
{
   CHECK(Validador::validarCedula("1710034065") == true);
   CHECK(Validador::validarCedula("0926687856") == true);
}

// Verifica que se rechace una cédula con formato correcto pero verificador incorrecto:
// para 171003406 el verificador es 5, no 6.
TEST_CASE("Validador_validarCedula_verificadorIncorrecto")
{
   CHECK(Validador::validarCedula("1710034066") == false);
}

// Verifica que se rechacen las provincias inexistentes 25 y 00.
TEST_CASE("Validador_validarCedula_provinciaInvalida")
{
   CHECK(Validador::validarCedula("2510034065") == false);
   CHECK(Validador::validarCedula("0000000000") == false);
}

// Verifica los límites del rango de provincias: 01, 24 y 30 son válidas.
// Las cédulas se construyeron con el verificador correcto para que solo influya la provincia.
TEST_CASE("Validador_validarCedula_provinciaLimites")
{
   CHECK(Validador::validarCedula("0100000009") == true);    // provincia 01: suma 1 -> verificador 9
   CHECK(Validador::validarCedula("2400000002") == true);    // provincia 24: suma 8 -> verificador 2
   CHECK(Validador::validarCedula("3000000004") == true);    // provincia 30 (exterior): suma 6 -> verificador 4
}

// Verifica que se rechace un tercer dígito mayor que 5 (no es persona natural).
TEST_CASE("Validador_validarCedula_tercerDigitoInvalido")
{
   CHECK(Validador::validarCedula("1770034065") == false);
}

// Verifica que se rechacen cédulas con 9 dígitos o con letras: no cumplen ^\d{10}$.
TEST_CASE("Validador_validarCedula_formatoInvalido")
{
   CHECK(Validador::validarCedula("171003406") == false);
   CHECK(Validador::validarCedula("17100340A5") == false);
   CHECK(Validador::validarCedula("17100340655") == false);   // 11 dígitos
   CHECK(Validador::validarCedula(" 1710034065") == false);   // espacio al inicio
}

// Verifica que la cédula vacía se rechace.
TEST_CASE("Validador_validarCedula_vacia")
{
   CHECK(Validador::validarCedula("") == false);
}

// ---------------------------------------------------------------------
// validarNombre
// ---------------------------------------------------------------------

// Verifica nombres válidos: una palabra, dos palabras con tilde, y con ñ.
TEST_CASE("Validador_validarNombre_validos")
{
   CHECK(Validador::validarNombre("Juan") == true);
   CHECK(Validador::validarNombre("María José") == true);
   CHECK(Validador::validarNombre("Ñañez") == true);
   CHECK(Validador::validarNombre("Güiracocha") == true);
}

// Verifica que se rechacen nombres con dígitos o símbolos.
TEST_CASE("Validador_validarNombre_invalidos")
{
   CHECK(Validador::validarNombre("Juan3") == false);
   CHECK(Validador::validarNombre("Juan!") == false);
   CHECK(Validador::validarNombre("Juan_Pérez") == false);
}

// Verifica que los espacios mal ubicados se rechacen: al inicio, al final o dobles.
TEST_CASE("Validador_validarNombre_espaciosMalUbicados")
{
   CHECK(Validador::validarNombre(" Juan") == false);
   CHECK(Validador::validarNombre("Juan ") == false);
   CHECK(Validador::validarNombre("María  José") == false);
}

// Verifica que el texto vacío y el texto de solo espacios se rechacen.
TEST_CASE("Validador_validarNombre_vacio")
{
   CHECK(Validador::validarNombre("") == false);
   CHECK(Validador::validarNombre("  ") == false);
}

// ---------------------------------------------------------------------
// Nombres que parecen reales (paso 43, decisión 65): motivoNombre y normalizarNombre
// ---------------------------------------------------------------------

// Verifica que pasen nombres y apellidos reales, incluidos los casos límite de cada regla: "Ana" y "De" (pocas
// letras), "Schmidt" (4 consonantes seguidas: s, c, h, m), "Llosa" y "Aarón" (solo 2 letras iguales seguidas),
// "Lulú" ("lu" y "lú" no son el mismo grupo), "Gualotuña" y "Ñañez" (ñ), y compuestos con espacio.
TEST_CASE("Validador_validarNombre_realesPasan")
{
   CHECK(Validador::validarNombre("Danny") == true);
   CHECK(Validador::validarNombre("María José") == true);
   CHECK(Validador::validarNombre("Gualotuña") == true);
   CHECK(Validador::validarNombre("Schmidt") == true);
   CHECK(Validador::validarNombre("Ana") == true);
   CHECK(Validador::validarNombre("Lulú") == true);
   CHECK(Validador::validarNombre("Ñañez") == true);
   CHECK(Validador::validarNombre("De la Cruz") == true);
   CHECK(Validador::validarNombre("Llosa") == true);
   CHECK(Validador::validarNombre("Aarón") == true);
   CHECK(Validador::motivoNombre("Danny") == "");   // válido: no hay motivo
}

// Regla 1: cada palabra con 2 a 20 letras. Una letra sola se rechaza; 20 letras es el límite que pasa y 21 no.
TEST_CASE("Validador_motivoNombre_largo")
{
   CHECK(Validador::motivoNombre("J") == "«J» tiene menos de 2 letras");
   CHECK(Validador::motivoNombre("Juan J") == "«J» tiene menos de 2 letras");   // la palabra que falla
   CHECK(Validador::motivoNombre("Abcdefghijabcdefghij") == "");                  // 20 letras
   CHECK(Validador::motivoNombre("Abcdefghijabcdefghijk") == "«Abcdefghijabcdefghijk» tiene más de 20 letras");
}

// Regla 2: al menos una vocal; cuentan las vocales con tilde y la ü.
TEST_CASE("Validador_motivoNombre_sinVocales")
{
   CHECK(Validador::motivoNombre("Xyz") == "«Xyz» no tiene vocales");
   CHECK(Validador::motivoNombre("María Brt") == "«Brt» no tiene vocales");
   CHECK(Validador::motivoNombre("Bú") == "");   // la ú es vocal
   CHECK(Validador::motivoNombre("Güb") == "");  // la ü también
}

// Regla 3: ninguna letra 3 veces seguidas, sin distinguir mayúsculas y también con letras de 2 bytes (ñ).
TEST_CASE("Validador_motivoNombre_letraRepetida")
{
   CHECK(Validador::motivoNombre("Juuuan") == "«Juuuan» tiene una letra repetida 3 veces seguidas");
   CHECK(Validador::motivoNombre("Aaarón") == "«Aaarón» tiene una letra repetida 3 veces seguidas");   // A y a
   CHECK(Validador::motivoNombre("Ññña") == "«Ññña» tiene una letra repetida 3 veces seguidas");
}

// Regla 4: no más de 4 consonantes seguidas (Schmidt, con 4, pasa en la prueba de reales).
TEST_CASE("Validador_motivoNombre_consonantes")
{
   CHECK(Validador::motivoNombre("Kstrnaj") == "«Kstrnaj» tiene más de 4 consonantes seguidas");
   CHECK(Validador::motivoNombre("Abcdfga") == "«Abcdfga» tiene más de 4 consonantes seguidas");
}

// Regla 5: ningún grupo de 1 a 3 letras repetido 3 veces seguidas. "Dwdwdw" también se rechaza, pero antes, por
// la regla 2 (no tiene vocales): las reglas se revisan en orden y se informa la primera que falla.
TEST_CASE("Validador_motivoNombre_grupoRepetido")
{
   CHECK(Validador::motivoNombre("Dwdwdw") == "«Dwdwdw» no tiene vocales");
   CHECK(Validador::motivoNombre("Bebebe") == "«Bebebe» repite un grupo de letras 3 veces seguidas");
   CHECK(Validador::motivoNombre("Sasasa") == "«Sasasa» repite un grupo de letras 3 veces seguidas");
   CHECK(Validador::motivoNombre("Lanlanlan") == "«Lanlanlan» repite un grupo de letras 3 veces seguidas");
   CHECK(Validador::motivoNombre("Sasa") == "");   // solo 2 veces: se acepta
}

// Verifica los motivos de formato: vacío, y números o espacios mal puestos (la regex de siempre).
TEST_CASE("Validador_motivoNombre_formato")
{
   CHECK(Validador::motivoNombre("") == "está vacío");
   CHECK(Validador::motivoNombre("Juan3") == "use solo letras, separando las palabras con un espacio");
   CHECK(Validador::motivoNombre("María  José") == "use solo letras, separando las palabras con un espacio");
}

// Verifica normalizarNombre: primera letra de cada palabra en mayúscula y el resto en minúscula, también con
// tildes, ñ y ü; los espacios y un nombre ya normalizado no cambian.
TEST_CASE("Validador_normalizarNombre")
{
   CHECK(Validador::normalizarNombre("danny") == "Danny");
   CHECK(Validador::normalizarNombre("mARÍA josé") == "María José");
   CHECK(Validador::normalizarNombre("ñañez") == "Ñañez");
   CHECK(Validador::normalizarNombre("ÚRSULA") == "Úrsula");
   CHECK(Validador::normalizarNombre("güiracocha") == "Güiracocha");
   CHECK(Validador::normalizarNombre("GÜIRACOCHA") == "Güiracocha");
   CHECK(Validador::normalizarNombre("de la cruz") == "De la Cruz");   // partícula inicial en mayúscula
   CHECK(Validador::normalizarNombre("Ana") == "Ana");
   CHECK(Validador::normalizarNombre("") == "");
}

// Verifica las partículas (paso 44): de, del, la, las y los quedan en minúscula si no son la primera palabra, aunque
// se escriban en mayúscula; al inicio llevan mayúscula. Una palabra que solo empieza como partícula ("Delia",
// "Lasso") no cuenta como partícula.
TEST_CASE("Validador_normalizarNombre_particulas")
{
   CHECK(Validador::normalizarNombre("DE LA CRUZ") == "De la Cruz");
   CHECK(Validador::normalizarNombre("maría de los ángeles") == "María de los Ángeles");
   CHECK(Validador::normalizarNombre("juan DEL castillo") == "Juan del Castillo");
   CHECK(Validador::normalizarNombre("ana de las casas") == "Ana de las Casas");
   CHECK(Validador::normalizarNombre("del pozo") == "Del Pozo");
   CHECK(Validador::normalizarNombre("los") == "Los");
   CHECK(Validador::normalizarNombre("delia lasso") == "Delia Lasso");
}

// Verifica que una línea de registros.txt con un nombre que no parece real se rechace (usa validarNombre).
TEST_CASE("Validador_validarLineaRegistro_nombreNoReal")
{
   CHECK(Validador::validarLineaRegistro(
      "0001 | NUEVO PROFESOR | cédula=1710034065 | nombre=Sasasa | apellido=Pérez") == false);
}

// ---------------------------------------------------------------------
// validarHora
// ---------------------------------------------------------------------

// Verifica horas válidas en formato de 24 horas.
TEST_CASE("Validador_validarHora_validas")
{
   CHECK(Validador::validarHora("07:10") == true);
   CHECK(Validador::validarHora("13:45") == true);
}

// Verifica los límites del día: 00:00 y 23:59 son válidas; 24:00 y 07:60 no.
TEST_CASE("Validador_validarHora_limites")
{
   CHECK(Validador::validarHora("00:00") == true);
   CHECK(Validador::validarHora("23:59") == true);
   CHECK(Validador::validarHora("24:00") == false);
   CHECK(Validador::validarHora("07:60") == false);
}

// Verifica que se rechacen formatos incorrectos: sin cero a la izquierda, letras, sin separador.
TEST_CASE("Validador_validarHora_invalidas")
{
   CHECK(Validador::validarHora("7:10") == false);
   CHECK(Validador::validarHora("ab:cd") == false);
   CHECK(Validador::validarHora("0710") == false);
   CHECK(Validador::validarHora("07:10 ") == false);
}

// Verifica que la hora vacía se rechace.
TEST_CASE("Validador_validarHora_vacia")
{
   CHECK(Validador::validarHora("") == false);
}

// ---------------------------------------------------------------------
// validarFecha
// ---------------------------------------------------------------------

// Verifica fechas válidas en formato AAAA-MM-DD.
TEST_CASE("Validador_validarFecha_valida")
{
   CHECK(Validador::validarFecha("2026-11-10") == true);
   CHECK(Validador::validarFecha("2026-01-01") == true);
}

// Verifica el último día de cada tipo de mes: 31 en enero y diciembre, 30 en abril
// y 28 en febrero de un año no bisiesto.
TEST_CASE("Validador_validarFecha_limitesDelMes")
{
   CHECK(Validador::validarFecha("2026-01-31") == true);
   CHECK(Validador::validarFecha("2026-12-31") == true);
   CHECK(Validador::validarFecha("2026-04-30") == true);
   CHECK(Validador::validarFecha("2026-02-28") == true);
}

// Verifica que se rechacen días que no existen en ese mes y meses o días fuera de rango.
TEST_CASE("Validador_validarFecha_fueraDeRango")
{
   CHECK(Validador::validarFecha("2026-13-01") == false);   // mes 13
   CHECK(Validador::validarFecha("2026-00-10") == false);   // mes 00
   CHECK(Validador::validarFecha("2026-05-00") == false);   // día 00
   CHECK(Validador::validarFecha("2026-04-31") == false);   // abril tiene 30 días
   CHECK(Validador::validarFecha("2026-02-30") == false);   // febrero nunca llega a 30
   CHECK(Validador::validarFecha("2026-01-32") == false);   // ningún mes tiene 32
}

// Verifica que el 29 de febrero se acepte en años bisiestos:
// 2024 es múltiplo de 4 (y no de 100); 2000 es múltiplo de 400.
TEST_CASE("Validador_validarFecha_bisiestoValido")
{
   CHECK(Validador::validarFecha("2024-02-29") == true);
   CHECK(Validador::validarFecha("2000-02-29") == true);
}

// Verifica que el 29 de febrero se rechace en años no bisiestos:
// 2026 no es múltiplo de 4; 2100 es múltiplo de 100 pero no de 400.
TEST_CASE("Validador_validarFecha_bisiestoInvalido")
{
   CHECK(Validador::validarFecha("2026-02-29") == false);
   CHECK(Validador::validarFecha("2100-02-29") == false);
}

// Verifica que se rechacen formatos distintos de AAAA-MM-DD.
TEST_CASE("Validador_validarFecha_formatoInvalido")
{
   CHECK(Validador::validarFecha("03-11-2026") == false);
   CHECK(Validador::validarFecha("2026/11/03") == false);
   CHECK(Validador::validarFecha("2026-1-3") == false);
}

// Verifica que la fecha vacía se rechace.
TEST_CASE("Validador_validarFecha_vacia")
{
   CHECK(Validador::validarFecha("") == false);
}

// ---------------------------------------------------------------------
// validarAula
// ---------------------------------------------------------------------

// Verifica aulas válidas con el formato fijo del paso 42: una letra mayúscula, un guion y 3 dígitos,
// incluidos los límites de la letra (A y Z) y de los dígitos (000 y 999).
TEST_CASE("Validador_validarAula_validas")
{
   CHECK(Validador::validarAula("A-101") == true);
   CHECK(Validador::validarAula("B-201") == true);
   CHECK(Validador::validarAula("Z-999") == true);
   CHECK(Validador::validarAula("A-000") == true);
}

// Verifica que el NRC acepte exactamente 5 dígitos, incluido uno que empieza en cero (decisión 59).
TEST_CASE("Validador_validarNRC_validos")
{
   CHECK(Validador::validarNRC("12345") == true);
   CHECK(Validador::validarNRC("01234") == true);
   CHECK(Validador::validarNRC("99999") == true);
}

// Verifica que se rechacen 4 y 6 dígitos (límites), letras, espacios y el texto vacío.
TEST_CASE("Validador_validarNRC_invalidos")
{
   CHECK(Validador::validarNRC("1234") == false);
   CHECK(Validador::validarNRC("123456") == false);
   CHECK(Validador::validarNRC("12a45") == false);
   CHECK(Validador::validarNRC(" 12345") == false);
   CHECK(Validador::validarNRC("12345 ") == false);
   CHECK(Validador::validarNRC("") == false);
}

// Verifica la regla del paso 38b: en el menú el NRC es obligatorio. El menú repite la petición mientras
// validarNRC devuelva false, así que el texto vacío (Enter sin escribir) y los espacios no pasan.
// Las franjas sin NRC solo llegan desde líneas antiguas de registros.txt, que no usan esta validación
// (ver ArchivoRegistros_cargar_lineasSinNrc). El bucle del menú se prueba a mano (sección 10).
TEST_CASE("Validador_validarNRC_obligatorioEnElMenu")
{
   CHECK(Validador::validarNRC("") == false);
   CHECK(Validador::validarNRC(" ") == false);
   CHECK(Validador::validarNRC("     ") == false);   // cinco espacios no son cinco dígitos
}

// Verifica que se rechacen aulas con espacios, símbolos o guiones mal ubicados.
TEST_CASE("Validador_validarAula_invalidas")
{
   CHECK(Validador::validarAula("A 101!") == false);
   CHECK(Validador::validarAula("A 101") == false);
   CHECK(Validador::validarAula("-A101") == false);
   CHECK(Validador::validarAula("A101-") == false);
   CHECK(Validador::validarAula("A--101") == false);
}

// Verifica que se rechace todo lo que no sea exactamente letra, guion y 3 dígitos (paso 42): el formato
// anterior ("Lab3", "B2-LAB-1"), sin guion, con 2 o 4 dígitos, dos letras, solo dígitos, la ñ y la
// minúscula (quien llama la pasa a mayúsculas antes de validar).
TEST_CASE("Validador_validarAula_formatoFijo")
{
   CHECK(Validador::validarAula("Lab3") == false);
   CHECK(Validador::validarAula("B2-LAB-1") == false);
   CHECK(Validador::validarAula("A101") == false);
   CHECK(Validador::validarAula("A-10") == false);
   CHECK(Validador::validarAula("A-1010") == false);
   CHECK(Validador::validarAula("AB-101") == false);
   CHECK(Validador::validarAula("1-101") == false);
   CHECK(Validador::validarAula("Ñ-101") == false);
   CHECK(Validador::validarAula("a-101") == false);
   CHECK(Validador::validarAula(Validador::enMayusculas("a-101")) == true);
}

// Verifica que el aula vacía se rechace.
TEST_CASE("Validador_validarAula_vacia")
{
   CHECK(Validador::validarAula("") == false);
}

// ---------------------------------------------------------------------
// validarOpcionMenu
// ---------------------------------------------------------------------

// Verifica opciones válidas de uno y dos dígitos: el 0 solo, los límites de un dígito (1 y 7,
// la última franja) y los límites de dos dígitos (10 y 99), ninguna con cero a la izquierda.
TEST_CASE("Validador_validarOpcionMenu_validas")
{
   CHECK(Validador::validarOpcionMenu("1") == true);
   CHECK(Validador::validarOpcionMenu("0") == true);
   CHECK(Validador::validarOpcionMenu("7") == true);
   CHECK(Validador::validarOpcionMenu("10") == true);
   CHECK(Validador::validarOpcionMenu("12") == true);
   CHECK(Validador::validarOpcionMenu("99") == true);
}

// Verifica que se rechacen letras, signos, espacios antes o después y números de más de dos dígitos
// (100 es el primer número de tres dígitos).
TEST_CASE("Validador_validarOpcionMenu_invalidas")
{
   CHECK(Validador::validarOpcionMenu("a") == false);
   CHECK(Validador::validarOpcionMenu("-1") == false);
   CHECK(Validador::validarOpcionMenu(" 1") == false);
   CHECK(Validador::validarOpcionMenu("1 ") == false);
   CHECK(Validador::validarOpcionMenu("100") == false);
   CHECK(Validador::validarOpcionMenu("123") == false);
}

// Verifica que se rechacen los ceros a la izquierda (decisión 27): cada opción tiene una sola
// forma de escribirse, así "01" no pasa por "1" ni "00" por "0", igual que "001".
TEST_CASE("Validador_validarOpcionMenu_cerosALaIzquierda")
{
   CHECK(Validador::validarOpcionMenu("01") == false);
   CHECK(Validador::validarOpcionMenu("00") == false);
   CHECK(Validador::validarOpcionMenu("001") == false);
}

// Verifica que la opción vacía (solo Enter) se rechace.
TEST_CASE("Validador_validarOpcionMenu_vacia")
{
   CHECK(Validador::validarOpcionMenu("") == false);
}

// ---------------------------------------------------------------------
// esFinDeSemana (decisión 26)
// ---------------------------------------------------------------------

// Verifica que se reconozcan sábados y domingos, incluidos casos especiales del calendario:
// 2026-11-07 es sábado y 2026-11-08 domingo; 2000-01-01 fue sábado (año múltiplo de 400);
// 2100-02-28 es domingo (año de siglo no bisiesto); 1969-07-20 fue domingo (fecha anterior a 1970,
// donde las funciones de <ctime> fallan en Windows).
TEST_CASE("Validador_esFinDeSemana_sabadosYDomingos")
{
   CHECK(Validador::esFinDeSemana("2026-11-07") == true);   // sábado
   CHECK(Validador::esFinDeSemana("2026-11-08") == true);   // domingo
   CHECK(Validador::esFinDeSemana("2000-01-01") == true);   // sábado
   CHECK(Validador::esFinDeSemana("2100-02-28") == true);   // domingo
   CHECK(Validador::esFinDeSemana("1969-07-20") == true);   // domingo
}

// Verifica que los días de lunes a viernes no se consideren fin de semana, incluidos los límites
// alrededor del fin de semana (viernes 2026-11-06 y lunes 2026-11-09) y fechas cercanas al
// 29 de febrero, donde el ajuste de enero y febrero del algoritmo es delicado.
TEST_CASE("Validador_esFinDeSemana_diasHabiles")
{
   CHECK(Validador::esFinDeSemana("2026-11-06") == false);   // viernes
   CHECK(Validador::esFinDeSemana("2026-11-09") == false);   // lunes
   CHECK(Validador::esFinDeSemana("2026-11-05") == false);   // jueves
   CHECK(Validador::esFinDeSemana("2024-02-29") == false);   // jueves, día bisiesto
   CHECK(Validador::esFinDeSemana("2028-02-29") == false);   // martes, día bisiesto
   CHECK(Validador::esFinDeSemana("2100-03-01") == false);   // lunes, tras un febrero de 28 días
}

// Verifica que una fecha inválida devuelva false: un mes inexistente, el orden invertido
// y el texto vacío no pasan validarFecha, así que no pueden ser fin de semana.
TEST_CASE("Validador_esFinDeSemana_fechasInvalidas")
{
   CHECK(Validador::esFinDeSemana("2026-13-01") == false);
   CHECK(Validador::esFinDeSemana("03-11-2026") == false);
   CHECK(Validador::esFinDeSemana("") == false);
}

// Verifica las cuatro formas válidas de línea de registros.txt (decisión 42), con los tipos
// rellenados con espacios como los escribe el menú. Se aceptan porque tienen número, tipo
// conocido, todos sus campos en orden y cada valor pasa su propio validador (tildes incluidas).
TEST_CASE("Validador_validarLineaRegistro_validas")
{
   CHECK(Validador::validarLineaRegistro(
      "0001 | PROFESOR | cedula=1710034065 | nombre=Juan | apellido=Pérez") == true);
   CHECK(Validador::validarLineaRegistro(
      "0002 | PROFESOR | cedula=0926687856 | nombre=María José | apellido=De la Cruz") == true);
   CHECK(Validador::validarLineaRegistro(
      "0003 | FRANJA   | cedula=1710034065 | inicio=07:00 | aula=A-101") == true);
   CHECK(Validador::validarLineaRegistro(
      "0004 | FRANJA   | cedula=1710034065 | inicio=19:00 | aula=C-301") == true);
   CHECK(Validador::validarLineaRegistro(
      "0005 | ENTRADA  | cedula=1710034065 | fecha=2026-11-10 | hora=07:04") == true);
   CHECK(Validador::validarLineaRegistro(
      "0006 | SALIDA   | cedula=1710034065 | fecha=2026-11-10 | hora=09:02") == true);
   // Con más de 9999 líneas el número crece a 5 dígitos y sigue siendo válido
   CHECK(Validador::validarLineaRegistro(
      "10000 | SALIDA   | cedula=1710034065 | fecha=2026-11-10 | hora=09:02") == true);
}

// Verifica que se rechacen líneas con la forma rota: sin número, número corto, tipo desconocido,
// campo faltante, campos en otro orden o sin los separadores. Ninguna coincide con las regex.
TEST_CASE("Validador_validarLineaRegistro_formatoRoto")
{
   CHECK(Validador::validarLineaRegistro(
      "PROFESOR | cedula=1710034065 | nombre=Juan | apellido=Pérez") == false);     // sin número
   CHECK(Validador::validarLineaRegistro(
      "01 | PROFESOR | cedula=1710034065 | nombre=Juan | apellido=Pérez") == false); // número de 2 dígitos
   CHECK(Validador::validarLineaRegistro(
      "0001 | ALUMNO   | cedula=1710034065 | nombre=Juan | apellido=Pérez") == false); // tipo desconocido
   CHECK(Validador::validarLineaRegistro(
      "0001 | PROFESOR | cedula=1710034065 | nombre=Juan") == false);                // falta el apellido
   CHECK(Validador::validarLineaRegistro(
      "0001 | FRANJA   | cedula=1710034065 | aula=A-101 | inicio=07:00") == false);  // campos en otro orden
   CHECK(Validador::validarLineaRegistro(
      "0001 PROFESOR cedula=1710034065 nombre=Juan apellido=Pérez") == false);      // sin separadores
   CHECK(Validador::validarLineaRegistro(
      "0001 | ENTRADA  | cedula=1710034065 | fecha=2026-11-10 | hora=07:04 | extra=1") == false); // campo de más
}

// Verifica el límite del número de línea: hasta 6 dígitos se acepta y con 7 o más se rechaza.
// 99999999999 no cabe en un int: si pasara la regex, std::stoi fallaría al cargar registros.txt.
// Se prueba en las tres formas porque cada una tiene su propia regex.
TEST_CASE("Validador_validarLineaRegistro_numeroLimite")
{
   CHECK(Validador::validarLineaRegistro(
      "999999 | PROFESOR | cedula=1710034065 | nombre=Juan | apellido=Pérez") == true);      // máximo
   CHECK(Validador::validarLineaRegistro(
      "1000000 | PROFESOR | cedula=1710034065 | nombre=Juan | apellido=Pérez") == false);    // 7 dígitos
   CHECK(Validador::validarLineaRegistro(
      "99999999999 | PROFESOR | cedula=1710034065 | nombre=Juan | apellido=Pérez") == false);
   CHECK(Validador::validarLineaRegistro(
      "99999999999 | FRANJA   | cedula=1710034065 | inicio=07:00 | aula=A-101") == false);
   CHECK(Validador::validarLineaRegistro(
      "99999999999 | ENTRADA  | cedula=1710034065 | fecha=2026-11-10 | hora=07:04") == false);
}

// Verifica que se rechacen líneas con la forma correcta pero un dato inválido: así una línea
// editada a mano con una cédula falsa, una fecha inexistente o una franja que no existe no se carga.
TEST_CASE("Validador_validarLineaRegistro_datosInvalidos")
{
   CHECK(Validador::validarLineaRegistro(
      "0001 | PROFESOR | cedula=1710034066 | nombre=Juan | apellido=Pérez") == false);  // verificador incorrecto
   CHECK(Validador::validarLineaRegistro(
      "0001 | PROFESOR | cedula=1710034065 | nombre=Juan3 | apellido=Pérez") == false); // nombre con número
   CHECK(Validador::validarLineaRegistro(
      "0001 | PROFESOR | cedula=1710034065 | nombre=Juan  | apellido=Pérez") == false); // espacio de más
   CHECK(Validador::validarLineaRegistro(
      "0002 | FRANJA   | cedula=1710034065 | inicio=08:00 | aula=A-101") == false);    // no es un bloque
   CHECK(Validador::validarLineaRegistro(
      "0002 | FRANJA   | cedula=1710034065 | inicio=07:00 | aula=A 101") == false);    // aula con espacio
   CHECK(Validador::validarLineaRegistro(
      "0003 | ENTRADA  | cedula=1710034065 | fecha=2026-02-30 | hora=07:04") == false); // fecha inexistente
   CHECK(Validador::validarLineaRegistro(
      "0003 | SALIDA   | cedula=1710034065 | fecha=2026-11-10 | hora=24:00") == false); // hora fuera de rango
}

// Verifica los textos vacíos y los comentarios: no son operaciones, así que no son líneas válidas
// (el menú salta los comentarios antes de validar).
TEST_CASE("Validador_validarLineaRegistro_vaciaYComentario")
{
   CHECK(Validador::validarLineaRegistro("") == false);
   CHECK(Validador::validarLineaRegistro("   ") == false);
   CHECK(Validador::validarLineaRegistro("# Registros del sistema de asistencia docente") == false);
}

// ---------------------------------------------------------------------
// validarSiNo (decisión 51)
// ---------------------------------------------------------------------

// Verifica que se acepte una sola letra s o n, en minúscula o mayúscula.
TEST_CASE("Validador_validarSiNo_validas")
{
   CHECK(Validador::validarSiNo("s") == true);
   CHECK(Validador::validarSiNo("S") == true);
   CHECK(Validador::validarSiNo("n") == true);
   CHECK(Validador::validarSiNo("N") == true);
}

// Verifica que se rechacen la respuesta vacía, las palabras completas, otras letras y los espacios.
TEST_CASE("Validador_validarSiNo_invalidas")
{
   CHECK(Validador::validarSiNo("") == false);
   CHECK(Validador::validarSiNo("si") == false);
   CHECK(Validador::validarSiNo("no") == false);
   CHECK(Validador::validarSiNo("x") == false);
   CHECK(Validador::validarSiNo(" s") == false);
   CHECK(Validador::validarSiNo("1") == false);
}

// ---------------------------------------------------------------------
// registros.txt con el formato legible (decisión 56)
// ---------------------------------------------------------------------

// Verifica las cuatro formas del formato nuevo, con y sin el nombre entre paréntesis (es solo para leer),
// y la última franja (19:00-21:00). Se aceptan porque cada dato pasa su validador.
TEST_CASE("Validador_validarLineaRegistro_formatoNuevoValidas")
{
   CHECK(Validador::validarLineaRegistro(
      "0001 | NUEVO PROFESOR | cédula=1710034065 | nombre=Juan | apellido=Pérez") == true);
   CHECK(Validador::validarLineaRegistro(
      "0002 | ASIGNAR CLASE  | cédula=1710034065 (Juan Pérez) | horario=07:00-09:00 | aula=A-101") == true);
   CHECK(Validador::validarLineaRegistro(
      "0002 | ASIGNAR CLASE  | cédula=1710034065 | horario=19:00-21:00 | aula=c-301") == true);   // minúscula: se acepta
   CHECK(Validador::validarLineaRegistro(
      "0003 | MARCAR ENTRADA | cédula=1710034065 (Juan Pérez) | fecha=2026-11-10 | hora=07:01") == true);
   CHECK(Validador::validarLineaRegistro(
      "0004 | MARCAR SALIDA  | cédula=1710034065 (María José De la Cruz) | fecha=2026-11-10 | hora=09:02") == true);
   CHECK(Validador::validarLineaRegistro(
      "0004 | MARCAR SALIDA  | cédula=1710034065 | fecha=2026-11-10 | hora=09:02") == true);
}

// Verifica que se rechacen líneas nuevas con un dato o una forma inválida: horario que no dura 2 horas,
// horario que no es un bloque, "cedula" mezclada con un tipo nuevo sin tilde, paréntesis vacíos o sin cerrar,
// cédula falsa y fecha inexistente.
TEST_CASE("Validador_validarLineaRegistro_formatoNuevoInvalidas")
{
   CHECK(Validador::validarLineaRegistro(
      "0002 | ASIGNAR CLASE  | cédula=1710034065 | horario=07:00-11:00 | aula=A-101") == false);  // 4 horas
   CHECK(Validador::validarLineaRegistro(
      "0002 | ASIGNAR CLASE  | cédula=1710034065 | horario=08:00-10:00 | aula=A-101") == false);  // no es un bloque
   CHECK(Validador::validarLineaRegistro(
      "0002 | ASIGNAR CLASE  | cédula=1710034065 | horario=07:00-09:00 | aula=Lab3") == false);   // aula sin formato A-101
   CHECK(Validador::validarLineaRegistro(
      "0002 | FRANJA   | cedula=1710034065 | inicio=07:00 | aula=Lab3") == false);   // también en el formato anterior
   CHECK(Validador::validarLineaRegistro(
      "0001 | NUEVO PROFESOR | cedula=1710034065 | nombre=Juan | apellido=Pérez") == false);      // sin tilde
   CHECK(Validador::validarLineaRegistro(
      "0003 | MARCAR ENTRADA | cédula=1710034065 () | fecha=2026-11-10 | hora=07:01") == false);  // paréntesis vacíos
   CHECK(Validador::validarLineaRegistro(
      "0003 | MARCAR ENTRADA | cédula=1710034065 (Juan | fecha=2026-11-10 | hora=07:01") == false); // sin cerrar
   CHECK(Validador::validarLineaRegistro(
      "0001 | NUEVO PROFESOR | cédula=1710034066 | nombre=Juan | apellido=Pérez") == false);      // verificador
   CHECK(Validador::validarLineaRegistro(
      "0003 | MARCAR SALIDA  | cédula=1710034065 | fecha=2026-02-30 | hora=09:02") == false);     // fecha
   CHECK(Validador::validarLineaRegistro(
      "0003 | MARCAR LLEGADA | cédula=1710034065 | fecha=2026-11-10 | hora=07:01") == false);     // tipo desconocido
}

// Verifica que ASIGNAR CLASE acepte el NRC al final (decisión 59) y siga aceptando la línea sin NRC,
// y que rechace un NRC que no tiene 5 dígitos o que va en otro lugar.
TEST_CASE("Validador_validarLineaRegistro_asignarClaseConNrc")
{
   CHECK(Validador::validarLineaRegistro(
      "0002 | ASIGNAR CLASE  | cédula=1710034065 (Juan Pérez) | horario=07:00-09:00 | aula=A-101 | nrc=12345"));
   CHECK(Validador::validarLineaRegistro(
      "0002 | ASIGNAR CLASE  | cédula=1710034065 | horario=07:00-09:00 | aula=A-101"));
   CHECK_FALSE(Validador::validarLineaRegistro(
      "0002 | ASIGNAR CLASE  | cédula=1710034065 | horario=07:00-09:00 | aula=A-101 | nrc=1234"));
   CHECK_FALSE(Validador::validarLineaRegistro(
      "0002 | ASIGNAR CLASE  | cédula=1710034065 | horario=07:00-09:00 | aula=A-101 | nrc=12a45"));
   CHECK_FALSE(Validador::validarLineaRegistro(
      "0002 | ASIGNAR CLASE  | cédula=1710034065 | horario=07:00-09:00 | aula=A-101 | nrc="));
   CHECK_FALSE(Validador::validarLineaRegistro(
      "0002 | ASIGNAR CLASE  | cédula=1710034065 | nrc=12345 | horario=07:00-09:00 | aula=A-101"));
}

// Verifica enMayusculas: letras de la a a la z en mayúscula; números, guiones y mayúsculas sin cambio; vacío.
TEST_CASE("Validador_enMayusculas_casos")
{
   CHECK(Validador::enMayusculas("a-101") == "A-101");
   CHECK(Validador::enMayusculas("Lab3") == "LAB3");
   CHECK(Validador::enMayusculas("B2-LAB-1") == "B2-LAB-1");
   CHECK(Validador::enMayusculas("az") == "AZ");   // límites del rango de minúsculas
   CHECK(Validador::enMayusculas("") == "");
}
