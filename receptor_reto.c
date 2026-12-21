#include <ctype.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include "comun.h"

int main(void) {
    int fd = shm_open(NOMBRE_SHM, O_RDWR, 0666);
    if (fd == -1) {
        perror("shm_open (asegurate de ejecutar primero ./emisor)");
        return 1;
    }

    DatosCompartidos *datos = mmap(NULL, sizeof(DatosCompartidos),
                                   PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (datos == MAP_FAILED) {
        perror("mmap");
        close(fd);
        return 1;
    }
    close(fd);

    printf("RECEPTOR: Conectado. Esperando mensaje del emisor...\n");
    fflush(stdout);

    while (datos->estado != 1) {
        usleep(100000);
    }
    printf("RECEPTOR: Mensaje recibido: \"%s\"\n", datos->mensaje);

    char original[TAM_MSG];
    strncpy(original, datos->mensaje, TAM_MSG - 1);
    original[TAM_MSG - 1] = '\0';

    char invertido[TAM_MSG];
    size_t len = strlen(original);
    for (size_t i = 0; i < len; i++) {
        invertido[i] = original[len - 1 - i];
    }
    invertido[len] = '\0';

    char mayus[TAM_MSG];
    int vocales = 0;
    for (size_t i = 0; i <= len; i++) {
        char c = (char)toupper((unsigned char)original[i]);
        if (c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U') {
            vocales++;
        }
        mayus[i] = c;
    }

    char cesar[TAM_MSG];
    for (size_t i = 0; i <= len; i++) {
        char c = original[i];
        if (c >= 'a' && c <= 'z') {
            cesar[i] = (char)('a' + (c - 'a' + 1) % 26);
        } else if (c >= 'A' && c <= 'Z') {
            cesar[i] = (char)('A' + (c - 'A' + 1) % 26);
        } else {
            cesar[i] = c;
        }
    }

    snprintf(datos->mensaje, TAM_MSG,
             "\n  [A] Invertido: %.60s\n  [B] Vocales: %d | %.60s\n  [C] Cesar (+1): %.60s",
             invertido, vocales, mayus, cesar);

    datos->estado = 2;
    printf("RECEPTOR: Respuesta enviada:%s\n", datos->mensaje);

    munmap(datos, sizeof(DatosCompartidos));
    return 0;
}

