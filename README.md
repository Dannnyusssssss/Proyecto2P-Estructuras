# Sistema de Asistencia Docente

Proyecto de la Unidad 1, hecho en C++ con programación orientada a objetos, plantillas (templates)
y una lista doblemente enlazada propia. En el segundo parcial se agregaron estructuras de datos
para buscar: árbol binario de búsqueda, trie con ordenamiento radix, búsqueda secuencial y binaria,
y tablas hash abierta y cerrada.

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
| `Hora`                                              | `include/` y `src/` | Guarda una hora como minutos desde medianoche             |
| `Persona`, `Profesor`                               | `include/` y `src/` | Datos del profesor y sus franjas                          |
| `FranjaHoraria`                                     | `include/` y `src/` | Horario, aula y reglas de la ventana de 10 minutos        |
| `Asistencia`                                        | `include/` y `src/` | Registro de entrada y salida                              |
| `Validador`                                         | `include/` y `src/` | Validaciones con expresiones regulares                    |
| `SistemaAsistencia`                                 | `include/` y `src/` | Lógica principal del sistema                              |
| `Menu`                                              | `include/` y `src/` | Interacción con el usuario                                |
| `main.cpp`                                          | `src/`              | Punto de entrada                                          |
| `test_<Clase>.cpp`, `pruebas_main.cpp`              | `tests/`            | Pruebas de unidad de cada clase                           |
| `doctest.h`, `ElementoPrueba.h`                     | `tests/`            | Librería de pruebas y clase auxiliar para probar la lista |

El diagrama de clases se hizo en PowerDesigner.

## Cómo compilar y ejecutar

Se necesita `g++` con soporte para C++17. Los comandos se ejecutan en la terminal, dentro de la carpeta principal del proyecto.

La opción `-Iinclude` le indica al compilador dónde están los `.h`, y `-Itests` dónde está `doctest.h`.

**Programa:**

```
g++ -std=c++17 -Wall -Wextra -Iinclude src/main.cpp src/Hora.cpp src/Validador.cpp src/Persona.cpp src/FranjaHoraria.cpp src/Profesor.cpp src/Asistencia.cpp src/SistemaAsistencia.cpp src/Menu.cpp src/TablaHashCerrada.cpp -o asistencia.exe
.\asistencia.exe
```

**Pruebas de unidad:**

```
g++ -std=c++17 -Wall -Wextra -Iinclude -Itests tests/pruebas_main.cpp tests/test_*.cpp src/Hora.cpp src/Validador.cpp src/Persona.cpp src/FranjaHoraria.cpp src/Profesor.cpp src/Asistencia.cpp src/SistemaAsistencia.cpp src/Menu.cpp src/TablaHashCerrada.cpp -o pruebas.exe
.\pruebas.exe
```

Opciones útiles de las pruebas:

- `.\pruebas.exe -s` muestra también las pruebas que pasan.
- `.\pruebas.exe -tc="Hora*"` ejecuta solo las pruebas cuyo nombre empieza con `Hora`.

## Uso del menú

- **Administrador:** registrar profesores, asignar franjas (se elige una de las 7 y se escribe el aula), ver asistencias y ver profesores.
- **Profesor:** al entrar se pide la cédula una sola vez. Dentro del menú se puede registrar la entrada, la salida y ver las propias asistencias sin volver a escribir la cédula.
- **Búsquedas y consultas:**
  1. Árbol binario: lo dibuja y muestra los recorridos preorden, inorden y postorden.
  2. Trie de cédulas: lo dibuja y muestra las cédulas ordenadas con radix.
  3. Buscar profesor: busca una cédula con búsqueda secuencial, binaria y en el árbol, y muestra cuántas comparaciones hizo cada una.
  4. Hash abierto de asistencias: muestra cada cubeta con su cadena.
  5. Hash cerrado de aulas ocupadas: muestra la tabla y permite consultar si un aula está ocupada en una franja.

## Uso de la hora y la fecha

Al registrar una entrada o salida, el programa permite:

- Presionar **Enter** para usar la hora y la fecha actuales del sistema.
- Escribir una hora (`HH:MM`) o fecha (`AAAA-MM-DD`) manualmente, útil para probar las reglas de los 10 minutos.
- Si la fecha es sábado o domingo, el registro se rechaza sin pedir la hora. Si hoy es fin de semana y quiere probar el sistema, escriba una fecha de lunes a viernes (por ejemplo `2026-11-09`).

## Tildes y ñ en la consola de Windows

El programa configura la consola en UTF-8 al iniciar, así que no hace falta ejecutar ningún comando antes.
