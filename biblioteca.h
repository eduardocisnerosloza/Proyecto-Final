#ifndef BIBLIOTECA_H
#define BIBLIOTECA_H

#include <stdio.h>

// Definiciones constantes [cite: 17, 24]
#define MAX_ZONAS 5
#define DIAS_HISTORICOS 30
#define ARCHIVO_DATOS "datos_contaminacion.bin"
#define ARCHIVO_REPORTE "reporte_analisis.txt"

// Limites referenciales (Simulados segun OMS)
#define LIMITE_PM25 25.0
#define LIMITE_CO2 1000.0
#define LIMITE_NO2 40.0

// Estructuras [cite: 28]
typedef struct {
    float co2;
    float so2;
    float no2;
    float pm25;
} Contaminantes;

typedef struct {
    float temperatura;
    float velocidad_viento;
    float humedad;
} Clima;

typedef struct {
    int id;
    char nombre[50];
    Contaminantes niveles_actuales;
    Clima clima_actual;
    Contaminantes historial[DIAS_HISTORICOS]; // Datos de los ultimos 30 dias
    Contaminantes prediccion_24h;             // Resultado del calculo
    int alerta_activa;                        // 0: No, 1: Si
} Zona;

// Prototipos de funciones
void reporte_historico_30dias(Zona *zonas);
void inicializar_datos_demo(Zona *zonas);
void calcular_predicciones(Zona *zonas); // [cite: 22]
void verificar_alertas_y_recomendaciones(Zona *zonas); // [cite: 23, 25]
void guardar_persistencia(Zona *zonas); // [cite: 30]
void cargar_persistencia(Zona *zonas, int *cargado_exito);
void generar_reporte_txt(Zona *zonas); // [cite: 26]
void mostrar_menu();
void mostrar_estado_actual(Zona *zonas);
void actualizar_sensores_simulacion(Zona *zonas);

#endif