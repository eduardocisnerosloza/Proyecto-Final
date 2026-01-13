#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "biblioteca.h"

int main() {
    // Definicion del arreglo de estructuras (Requisito fundamental)
    Zona ciudades[MAX_ZONAS];
    int opcion;
    int datos_cargados = 0;

    // Semilla para random
    srand(time(NULL));

    // Intentar cargar datos previos (Persistencia) [cite: 30]
    cargar_persistencia(ciudades, &datos_cargados);

    if (!datos_cargados) {
        printf("No se encontraron datos previos. Inicializando sistema con datos demo...\n");
        inicializar_datos_demo(ciudades);
    } else {
        printf("Datos historicos cargados correctamente.\n");
    }

    // Bucle del Menu Principal
    do {
        mostrar_menu();
        scanf("%d", &opcion);

        switch (opcion) {
            case 1:
                mostrar_estado_actual(ciudades); // [cite: 21]
                break;
            case 2:
                // Paso por referencia (Punteros) [cite: 28]
                calcular_predicciones(ciudades); 
                break;
            case 3:
                verificar_alertas_y_recomendaciones(ciudades); 
                break;
            case 4:
                generar_reporte_txt(ciudades); 
                break;
            case 5:
                guardar_persistencia(ciudades); 
                printf("Saliendo del sistema...\n");
                break;
            case 6: 
                reporte_historico_30dias(ciudades);
                break;
            case 7:
                actualizar_sensores_simulacion(ciudades);
                break;
            default:
                printf("Opcion no valida.\n");
        }
    } while (opcion != 5);

    return 0;
}