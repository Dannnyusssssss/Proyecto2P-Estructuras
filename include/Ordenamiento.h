// Archivo: Ordenamiento.h
// Contiene la declaración de la clase Ordenamiento, que ordena las asistencias con Shellsort (decisión 61).

#if !defined(__Proyecto_Ordenamiento_h)
#define __Proyecto_Ordenamiento_h

class Asistencia;

// Clase Ordenamiento
// Responsabilidad: ordenar un arreglo de asistencias con el método Shellsort, por fecha y, dentro de la misma
// fecha, por la hora de inicio de la franja. Solo tiene métodos static y ningún atributo.
// Es un índice sin dueño (decisión 32): mueve punteros dentro del arreglo que recibe, pero nunca crea, copia
// ni libera asistencias (son de la lista del sistema). Tampoco libera el arreglo: es de quien lo creó.
class Ordenamiento
{
public:
   // Ordena las n asistencias de arreglo de menor a mayor según vaAntes, con Shellsort: ordena por inserción
   // los elementos separados por un salto (n/2, n/4, ..., 1). Con saltos grandes los elementos lejanos de su
   // lugar avanzan rápido, y el último paso (salto 1) es una inserción normal sobre un arreglo casi ordenado.
   // Con n menor que 2 o arreglo nulo no hace nada. Devuelve cuántas comparaciones hizo (para mostrarlo).
   static int shellsort(Asistencia** arreglo, int n);

   // Devuelve true si a va antes que b: fecha menor (las fechas AAAA-MM-DD se comparan bien como texto); con la
   // misma fecha, hora de inicio de la franja menor; con las dos iguales (dos profesores en la misma franja),
   // cédula menor, para que el orden no dependa del orden de registro. Devuelve false si son iguales en todo.
   // Una asistencia sin hora de inicio (nullptr) cuenta como si su franja empezara antes que cualquier otra.
   static bool vaAntes(const Asistencia* a, const Asistencia* b);
};

#endif
