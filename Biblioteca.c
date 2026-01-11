#include <stdio.h>
#include <string.h>
#include "biblioteca.h"


Libro libros[MAX_LIBROS];
int contador = 0;

void registrarLibro() {
    if (contador >= MAX_LIBROS) {
        printf("No se pueden agregar más de 10 libros.\n");
        return;
    }

    int id;
    printf("ID del libro: ");
    scanf("%d", &id);

    if (idExiste(id)) {
        printf("El ID ya existe.\n");
        return;
    }

    libros[contador].id = id;
    getchar();

    printf("Título: ");
    fgets(libros[contador].titulo, 100, stdin);
    libros[contador].titulo[strcspn(libros[contador].titulo, "\n")] = '\0';

    printf("Autor: ");
    fgets(libros[contador].autor.nombre, 50, stdin);
    libros[contador].autor.nombre[strcspn(libros[contador].autor.nombre, "\n")] = '\0';

    printf("Nacionalidad: ");
    fgets(libros[contador].autor.nacionalidad, 30, stdin);
    libros[contador].autor.nacionalidad[strcspn(libros[contador].autor.nacionalidad, "\n")] = '\0';

    printf("Año de publicación: ");
    scanf("%d", &libros[contador].info.anioPublicacion);

    printf("Cantidad de libros: ");
    scanf("%d", &libros[contador].info.cantidad);

    strcpy(libros[contador].estado, "Disponible");
    libros[contador].activo = 1;

    contador++;
    printf("✅ Libro registrado correctamente.\n");
}

void mostrarLibros() {

    printf("\nID\tTítulo\tAutor\tAño\tEstado\n");
    printf("-------------------------------------------------\n");

    for (int i = 0; i < contador; i++) {
        if (libros[i].activo) {
            printf("%d\t%s\t%s\t%d\t%s\n",
                   libros[i].id,
                   libros[i].titulo,
                   libros[i].autor.nombre,
                   libros[i].info.anioPublicacion,
                   libros[i].estado);
        }
    }
}

void buscarLibro() {
    int opcion, id;
    char titulo[100];

    printf("Buscar por:\n1. ID\n2. Título\nOpción: ");
    scanf("%d", &opcion);
    getchar();

    for (int i = 0; i < contador; i++) {
        if (!libros[i].activo) continue;

        if (opcion == 1) {
            printf("Ingrese ID: ");
            scanf("%d", &id);
            if (libros[i].id == id) {
                printf("📘 %s | %s | %s | %d | %s\n",
                       libros[i].titulo,
                       libros[i].autor.nombre,
                       libros[i].autor.nacionalidad,
                       libros[i].info.anioPublicacion,
                       libros[i].estado);
                return;
            }
        } else if (opcion == 2) {
            printf("Ingrese título: ");
            fgets(titulo, 100, stdin);
            titulo[strcspn(titulo, "\n")] = '\0';

            if (strcmp(libros[i].titulo, titulo) == 0) {
                printf("📘 %s | %s | %s | %d | %s\n",
                       libros[i].titulo,
                       libros[i].autor.nombre,
                       libros[i].autor.nacionalidad,
                       libros[i].info.anioPublicacion,
                       libros[i].estado);
                return;
            }
        }
    }

    printf("Libro no encontrado.\n");
}

void actualizarEstado() {
    int id;
    printf("Ingrese ID del libro: ");
    scanf("%d", &id);

    for (int i = 0; i < contador; i++) {
        if (libros[i].activo && libros[i].id == id) {
            if (strcmp(libros[i].estado, "Disponible") == 0)
                strcpy(libros[i].estado, "Prestado");
            else
                strcpy(libros[i].estado, "Disponible");

            printf("✅ Estado actualizado.\n");
            return;
        }
    }

    printf(" Libro no encontrado.\n");
}

void eliminarLibro() {
    int id;
    printf("Ingrese ID a eliminar: ");
    scanf("%d", &id);

    for (int i = 0; i < contador; i++) {
        if (libros[i].activo && libros[i].id == id) {
            libros[i].activo = 0;
            printf("🗑️ Libro eliminado correctamente.\n");
            return;
        }
    }

    printf("Libro no encontrado.\n");
}

int idExiste(int id) {
    for (int i = 0; i < contador; i++) {
        if (libros[i].id == id && libros[i].activo)
            return 1;
    }
    return 0;
}
