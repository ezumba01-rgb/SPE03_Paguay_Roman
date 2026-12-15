##Ejecución 1 Ejemplo modelo


roman@SistemasOperativos:~/SPE03_Paguay_Roman$ ./round_robin
Ingrese el numero de procesos (1-10): 4
Ingrese el quantum (q): 3
Proceso 1 (nombre llegada rafaga): P1 0 7
Proceso 2 (nombre llegada rafaga): P2 2 4
Proceso 3 (nombre llegada rafaga): P3 4 1
Proceso 4 (nombre llegada rafaga): P4 5 4

Gantt: P1[0-3] P2[3-6] P1[6-9] P3[9-10] P4[10-13] P2[13-14] P1[14-15] P4[15-16]

Proceso  Llegada  Rafaga   Fin      Retorno    Espera   Respuesta
P1       0        7        15       15         8        0
P2       2        4        14       12         8        1
P3       4        1        10       6          5        5
P4       5        4        16       11         7        5

Espera promedio:    7.00
Retorno promedio:   11.00
Respuesta promedio: 2.75
