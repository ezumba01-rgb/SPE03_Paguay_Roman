#include <stdio.h>

#define MAX_PROCESOS 10
#define MAX_NOMBRE   20

/* Agrupa toda la informacion y metricas de cada proceso */
typedef struct {

    char nombre[MAX_NOMBRE];
    int tiempo_llegada;
    int rafaga_total;
    int rafaga_restante;
    int tiempo_fin;
    int tiempo_retorno;
    int tiempo_espera;
    int tiempo_respuesta;
    int ya_inicio_cpu;
} Proceso;



//LECTURA Y VALIDDACIÓN DE DATOS

//Pide n del 1 a 10 (numero d eprocesos), quantum q y los datos de cada rproceso

int leer_procesos(Proceso procesos[], int *num_procesos, int *quantum) {
    printf("Ingrese el numero de procesos (1-10): ");
    if (scanf("%d", num_procesos) != 1 || *num_procesos < 1 || *num_procesos > MAX_PROCESOS) {
        printf("Error: el numero de procesos debe estar entre 1 y 10.\n");
        return 0;
    }
printf("Ingrese el quantum (q): ");
    if (scanf("%d", quantum) != 1 || *quantum < 1) {
        printf("Error: el quantum debe ser mayor o igual a 1.\n");
        return 0;
    }
for (int i = 0; i < *num_procesos; i++) {
        printf("Proceso %d (nombre llegada rafaga): ", i + 1);
        if (scanf("%19s %d %d",
                  procesos[i].nombre,
                  &procesos[i].tiempo_llegada,
                  &procesos[i].rafaga_total) != 3 ||
            procesos[i].tiempo_llegada < 0 ||
            procesos[i].rafaga_total < 1) {
            printf("Error: datos invalidos en el proceso %d.\n", i + 1);
            return 0;
        }

        //Al incio pendiente = rafaga total (aun no se usa CPU)
        procesos[i].rafaga_restante = procesos[i].rafaga_total;
        procesos[i].ya_inicio_cpu = 0;
    }

    return 1;
}

//-- Round Robin y Diagrama Gantt

// Encola los procesos que ya llegaron hasta tiempo_actual y aun no estan en cola
void encolar_llegadas(Proceso procesos[], int num_procesos, int tiempo_actual,
                      int cola[], int *fin_cola, int en_cola[]) {
    for (int i = 0; i < num_procesos; i++) {
        if (!en_cola[i] &&
            procesos[i].rafaga_restante > 0 &&
            procesos[i].tiempo_llegada <= tiempo_actual) {
            cola[(*fin_cola)++] = i;
            en_cola[i] = 1;
        }
    }
}

// Ejecuta la planificacion Round Robin, imprime el Gantt y guarda fin y respuesta
void simular_round_robin(Proceso procesos[], int num_procesos, int quantum) {
    int cola[200];                      // Cola FIFO de indices de procesos listos
    int frente_cola = 0;                // Posicion del siguiente proceso a atender
    int fin_cola = 0;                   // Posicion libre para insertar al final
    int en_cola[MAX_PROCESOS] = {0};    // Evita meter dos veces el mismo proceso

    int tiempo_actual = 0;              // Reloj global de la simulacion
    int procesos_completados = 0;       // Contador de procesos que ya terminaron

    // Encola los procesos que llegan desde el instante inicial t = 0
    encolar_llegadas(procesos, num_procesos, tiempo_actual, cola, &fin_cola, en_cola);

    printf("\nGantt: ");
    while (procesos_completados < num_procesos) {
        // Si no hay procesos listos en este momento, avanza el reloj
        if (frente_cola == fin_cola) {
            tiempo_actual++;
            encolar_llegadas(procesos, num_procesos, tiempo_actual, cola, &fin_cola, en_cola);
            continue;
        }

        // Extrae el primer proceso disponible de la cola
        int idx = cola[frente_cola++];

        // Registra el tiempo de respuesta en su primera vez usando la CPU
        if (!procesos[idx].ya_inicio_cpu) {
            procesos[idx].tiempo_respuesta = tiempo_actual - procesos[idx].tiempo_llegada;
            procesos[idx].ya_inicio_cpu = 1;
        }

        // Ejecuta el menor valor entre el quantum y la rafaga restante
        int tiempo_turno = (procesos[idx].rafaga_restante < quantum)
                           ? procesos[idx].rafaga_restante
                           : quantum;
        int inicio_bloque = tiempo_actual;

        tiempo_actual += tiempo_turno;
        procesos[idx].rafaga_restante -= tiempo_turno;

        // Imprime el bloque ejecutado en formato Nombre[inicio-fin]
        printf("%s[%d-%d] ", procesos[idx].nombre, inicio_bloque, tiempo_actual);

        // Regla: primero entran los procesos nuevos que llegaron hasta tiempo_actual
        encolar_llegadas(procesos, num_procesos, tiempo_actual, cola, &fin_cola, en_cola);

        // Si le queda rafaga vuelve al final de la cola; si no, guarda su tiempo de fin
        if (procesos[idx].rafaga_restante > 0) {
            cola[fin_cola++] = idx;
        } else {
            procesos[idx].tiempo_fin = tiempo_actual;
            procesos_completados++;
        }
    }
    printf("\n\n");
}

//-- Metricas y promedios

// Calcula retorno y espera, imprime la tabla y muestra promedios a 2 decimales
void mostrar_metricas(Proceso procesos[], int num_procesos) {
    double suma_retorno = 0.0;
    double suma_espera = 0.0;
    double suma_respuesta = 0.0;

    printf("%-8s %-8s %-8s %-8s %-10s %-8s %-10s\n",
           "Proceso", "Llegada", "Rafaga", "Fin", "Retorno", "Espera", "Respuesta");

    for (int i = 0; i < num_procesos; i++) {
        procesos[i].tiempo_retorno = procesos[i].tiempo_fin - procesos[i].tiempo_llegada;
        procesos[i].tiempo_espera  = procesos[i].tiempo_retorno - procesos[i].rafaga_total;

        suma_retorno   += procesos[i].tiempo_retorno;
        suma_espera    += procesos[i].tiempo_espera;
        suma_respuesta += procesos[i].tiempo_respuesta;

        printf("%-8s %-8d %-8d %-8d %-10d %-8d %-10d\n",
               procesos[i].nombre,
               procesos[i].tiempo_llegada,
               procesos[i].rafaga_total,
               procesos[i].tiempo_fin,
               procesos[i].tiempo_retorno,
               procesos[i].tiempo_espera,
               procesos[i].tiempo_respuesta);
    }

    printf("\nEspera promedio:    %.2f\n", suma_espera / num_procesos);
    printf("Retorno promedio:   %.2f\n", suma_retorno / num_procesos);
    printf("Respuesta promedio: %.2f\n", suma_respuesta / num_procesos);
}

// Funcion
int main(void) {
    Proceso procesos[MAX_PROCESOS];
    int num_procesos = 0;
    int quantum = 0;

    if (!leer_procesos(procesos, &num_procesos, &quantum)) {
        return 1;
    }

    simular_round_robin(procesos, num_procesos, quantum);
    mostrar_metricas(procesos, num_procesos);

    return 0;
}























