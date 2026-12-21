#ifndef COMUN_H
#define COMUN_H
#define NOMBRE_SHM "/ipc_practica_clase"
#define TAM_MSG 256

typedef struct {
int estado;
char mensaje[TAM_MSG];
} DatosCompartidos;

#endif
