# Sistema de Asistencia Docente

Proyecto de la Unidad 1, hecho en C++ con programación orientada a objetos, plantillas (templates)
y una lista doblemente enlazada propia. En el segundo parcial se agregaron estructuras de datos
para buscar: árbol binario de búsqueda, trie con ordenamiento radix, búsqueda secuencial y binaria,
tablas hash abierta y cerrada, y un grafo de profesores y aulas. El árbol y el grafo también se pueden
ver en una ventana.

## ¿Qué hace?

Un profesor ingresa su **cédula** y el sistema registra si está **iniciando** o **finalizando** su clase,
según la hora y las franjas horarias que tenga asignadas.

## Franjas horarias

Las franjas son fijas: bloques de 2 horas entre las 07:00 y las 21:00.

| Franja | Horario       | Entrada       | Salida        |
| ------ | ------------- | ------------- | ------------- |
| 1      | 07:00 – 09:00 | 07:00 – 07:10 | 09:00 – 09:10 |
| 2      | 09:00 – 11:00 | 09:00 – 09:10 | 11:00 – 11:10 |
| 3      | 11:00 – 13:00 | 11:00 – 11:10 | 13:00 – 13:10 |
| 4      | 13:00 – 15:00 | 13:00 – 13:10 | 15:00 – 15:10 |
| 5      | 15:00 – 17:00 | 15:00 – 15:10 | 17:00 – 17:10 |
| 6      | 17:00 – 19:00 | 17:00 – 17:10 | 19:00 – 19:10 |
| 7      | 19:00 – 21:00 | 19:00 – 19:10 | 21:00 – 21:10 |

## Reglas

- La entrada se registra desde la hora de inicio hasta 10 minutos después.
- La salida se registra desde la hora final hasta 10 minutos después.
- Fuera de esos 10 minutos, el registro se rechaza.
- Cada franja se registra por separado.
- No se puede registrar la salida sin haber registrado la entrada.
- Un profesor no puede tener franjas repetidas ni cruzadas.
- No se permiten cédulas repetidas.
- Un aula no puede estar asignada a dos profesores distintos en la misma franja (sin distinguir mayúsculas: A-101 y a-101 son la misma aula). El aula se guarda y se muestra siempre en mayúsculas.
- Cada clase asignada tiene un **NRC** de 5 dígitos, obligatorio. Un NRC no puede pertenecer a dos profesores distintos; el mismo profesor sí puede usarlo en varias franjas (la misma materia en otro horario).
- Los sábados y domingos no se puede registrar asistencia (ni entrada ni salida). Asignar franjas sí se puede cualquier día, porque son horarios semanales.
- En los feriados nacionales de Ecuador (fijos, Carnaval y Viernes Santo) no se puede registrar asistencia.
- Para entrar a «Registro de asistencia» hay que escribir una cédula registrada; si no está registrada, el programa avisa y vuelve al inicio.
- Para asignar una franja, la cédula debe ser de un profesor registrado; si no lo es, el programa avisa sin pedir la franja ni el aula.
- Cuando se rechaza una entrada o una salida, el programa dice el motivo concreto y, si queda alguna, la próxima ventana de ese día.

## Validaciones

Se hacen con expresiones regulares en la clase `Validador`:

- **Cédula:** 10 dígitos, y además se comprueba que sea una cédula ecuatoriana real (provincia y dígito verificador).
- **Nombre y apellido:** solo letras (con tildes y ñ) y un espacio entre palabras. Además, cada palabra debe parecer
  real (sin listas de nombres, solo reglas del idioma): entre 2 y 20 letras, al menos una vocal, ninguna letra repetida
  3 veces seguidas, no más de 4 consonantes seguidas y ningún grupo de 1 a 3 letras repetido 3 veces seguidas
  (`sasasa`). Si no cumple, se dice qué regla falló («Nombre no válido: «Juuuan» tiene una letra repetida 3 veces
  seguidas.»). Se guarda con la primera letra de cada palabra en mayúscula (`maría josé` → `María José`); «de»,
  «del», «la», «las» y «los» quedan en minúscula salvo al inicio (`DE LA CRUZ` → `De la Cruz`).
- **Hora:** formato `HH:MM` de 24 horas.
- **Fecha:** formato `AAAA-MM-DD`, con control de días por mes y años bisiestos. Además se calcula el día de la semana para rechazar sábados y domingos.
- **Opciones del menú:** solo números, sin ceros a la izquierda (`1` es válido; `01`, `00` y `001` no).
- **Aula:** una letra, un guion y 3 dígitos (`A-101`). Se guarda y se muestra en mayúsculas.
- **NRC:** exactamente 5 dígitos (`12345`).

### Validación inmediata

El menú revisa cada dato apenas se escribe, sin esperar al final:

- **Error de formato** (cédula con dígito verificador incorrecto, nombre, apellido): avisa y vuelve a pedir el mismo dato.
- **Error de regla:** avisa el motivo y vuelve al menú sin pedir los datos que faltan. Por ejemplo:
  - Registrar profesor: «Ya existe un profesor con esa cédula.» antes de pedir el nombre.
  - Asignar clase: «El profesor no está registrado.», «El profesor ya tiene la franja 07:00 - 09:00.» antes de pedir el aula,
    «El aula A-101 ya está ocupada a las 07:00 por el profesor 1710034065.» antes de pedir el NRC y
    «El NRC 12345 ya pertenece al profesor 1710034065.».
  - Marcar entrada o salida: se detiene en el primer motivo (profesor, fin de semana, feriado, ventana de 10 minutos).

El sistema vuelve a comprobar todas las reglas por dentro, aunque el menú ya las haya revisado.

## Estructuras de datos (segundo parcial)

Las listas dobles siguen siendo las dueñas de los profesores y las asistencias. Las estructuras nuevas
son **índices solo para buscar**: guardan punteros (o copias de texto) y nunca liberan los objetos.
Se actualizan cada vez que se registra un profesor, se asigna una franja o se registra una entrada.

| Estructura | Qué guarda | Para qué sirve |
| --- | --- | --- |
| Árbol binario de búsqueda | Profesores ordenados por cédula | Buscar un profesor sin recorrer la lista; recorridos preorden, inorden y postorden |
| Trie de dígitos | Cédulas de los profesores, un nivel por dígito | Buscar cédulas y ordenarlas con radix (recorrer el trie de 0 a 9) |
| Búsqueda secuencial y binaria | — | Comparar cuántas comparaciones hace cada búsqueda (la binaria usa las cédulas ordenadas por el trie) |
| Hash abierto (encadenamiento) | Asistencias por su clave `cédula-fecha-HH:MM` | Saber al instante si una asistencia ya existe |
| Hash cerrado (sondeo lineal) | `AULA#HH:MM` → cédula | Saber al instante si un aula está ocupada en una franja |
| Grafo con matriz de adyacencia | Profesores y aulas, unidos por las franjas asignadas | Recorrer en anchura (BFS) y profundidad (DFS), ver el camino entre dos puntos y los grupos que no comparten aulas |

El grafo no es dirigido ni tiene pesos, y se arma con los datos del sistema cada vez que se consulta.

## Estructura del proyecto

```
├── include/   archivos .h (declaraciones de las clases)
├── src/       archivos .cpp (implementación y main.cpp)
└── tests/     pruebas de unidad y la librería doctest
```

| Archivo                                             | Carpeta             | Descripción                                               |
| --------------------------------------------------- | ------------------- | --------------------------------------------------------- |
| `IMostrable.h`, `IIdentificable.h`, `IListaDoble.h` | `include/`          | Interfaces                                                |
| `Nodo.h`, `ListaDoble.h`                            | `include/`          | Lista doble genérica (templates, solo `.h`)               |
| `NodoArbol.h`, `ArbolBinario.h`                     | `include/`          | Árbol binario de búsqueda (templates, solo `.h`)          |
| `NodoTrie.h`, `Trie.h`                              | `include/`          | Trie de dígitos con ordenamiento radix (templates, solo `.h`) |
| `TablaHashAbierta.h`                                | `include/`          | Hash abierto por encadenamiento (template, solo `.h`)     |
| `TablaHashCerrada`                                  | `include/` y `src/` | Hash cerrado con sondeo lineal y rehash                   |
| `Grafo`                                             | `include/` y `src/` | Grafo de profesores y aulas con matriz de adyacencia      |
| `Hora`                                              | `include/` y `src/` | Guarda una hora como minutos desde medianoche             |
| `Persona`, `Profesor`                               | `include/` y `src/` | Datos del profesor y sus franjas                          |
| `FranjaHoraria`                                     | `include/` y `src/` | Horario, aula y reglas de la ventana de 10 minutos        |
| `Asistencia`                                        | `include/` y `src/` | Registro de entrada y salida                              |
| `Validador`                                         | `include/` y `src/` | Validaciones con expresiones regulares                    |
| `Feriados`                                          | `include/` y `src/` | Feriados nacionales de Ecuador (fijos, Carnaval y Viernes Santo) |
| `SistemaAsistencia`                                 | `include/` y `src/` | Lógica principal del sistema                              |
| `Menu`                                              | `include/` y `src/` | Interacción con el usuario: pide datos, llama a las clases y muestra resultados |
| `VentanaGrafica`                                    | `include/` y `src/` | Ventana de Windows que dibuja el árbol, el trie y el grafo, y lectura de la tarjeta gráfica |
| `ArchivoRegistros`                                  | `include/` y `src/` | Guarda las acciones en `registros.txt` y las vuelve a cargar al iniciar |
| `Ordenamiento`                                      | `include/` y `src/` | Shellsort de las asistencias por fecha y hora             |
| `Teclado`                                           | `include/` y `src/` | Lectura tecla por tecla de números, aulas, opciones y s/n |
| `Pantalla`                                          | `include/` y `src/` | Formato y colores de las pantallas: encabezado, opciones y resultados |
| `main.cpp`                                          | `src/`              | Punto de entrada                                          |
| `test_<Clase>.cpp`, `pruebas_main.cpp`              | `tests/`            | Pruebas de unidad de cada clase                           |
| `doctest.h`, `ElementoPrueba.h`                     | `tests/`            | Librería de pruebas y clase auxiliar para probar la lista |

El diagrama de clases se hizo en PowerDesigner.

## Cómo compilar y ejecutar

Se necesita `g++` con soporte para C++17. Los comandos se ejecutan en la terminal, dentro de la carpeta principal del proyecto.

La opción `-Iinclude` le indica al compilador dónde están los `.h`, y `-Itests` dónde está `doctest.h`.
La opción `-lgdi32` enlaza la librería de dibujo de Windows que usa la ventana y debe ir al final del comando.

**Programa:**

```
g++ -std=c++17 -Wall -Wextra -Iinclude src/main.cpp src/Hora.cpp src/Validador.cpp src/Feriados.cpp src/Persona.cpp src/FranjaHoraria.cpp src/Profesor.cpp src/Asistencia.cpp src/SistemaAsistencia.cpp src/Menu.cpp src/VentanaGrafica.cpp src/ArchivoRegistros.cpp src/TablaHashCerrada.cpp src/Grafo.cpp src/Ordenamiento.cpp src/Teclado.cpp src/Pantalla.cpp -o asistencia.exe -lgdi32
.\asistencia.exe
```

**Pruebas de unidad:**

```
g++ -std=c++17 -Wall -Wextra -Iinclude -Itests tests/pruebas_main.cpp tests/test_*.cpp src/Hora.cpp src/Validador.cpp src/Feriados.cpp src/Persona.cpp src/FranjaHoraria.cpp src/Profesor.cpp src/Asistencia.cpp src/SistemaAsistencia.cpp src/Menu.cpp src/VentanaGrafica.cpp src/ArchivoRegistros.cpp src/TablaHashCerrada.cpp src/Grafo.cpp src/Ordenamiento.cpp src/Teclado.cpp src/Pantalla.cpp -o pruebas.exe -lgdi32
.\pruebas.exe
```

Opciones útiles de las pruebas:

- `.\pruebas.exe -s` muestra también las pruebas que pasan.
- `.\pruebas.exe -tc="Hora*"` ejecuta solo las pruebas cuyo nombre empieza con `Hora`.

## Uso del menú

### Teclas que acepta cada campo

En los campos de números, el aula y las opciones, el programa no deja escribir teclas inválidas: cada tecla
rechazada no aparece en el campo y, a su derecha, se muestra el motivo en rojo, que desaparece con la siguiente
tecla válida.

- **Opciones de los menús y número de franja:** solo se puede escribir una tecla del rango; se muestra y Enter la
  confirma. Retroceso la borra para cambiarla. Una tecla fuera del rango muestra, por ejemplo, «(opción entre 0 y 5)»;
  Enter sin nada escrito, «(elija una opción entre 0 y 5)»; y otra tecla con la opción ya escrita,
  «(presione Enter o Retroceso)».
- **Cédula (10 dígitos) y NRC (5 dígitos):** solo se pueden escribir dígitos («(solo dígitos)») y no más de los
  pedidos («(máximo 5 dígitos)»). Retroceso borra el último. Enter solo confirma el número completo; si no, avisa
  cuántos faltan («(faltan 2 dígitos)»). La cédula se revisa después con el dígito verificador.
- **Aula (`A-101`):** la primera tecla solo acepta una letra («(primero una letra)») y la pasa a mayúscula; el guion
  se escribe solo al escribir el primer dígito; después solo se aceptan 3 dígitos («(solo dígitos)»,
  «(máximo 3 dígitos)»). Enter solo confirma el aula completa («(faltan 2 dígitos)»). Retroceso borra la última
  tecla; al borrar el primer dígito también se quita el guion.
- **Preguntas s/n** (por ejemplo «¿Abrir en ventana?»): igual que una opción, pero solo con s o n; Enter confirma.
- **Vértice del grafo (cédula, NRC o aula):** la primera tecla decide. Un dígito empieza una cédula o un NRC: solo
  dígitos, hasta 10, y Enter confirma con 5 (NRC) o 10 (cédula). Una letra empieza un aula y se escribe igual que en
  el campo de aula (`A-101`). Enter con el campo vacío vuelve (o, en el destino, omite el camino).
- **Nombre y apellido:** se escriben normalmente y se revisan al presionar Enter.
- **Ctrl+C** en un campo de números, aula u opciones cierra el programa.

Si la entrada viene de un archivo (`.\asistencia.exe < datos.txt`), cada línea es un dato y se le aplican las
mismas reglas.

### Pantallas

Todas las pantallas de menú tienen la misma forma:

```
SISTEMA DE ASISTENCIA DOCENTE                         2026-12-18 · 07:15
ADMINISTRACIÓN                                   3 profesores · 5 clases
────────────────────────────────────────────────────────────────────────
  1  Registrar profesor
  2  Ver profesores y sus clases
  3  Asignar clase
  4  Ver todas las asistencias
  5  Ver asistencias de un profesor
  0  Volver
────────────────────────────────────────────────────────────────────────
Opción ›
```

- **Primera línea:** el nombre del sistema y la fecha y hora del reloj.
- **Segunda línea:** la sección y una línea de estado calculada con los datos del sistema.
- Cada resultado empieza con una línea corta que dice qué se está viendo, y los rechazos dicen qué pasó y, debajo,
  por qué.
- **Colores:** cian para el nombre del sistema y la sección; amarillo para los números de opción; gris para los
  separadores, la fecha y la línea de estado; verde para lo que salió bien y rojo para los rechazos y errores. Si la
  salida no es una consola (por ejemplo, `.\asistencia.exe > salida.txt`), el texto sale sin colores.

### Secciones

- **Inicio** (estado: profesores, clases y asistencias): 1 Administración · 2 Registro de asistencia ·
  3 Consultas avanzadas · 0 Salir.
- **Administración** (estado: profesores y clases):
  1. Registrar profesor.
  2. Ver profesores y sus clases: cada franja con su aula y su NRC (`07:00 - 09:00 | Aula: A-101 | NRC: 12345`).
  3. Asignar clase: se elige una de las 7 franjas (`1  07:00 - 09:00`) y se escriben el aula y el NRC.
  4. Ver todas las asistencias, ordenadas por fecha y hora.
  5. Ver asistencias de un profesor.

  En los listados de asistencias, una salida que falta dice «pendiente» si su ventana de salida todavía no termina
  (es de hoy y no pasaron los 10 minutos tras el fin de la franja), o «no la marcó» si ya terminó; en ese caso el
  estado se muestra como «Incompleta».
- **Registro de asistencia** (estado: «Hoy: día laborable», «Hoy: feriado (nombre)» o «Hoy: fin de semana»): se pide
  la cédula una sola vez (queda en la sección: `REGISTRO DE ASISTENCIA · 1710034065`) y luego: 1 Marcar entrada ·
  2 Marcar salida · 3 Ver mis asistencias. La fecha y la hora salen del reloj.
- **Consultas avanzadas** (estado: nodos y altura del árbol, y ocupación del hash cerrado de aulas). Cada opción
  muestra a la derecha, en gris, la técnica que usa:
  1. Buscar profesor por cédula (árbol binario y recorridos): busca la cédula en el árbol, dice cuántas
     comparaciones hizo, dibuja el árbol con sus recorridos preorden, inorden y postorden, y ofrece abrirlo en una
     ventana.
  2. Cédulas en orden (trie y ordenamiento radix): dibuja el trie, muestra las cédulas ordenadas y ofrece abrir el
     trie en una ventana.
  3. Comparar métodos de búsqueda (secuencial, binaria y árbol): la misma cédula con los tres métodos y cuántas
     comparaciones hizo cada uno.
  4. Asistencias en orden (Shellsort por fecha y hora): las asistencias antes (en el orden en que se registraron) y
     después de ordenar, con el número de comparaciones.
  5. Tabla de asistencias (hash abierto): un resumen (capacidad, asistencias, factor de carga y casilla más llena)
     y luego cada casilla en su bloque, «Casilla 03 (6 asistencias)», con una línea por asistencia
     (`cédula · fecha · hora de inicio`); las vacías, en una sola línea: «Casilla 05 (vacía)».
  6. Ocupación de aulas (hash cerrado): la tabla (cada casilla dice si el aula quedó «en su casilla» o si «se movió
     por colisión») y, si se responde s a «¿Consultar un aula?», la consulta de un aula en una franja.
  7. Relación profesores, NRC y aulas (grafo): matriz, conexiones y grupos; BFS, DFS y camino desde una cédula, un
     NRC (5 dígitos) o un aula. La matriz numera los vértices, usa una celda por carácter (`1` conectados, `·` no),
     lleva el número de cada columna en dos filas (decenas y unidades) y debajo la leyenda `N = nombre`; con más de
     40 vértices se parte en bloques de columnas. En la ventana, cada grupo va de un color y un clic en un vértice resalta lo que
     alcanza su BFS.

## Ventana gráfica

Las opciones 1 (árbol), 2 (trie) y 7 (grafo) de «Consultas avanzadas» imprimen primero en la consola y luego
preguntan «¿Abrir en ventana? (s/n)».

- **Árbol:** resalta el camino de la búsqueda. Arriba dice «Búsqueda de <cédula>: N comparaciones» y, debajo, qué
  significa cada marca. En color, los nodos comparados van en naranja y el último en verde si es la cédula buscada,
  o en rojo si no existe (la búsqueda terminó ahí). En blanco y negro, los nodos comparados llevan el borde grueso
  y el último va relleno de negro. Las ramas por las que bajó la búsqueda también son más gruesas.
- **Trie:** se lee de izquierda a derecha, con los mismos nodos que en la consola (los dígitos sin bifurcación van
  juntos en una caja). La raíz está a la izquierda y cada nivel de dígitos ocupa una columna hacia la derecha. Cada
  hoja tiene su propia fila, en la columna donde empiezan sus dígitos, y su caja muestra la cédula completa. De
  arriba hacia abajo, las cédulas quedan en orden: es el ordenamiento radix.

- El dibujo y los textos se adaptan al tamaño de la ventana: se puede arrastrar el borde o maximizar. Si un texto no cabe, se achica la letra en vez de cortarlo.
- La ventana tiene un tamaño mínimo para que el dibujo siga legible.
- Se ve nítida en pantallas de alta resolución (escala de 125 %, 150 % o más): letras, líneas, márgenes y tamaño
  mínimo se ajustan a la escala del monitor, también al pasar la ventana a otro monitor.
- Se cierra con la X o con **Esc**. El menú espera hasta que se cierre.
- Al iniciar, el programa lee el nombre de la tarjeta gráfica y elige el modo: **avanzado** (en color) si es NVIDIA, AMD o Radeon, y **básico** (blanco y negro) en los demás casos.

## Uso de la hora y la fecha

Al registrar una entrada o salida, el programa **no pide** la fecha ni la hora: las toma del reloj de la computadora
y las muestra en pantalla.

- Para probar las reglas de los 10 minutos con otra hora, hay que cambiar la hora de Windows.
- Si hoy es sábado o domingo, el registro se rechaza. Para probar el sistema ese día, hay que cambiar la fecha de Windows a una de lunes a viernes.

## Datos guardados

Cada acción que sale bien (registrar un profesor, asignar una clase, marcar entrada o salida) se agrega como una línea
a `registros.txt`, en la carpeta desde la que se ejecuta el programa. Al iniciar, el programa lee ese archivo y repite
cada acción en orden, aplicando las mismas reglas.

El archivo empieza con un encabezado que explica cada parte y luego tiene una acción por línea:

```
# REGISTROS DEL SISTEMA DE ASISTENCIA DOCENTE
# Cada línea es una acción hecha en el sistema, en orden. Al abrir el programa se repiten todas.
#   N.º               número de la acción (si falta alguno, se borró una línea)
#   NUEVO PROFESOR    se registró un profesor
#   ASIGNAR CLASE     se asignó a un profesor una franja de 2 horas en un aula
#   MARCAR ENTRADA    el profesor registró su entrada
#   MARCAR SALIDA     el profesor registró su salida
0001 | NUEVO PROFESOR | cédula=1710034065 | nombre=Juan | apellido=Pérez
0002 | ASIGNAR CLASE  | cédula=1710034065 (Juan Pérez) | horario=07:00-09:00 | aula=A-101 | nrc=12345
0003 | MARCAR ENTRADA | cédula=1710034065 (Juan Pérez) | fecha=2026-11-10 | hora=07:04
0004 | MARCAR SALIDA  | cédula=1710034065 (Juan Pérez) | fecha=2026-11-10 | hora=09:02
```

- **N.º:** número de la acción, en orden. El nombre entre paréntesis es solo para leer; al cargar se usa la cédula.
- **Si se borra una línea,** al iniciar el programa avisa qué número falta («falta la acción N.º 1 (se borró una línea).»).
  Las acciones que dependían de ella se ignoran y se avisa el motivo, agrupando las líneas del mismo motivo y profesor:
  «Líneas 2 y 3 ignoradas: el profesor 1710034065 no existe.»
- Las líneas con formato inválido o que no cumplen las reglas también se ignoran con un aviso. Al final se muestra
  cuántas acciones se cargaron y cuántas se ignoraron.
- Si el archivo no existe, el sistema empieza vacío y lo crea con la primera acción.
- Las líneas del formato anterior (`PROFESOR`, `FRANJA`, `ENTRADA`, `SALIDA`) se siguen cargando; las nuevas se guardan siempre con este formato.
- Las líneas `ASIGNAR CLASE` guardadas antes de que existiera el NRC (sin `nrc=`) y las `FRANJA` antiguas se cargan sin NRC:
  en el listado aparecen como «sin NRC» y no bloquean el NRC de nadie. Desde el menú ya no se puede asignar una clase sin NRC.
- No conviene editarlo a mano. No se sube al repositorio.

## Tildes y ñ en la consola de Windows

El programa configura la consola en UTF-8 al iniciar, así que no hace falta ejecutar ningún comando antes.
