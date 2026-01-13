#include "biblioteca.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Funcion auxiliar para generar numeros aleatorios (para la demo)
float random_float(float min, float max) {
    return min + ((float)rand() / RAND_MAX) * (max - min);
}

// Inicializa datos de prueba si no existe archivo previo
void inicializar_datos_demo(Zona *zonas) {
    char *nombres[MAX_ZONAS] = {"Centro Historico", "Zona Industrial", "Norte Residencial", "Sur Comercial", "Valle"};
    
    for (int i = 0; i < MAX_ZONAS; i++) {
        zonas[i].id = i + 1;
        strcpy(zonas[i].nombre, nombres[i]);
        
        // Datos actuales simulados
        zonas[i].niveles_actuales.co2 = random_float(400, 1200);
        zonas[i].niveles_actuales.pm25 = random_float(10, 60);
        zonas[i].niveles_actuales.no2 = random_float(10, 80);
        zonas[i].niveles_actuales.so2 = random_float(5, 30);
        
        // Clima simulado
        zonas[i].clima_actual.temperatura = random_float(15, 30);
        zonas[i].clima_actual.velocidad_viento = random_float(2, 40); // km/h
        zonas[i].clima_actual.humedad = random_float(30, 90); // %

        // Llenar historial de 30 dias (simulado)
        for(int j=0; j<DIAS_HISTORICOS; j++){
            zonas[i].historial[j].co2 = zonas[i].niveles_actuales.co2 * random_float(0.8, 1.2);
            zonas[i].historial[j].pm25 = zonas[i].niveles_actuales.pm25 * random_float(0.8, 1.2);
            zonas[i].historial[j].no2 = zonas[i].niveles_actuales.no2 * random_float(0.8, 1.2);
            zonas[i].historial[j].so2 = zonas[i].niveles_actuales.so2 * random_float(0.8, 1.2);
        }
        zonas[i].alerta_activa = 0;
    }
    printf(">> Datos de demostracion generados exitosamente.\n");
}
// calculo reporte historico de 30 dias

void reporte_historico_30dias(Zona *zonas) {
    printf("\n--- ANALISIS HISTORICO (ULTIMOS 30 DIAS) ---\n");
    
    for (int i = 0; i < MAX_ZONAS; i++) {
        float suma_pm25 = 0;
        float suma_co2 = 0;

        // 1. Recorremos los 30 días del historial
        for (int j = 0; j < DIAS_HISTORICOS; j++) {
            suma_pm25 += zonas[i].historial[j].pm25;
            suma_co2 += zonas[i].historial[j].co2;
        }

        // 2. Calculamos el promedio simple
        float prom_pm25 = suma_pm25 / DIAS_HISTORICOS;
        float prom_co2 = suma_co2 / DIAS_HISTORICOS;

        printf("Zona: %s\n", zonas[i].nombre);
        printf("   Promedio PM2.5 (30 dias): %.2f ", prom_pm25);

        // 3. Comparamos con los límites (Requisito 24)
        if (prom_pm25 > LIMITE_PM25) {
            printf("[EXCEDE LIMITE OMS]\n");
        } else {
            printf("[OK]\n");
        }
        
        printf("-----------------------------------\n");
    }
}

// Implementacion del algoritmo de prediccion [cite: 22, 29]
// Usa promedio ponderado de ultimos 5 dias + factor climatico
void calcular_predicciones(Zona *zonas) {
    printf("\n--- CALCULANDO PREDICCIONES (24H) ---\n");
    
    for (int i = 0; i < MAX_ZONAS; i++) {
        float sum_pm25 = 0, sum_co2 = 0;
        int peso_total = 0;
        
        // Promedio Ponderado de los ultimos 5 dias (indices 0 a 4 del historial)
        for(int d = 0; d < 5; d++) {
            int peso = 5 - d; // Dia mas reciente (0) tiene peso 5
            sum_pm25 += zonas[i].historial[d].pm25 * peso;
            sum_co2 += zonas[i].historial[d].co2 * peso;
            peso_total += peso;
        }
        
        float base_pm25 = sum_pm25 / peso_total;
        float base_co2 = sum_co2 / peso_total;
        
        // Factor Climatico
        float factor = 1.0;
        // Si hay mucho viento, la contaminacion baja
        if (zonas[i].clima_actual.velocidad_viento > 20) factor -= 0.2;
        // Si hay poco viento, la contaminacion sube
        if (zonas[i].clima_actual.velocidad_viento < 5) factor += 0.15;
        // Si hay humedad alta sin lluvia, atrapa particulas
        if (zonas[i].clima_actual.humedad > 80) factor += 0.05;

        // Asignar prediccion
        zonas[i].prediccion_24h.pm25 = base_pm25 * factor;
        zonas[i].prediccion_24h.co2 = base_co2 * factor;
        // (Simplificado: copiamos los otros valores con el mismo factor)
        zonas[i].prediccion_24h.no2 = zonas[i].niveles_actuales.no2 * factor;
        zonas[i].prediccion_24h.so2 = zonas[i].niveles_actuales.so2 * factor;
    }
    printf(">> Calculos finalizados.\n");
}

// Verifica limites y genera recomendaciones [cite: 23, 25]
void verificar_alertas_y_recomendaciones(Zona *zonas) {
    printf("\n--- ALERTAS Y RECOMENDACIONES ---\n");
    for (int i = 0; i < MAX_ZONAS; i++) {
        int alerta = 0;
        
        // Verificamos PM2.5 (Predicho)
        if (zonas[i].prediccion_24h.pm25 > LIMITE_PM25) {
            printf("[ALERTA] Zona %s: Nivel PM2.5 alto (%.2f)\n", zonas[i].nombre, zonas[i].prediccion_24h.pm25);
            printf("   -> Rec: Usar mascarilla y evitar ejercicio al aire libre.\n");
            alerta = 1;
        }
        
        // Verificamos CO2 (Predicho)
        if (zonas[i].prediccion_24h.co2 > LIMITE_CO2) {
            printf("[ALERTA] Zona %s: Nivel CO2 critico (%.2f)\n", zonas[i].nombre, zonas[i].prediccion_24h.co2);
            printf("   -> Rec: Restringir trafico vehicular en esta zona.\n");
            alerta = 1;
        }
        
        zonas[i].alerta_activa = alerta;
        if (!alerta) {
            printf("[OK] Zona %s: Niveles previstos dentro de lo normal.\n", zonas[i].nombre);
        }
    }
}

// Persistencia: Guardar en archivo binario [cite: 30]
void guardar_persistencia(Zona *zonas) {
    FILE *f = fopen(ARCHIVO_DATOS, "wb");
    if (f == NULL) {
        printf("Error al guardar archivo.\n");
        return;
    }
    fwrite(zonas, sizeof(Zona), MAX_ZONAS, f);
    fclose(f);
    printf(">> Datos guardados en %s\n", ARCHIVO_DATOS);
}

// Persistencia: Cargar desde archivo binario [cite: 30]
void cargar_persistencia(Zona *zonas, int *cargado_exito) {
    FILE *f = fopen(ARCHIVO_DATOS, "rb");
    if (f == NULL) {
        *cargado_exito = 0; // No existe archivo, usar demo
        return;
    }
    size_t leidos = fread(zonas, sizeof(Zona), MAX_ZONAS, f);
    fclose(f);
    
    if (leidos == MAX_ZONAS) *cargado_exito = 1;
    else *cargado_exito = 0;
}

// Exportar reporte a TXT [cite: 26]
void generar_reporte_txt(Zona *zonas) {
    FILE *f = fopen(ARCHIVO_REPORTE, "w");
    if (f == NULL) {
        printf("Error creando reporte.\n");
        return;
    }
    
    fprintf(f, "REPORTE DE PREDICCION DE CALIDAD DEL AIRE\n");
    fprintf(f, "=========================================\n\n");
    
    for (int i = 0; i < MAX_ZONAS; i++) {
        fprintf(f, "ZONA: %s (ID: %d)\n", zonas[i].nombre, zonas[i].id);
        fprintf(f, "  Clima Actual: Viento %.1f km/h, Humedad %.1f%%\n", 
                zonas[i].clima_actual.velocidad_viento, zonas[i].clima_actual.humedad);
        fprintf(f, "  Contaminacion Actual (PM2.5): %.2f\n", zonas[i].niveles_actuales.pm25);
        fprintf(f, "  PREDICCION 24H (PM2.5): %.2f\n", zonas[i].prediccion_24h.pm25);
        
        if (zonas[i].alerta_activa) {
            fprintf(f, "  ESTADO: ALERTA - Se requieren medidas de mitigacion.\n");
        } else {
            fprintf(f, "  ESTADO: Normal.\n");
        }
        fprintf(f, "-----------------------------------------\n");
    }
    
    fclose(f);
    printf(">> Reporte exportado a %s\n", ARCHIVO_REPORTE);
}

void mostrar_estado_actual(Zona *zonas) {
    printf("\n--- ESTADO ACTUAL DE ZONAS ---\n");
    printf("%-20s | %-10s | %-10s | %-10s\n", "Zona", "PM2.5", "CO2", "Viento");
    printf("----------------------------------------------------------\n");
    for(int i=0; i<MAX_ZONAS; i++){
        printf("%-20s | %-10.2f | %-10.2f | %-10.2f\n", 
            zonas[i].nombre, 
            zonas[i].niveles_actuales.pm25, 
            zonas[i].niveles_actuales.co2,
            zonas[i].clima_actual.velocidad_viento);
    }
}

// Simula que ha pasado el tiempo y los sensores captan nuevos datos
void actualizar_sensores_simulacion(Zona *zonas) {
    printf("\n--- ACTUALIZANDO LECTURAS DE SENSORES ---\n");
    for (int i = 0; i < MAX_ZONAS; i++) {
        // Variacion aleatoria entre 0.9 (baja 10%) y 1.1 (sube 10%)
        float variacion = random_float(0.9, 1.1);
        
        // Actualizamos contaminantes
        zonas[i].niveles_actuales.pm25 *= variacion;
        zonas[i].niveles_actuales.co2 *= variacion;
        zonas[i].niveles_actuales.no2 *= variacion;
        
        // Actualizamos clima (el viento cambia mas brusco, entre 0.8 y 1.2)
        zonas[i].clima_actual.velocidad_viento *= random_float(0.8, 1.2);
        zonas[i].clima_actual.humedad *= random_float(0.95, 1.05);
        
        // Aseguramos que la humedad no pase de 100%
        if(zonas[i].clima_actual.humedad > 100) zonas[i].clima_actual.humedad = 100;
    }
    printf(">> Sensores actualizados. Los niveles han cambiado.\n");
    printf(">> NOTA: Recuerde volver a 'Calcular Predicciones' (Opcion 2) con estos nuevos datos.\n");
}

//Menu principal
void mostrar_menu() {
    printf("\n=== SISTEMA DE GESTION DE AIRE URBANO ===\n");
    printf("1. Ver Estado Actual de Zonas\n");
    printf("2. Calcular Predicciones (24h)\n");
    printf("3. Ver Alertas y Recomendaciones\n");
    printf("4. Generar Reporte (Archivo de Texto)\n");
    printf("5. Guardar y Salir\n");
    printf("6. Ver Promedio Historico (30 dias)\n");
    printf("7. [SIMULACION] Actualizar Sensores / Paso del tiempo\n");
    printf("Seleccione una opcion: ");
}