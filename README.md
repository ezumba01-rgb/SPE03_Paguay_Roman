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

##Ejecución 2 Ejemplo propio resuelto

roman@SistemasOperativos:~/SPE03_Paguay_Roman$ ./round_robin
Ingrese el numero de procesos (1-10): 6
Ingrese el quantum (q): 3
Proceso 1 (nombre llegada rafaga): P1 0 5
Proceso 2 (nombre llegada rafaga): P2 1 3
Proceso 3 (nombre llegada rafaga): P3 2 4
Proceso 4 (nombre llegada rafaga): P4 4 7
Proceso 5 (nombre llegada rafaga): P5 6 3
Proceso 6 (nombre llegada rafaga): P6 8 2

Gantt: P1[0-3] P2[3-6] P3[6-9] P1[9-11] P4[11-14] P5[14-17] P6[17-19] P3[19-20] P4[20-23] P4[23-24]

Proceso  Llegada  Rafaga   Fin      Retorno    Espera   Respuesta
P1       0        5        11       11         6        0
P2       1        3        6        5          2        2
P3       2        4        20       18         14       4
P4       4        7        24       20         13       7
P5       6        3        17       11         8        8
P6       8        2        19       11         9        9

Espera promedio:    8.67
Retorno promedio:   12.67
Respuesta promedio: 5.00

##Ejecucion 3 Ejemplo común

roman@SistemasOperativos:~/SPE03_Paguay_Roman$ ./round_robin
Ingrese el numero de procesos (1-10): 5
Ingrese el quantum (q): 3
Proceso 1 (nombre llegada rafaga): P1 0 6
Proceso 2 (nombre llegada rafaga): P2 2 2
Proceso 3 (nombre llegada rafaga): P3 3 8
Proceso 4 (nombre llegada rafaga): P4 5 3
Proceso 5 (nombre llegada rafaga): P5 7 4

Gantt: P1[0-3] P2[3-5] P3[5-8] P1[8-11] P4[11-14] P5[14-17] P3[17-20] P5[20-21] P3[21-23]

Proceso  Llegada  Rafaga   Fin      Retorno    Espera   Respuesta
P1       0        6        11       11         5        0
P2       2        2        5        3          1        1
P3       3        8        23       20         12       2
P4       5        3        14       9          6        6
P5       7        4        21       14         10       7

Espera promedio:    6.80
Retorno promedio:   11.40
Respuesta promedio: 3.20
