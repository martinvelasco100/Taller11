#ifndef BIBLIOTECA_H
#define BIBLIOTECA_H

#define MAX_LIBROS 10

typedef struct {
    char nombre[50];
    char nacionalidad[30];
} Autor;


typedef struct {
    int anioPublicacion;
    int cantidad;
} InfoPublicacion;

typedef struct {
    int id;
    char titulo[100];
    Autor autor;
    InfoPublicacion info;
    char estado[12]; 
    int activo;      
} Libro;


extern Libro libros[MAX_LIBROS];
extern int contador;


void registrarLibro();
void mostrarLibros();
void buscarLibro();
void actualizarEstado();
void eliminarLibro();
int idExiste(int id);

#endif
