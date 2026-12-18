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
- Un aula no puede estar asignada a dos profesores distintos en la misma franja (sin distinguir mayúsculas: A-101 y a-101 son la misma aula)
- Los sábados y domingos no se puede registrar asistencia (ni entrada ni salida). Asignar franjas sí se puede cualquier día, porque son horarios semanales.
- Para entrar al menú de profesor hay que escribir una cédula registrada; si no está registrada, el programa avisa y vuelve al menú principal.
- Para asignar una franja, la cédula debe ser de un profesor registrado; si no lo es, el programa avisa sin pedir la franja ni el aula.
- Cuando se rechaza una entrada o una salida, el programa dice el motivo concreto y, si queda alguna, la próxima ventana de ese día.

## Validaciones

Se hacen con expresiones regulares en la clase `Validador`:

- **Cédula:** 10 dígitos, y además se comprueba que sea una cédula ecuatoriana real (provincia y dígito verificador).
- **Nombre y apellido:** solo letras (con tildes y ñ) y espacios.
- **Hora:** formato `HH:MM` de 24 horas.
- **Fecha:** formato `AAAA-MM-DD`, con control de días por mes y años bisiestos. Además se calcula el día de la semana para rechazar sábados y domingos.
- **Opciones del menú:** solo números, sin ceros a la izquierda (`1` es válido; `01`, `00` y `001` no).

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
| `SistemaAsistencia`                                 | `include/` y `src/` | Lógica principal del sistema                              |
| `Menu`                                              | `include/` y `src/` | Interacción con el usuario                                |
| `MenuVentana.cpp`                                   | `src/`              | Parte de `Menu` que dibuja la ventana (Windows)           |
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
g++ -std=c++17 -Wall -Wextra -Iinclude src/main.cpp src/Hora.cpp src/Validador.cpp src/Persona.cpp src/FranjaHoraria.cpp src/Profesor.cpp src/Asistencia.cpp src/SistemaAsistencia.cpp src/Menu.cpp src/MenuVentana.cpp src/TablaHashCerrada.cpp src/Grafo.cpp -o asistencia.exe -lgdi32
.\asistencia.exe
```

**Pruebas de unidad:**

```
g++ -std=c++17 -Wall -Wextra -Iinclude -Itests tests/pruebas_main.cpp tests/test_*.cpp src/Hora.cpp src/Validador.cpp src/Persona.cpp src/FranjaHoraria.cpp src/Profesor.cpp src/Asistencia.cpp src/SistemaAsistencia.cpp src/Menu.cpp src/MenuVentana.cpp src/TablaHashCerrada.cpp src/Grafo.cpp -o pruebas.exe -lgdi32
.\pruebas.exe
```

Opciones útiles de las pruebas:

- `.\pruebas.exe -s` muestra también las pruebas que pasan.
- `.\pruebas.exe -tc="Hora*"` ejecuta solo las pruebas cuyo nombre empieza con `Hora`.

## Uso del menú

- **Administrador:** registrar profesores, asignar franjas (se elige una de las 7 y se escribe el aula), ver asistencias y ver profesores.
- **Profesor:** al entrar se pide la cédula una sola vez. Dentro del menú se puede registrar la entrada, la salida y ver las propias asistencias sin volver a escribir la cédula.
- **Búsquedas y consultas:**
  1. Árbol binario: lo dibuja y muestra los recorridos preorden, inorden y postorden. Después pregunta si se quiere abrir en una ventana.
  2. Trie de cédulas: lo dibuja y muestra las cédulas ordenadas con radix.
  3. Buscar profesor: busca una cédula con búsqueda secuencial, binaria y en el árbol, y muestra cuántas comparaciones hizo cada una.
  4. Hash abierto de asistencias: muestra cada cubeta con su cadena.
  5. Hash cerrado de aulas ocupadas: muestra la tabla y permite consultar si un aula está ocupada en una franja.
  6. Grafo profesores-aulas: muestra la matriz de adyacencia, las conexiones y los grupos; desde una cédula o un aula hace los recorridos BFS y DFS y busca el camino a otra. También se puede abrir en una ventana.

## Ventana gráfica

Las opciones 1 y 6 de «Búsquedas y consultas» imprimen primero en la consola y luego preguntan
«¿Abrir en ventana? (s/n)».

- El dibujo se adapta al tamaño de la ventana: se puede arrastrar el borde o maximizar.
- Se cierra con la X o con **Esc**. El menú espera hasta que se cierre.
- Al iniciar, el programa lee el nombre de la tarjeta gráfica y elige el modo: **avanzado** (en color) si es NVIDIA, AMD o Radeon, y **básico** (blanco y negro) en los demás casos.

## Uso de la hora y la fecha

Al registrar una entrada o salida, el programa **no pide** la fecha ni la hora: las toma del reloj de la computadora
y las muestra en pantalla.

- Para probar las reglas de los 10 minutos con otra hora, hay que cambiar la hora de Windows.
- Si hoy es sábado o domingo, el registro se rechaza. Para probar el sistema ese día, hay que cambiar la fecha de Windows a una de lunes a viernes.

## Datos guardados

Cada profesor, franja, entrada y salida que se registra se agrega como una línea a `registros.txt`, en la carpeta
desde la que se ejecuta el programa. Al iniciar, el programa lee ese archivo y recupera los datos aplicando las mismas reglas.

- Si el archivo no existe, el sistema empieza vacío y lo crea con el primer registro.
- Las líneas con formato inválido o que no cumplen las reglas se ignoran, y el programa avisa cuáles son. También avisa si faltan líneas.
- No conviene editarlo a mano. No se sube al repositorio.

## Tildes y ñ en la consola de Windows

El programa configura la consola en UTF-8 al iniciar, así que no hace falta ejecutar ningún comando antes.
