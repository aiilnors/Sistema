/*
* autor:Orlinis Garcia 
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- CONSTANTES Y CONFIGURACIÓN ---
#define MAX_PRODUCTOS 100 // Límite máximo de productos por ejecución
#define LONG_NOMBRE 50    // Longitud máxima del nombre del producto
#define NOMBRE_ARCHIVO "reporte_ventas.txt"

// --- ESTRUCTURA DE DATOS ---
typedef struct {
  char nombre[LONG_NOMBRE];
  int cantidad;
  float precio;
  float subtotal; // Se calcula: cantidad * precio
} Producto;

// --- PROTOTIPOS DE FUNCIONES (El plano del sistema) ---
void limpiarBuffer();
void registrarVenta(Producto inventario[], int *contador);
void mostrarReporte(Producto inventario[], int contador);
float calcularTotalRecursivo(Producto inventario[], int n);
void guardarEnArchivo(Producto inventario[], int contador);
void imprimirLineaSeparadora();

// --- FUNCIÓN PRINCIPAL ---
int main() {
  Producto inventario[MAX_PRODUCTOS]; // Array Estático (Memoria Stack)
  int contadorProductos = 0;
  int opcion;

  do {
    // Interfaz de Menú
    printf("\n\n");
    printf("=== SISTEMA DE GESTION DE VENTAS ===\n");
    printf("1. Registrar Nueva Venta\n");
    printf("2. Ver Reporte y Total (Pantalla)\n");
    printf("3. Guardar Reporte en Archivo\n");
    printf("4. Salir\n");
    printf("==================================\n");
    printf("Seleccione una opcion: ");

    if (scanf("%d", &opcion) != 1) {
      // Validación defensiva por si ingresan letras
      limpiarBuffer();
      opcion = 0;
    }
    limpiarBuffer(); // Consumir el 'enter' después del número

    switch (opcion) {
    case 1:
      registrarVenta(inventario, &contadorProductos);
      break;
    case 2:
      mostrarReporte(inventario, contadorProductos);
      break;
    case 3:
      guardarEnArchivo(inventario, contadorProductos);
      break;
    case 4:
      printf("\n[SISTEMA] Cerrando aplicacion...\n");
      break;
    default:
      printf("\n[ERROR] Opcion no valida. Intente de nuevo.\n");
    }

  } while (opcion != 4);

  return 0;
}

// --- IMPLEMENTACIÓN DE LA LÓGICA ---

// Función auxiliar para evitar errores de lectura con scanf/fgets
void limpiarBuffer() {
  int c;
  while ((c = getchar()) != '\n' && c != EOF)
    ;
}

void registrarVenta(Producto inventario[], int *contador) {
  if (*contador >= MAX_PRODUCTOS) {
    printf(
        "\n[ALERTA] Memoria llena. No se pueden registrar mas ventas hoy.\n");
    return;
  }

  printf("\n--- REGISTRO DE PRODUCTO #%d ---\n", *contador + 1);

  // 1. Nombre del Producto
  printf("Nombre del producto: ");
  fgets(inventario[*contador].nombre, LONG_NOMBRE, stdin);
  // Eliminar el salto de línea que agrega fgets al final
  inventario[*contador].nombre[strcspn(inventario[*contador].nombre, "\n")] = 0;

  // 2. Cantidad
  printf("Cantidad: ");
  scanf("%d", &inventario[*contador].cantidad);

  // 3. Precio
  printf("Precio unitario: ");
  scanf("%f", &inventario[*contador].precio);

  // 4. Cálculo automático del subtotal
  inventario[*contador].subtotal =
      inventario[*contador].cantidad * inventario[*contador].precio;

  // Confirmación
  printf("[EXITO] Producto registrado. Subtotal: $%.2f\n",
         inventario[*contador].subtotal);

  (*contador)++; // Aumentamos el contador real de productos
}

// Lógica Recursiva: El corazón algorítmico solicitado
// Caso base: si n es 0, no queda nada que sumar.
// Paso recursivo: Suma el subtotal actual + la llamada a la función con n-1
float calcularTotalRecursivo(Producto inventario[], int n) {
  if (n <= 0) {
    return 0.0;
  } else {
    // n-1 es el índice actual (porque los arrays empiezan en 0)
    return inventario[n - 1].subtotal +
           calcularTotalRecursivo(inventario, n - 1);
  }
}

void imprimirLineaSeparadora() {
  printf("+----------------------+----------+----------+----------+\n");
}

void mostrarReporte(Producto inventario[], int contador) {
  float totalGeneral;
  int i;

  if (contador == 0) {
    printf("\n[INFO] No hay ventas registradas aun.\n");
    return;
  }

  totalGeneral = calcularTotalRecursivo(inventario, contador);

  printf("\nREPORTE DE VENTAS ACTUALES:\n");
  imprimirLineaSeparadora();
  printf("| %-20s | %-8s | %-8s | %-8s |\n", "PRODUCTO", "CANT", "PRECIO",
         "SUBTOTAL");
  imprimirLineaSeparadora();

  for (i = 0; i < contador; i++) {
    printf("| %-20s | %-8d | %-8.2f | %-8.2f |\n", inventario[i].nombre,
           inventario[i].cantidad, inventario[i].precio,
           inventario[i].subtotal);
  }
  imprimirLineaSeparadora();
  printf("| %43s | %-8.2f |\n", "TOTAL GENERAL:", totalGeneral);
  imprimirLineaSeparadora();
}

void guardarEnArchivo(Producto inventario[], int contador) {
  FILE *archivo;
  float totalGeneral;
  int i;

  if (contador == 0) {
    printf("\n[ERROR] No hay datos para guardar.\n");
    return;
  }

  archivo = fopen(NOMBRE_ARCHIVO,
                  "w"); // "w" sobrescribe para crear un reporte limpio
  if (archivo == NULL) {
    printf("\n[ERROR CRITICO] No se pudo crear el archivo.\n");
    return;
  }

  totalGeneral = calcularTotalRecursivo(inventario, contador);

  fprintf(archivo, "REPORTE DE VENTAS - TIENDA\n");
  fprintf(archivo,
          "=========================================================\n");
  fprintf(archivo, "PRODUCTO             CANTIDAD   PRECIO     SUBTOTAL\n");
  fprintf(archivo,
          "=========================================================\n");

  for (i = 0; i < contador; i++) {
    fprintf(archivo, "%-20s %-10d %-10.2f %-10.2f\n", inventario[i].nombre,
            inventario[i].cantidad, inventario[i].precio,
            inventario[i].subtotal);
  }

  fprintf(archivo,
          "=========================================================\n");
  fprintf(archivo, "TOTAL DE VENTAS: %.2f\n", totalGeneral);

  fclose(archivo);
  printf("\n[SISTEMA] Datos guardados exitosamente en '%s'\n", NOMBRE_ARCHIVO);
}