# SPE04 - Comunicación entre Procesos (IPC) con Memoria Compartida POSIX

Práctica guiada de la asignatura **Sistemas Operativos (ITID452)** en la que se implementan dos programas en C (`emisor.c` y `receptor.c`) comunicándose mediante memoria compartida POSIX (`/dev/shm`), sin `fork()`, mutex ni semáforos.

## Archivos
- `comun.h`: Define el nombre del segmento compartido (`/ipc_practica_clase`), el tamaño del búfer (`256`) y la estructura `DatosCompartidos`.
- `emisor.c`: Crea la memoria compartida, envía el mensaje del usuario, espera la respuesta y elimina el segmento con `shm_unlink()`.
- `receptor.c`: Se conecta a la memoria existente, procesa el mensaje y devuelve la respuesta.

## Compilación
```bash
gcc -Wall -Wextra emisor.c -o emisor -lrt
gcc -Wall -Wextra receptor.c -o receptor -lrt
