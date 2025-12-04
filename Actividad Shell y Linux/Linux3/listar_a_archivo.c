#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

#define MAX_PATH 4096
#define OUTPUT_FILE "listado_archivos.txt"

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Uso: %s <directorio>\n", argv[0]);
        printf("Ejemplo: %s /home/usuario\n", argv[0]);
        return 1;
    }

    DIR *dir = opendir(argv[1]);
    if (dir == NULL) {
        printf("Error: No se puede abrir el directorio '%s': %s\n", argv[1], strerror(errno));
        return 1;
    }

    // Abrir archivo de salida
    FILE *output = fopen(OUTPUT_FILE, "w");
    if (output == NULL) {
        printf("Error: No se puede crear el archivo '%s': %s\n", OUTPUT_FILE, strerror(errno));
        closedir(dir);
        return 1;
    }

    struct dirent *entry;
    struct stat file_stat;
    char path[MAX_PATH];
    int total_archivos = 0;
    long total_tamano = 0;
    
    // Escribir encabezado en el archivo
    fprintf(output, "LISTADO DE ARCHIVOS EN EL DIRECTORIO: %s\n", argv[1]);
    fprintf(output, "Fecha de generación: %s", ctime(&(time_t){time(NULL)}));
    fprintf(output, "================================================================================\n");
    fprintf(output, "%-50s %-15s %-30s\n", "NOMBRE", "TAMAÑO (bytes)", "ÚLTIMA MODIFICACIÓN");
    fprintf(output, "--------------------------------------------------------------------------------\n");

    while ((entry = readdir(dir)) != NULL) {
        // Construir la ruta completa del archivo
        snprintf(path, sizeof(path), "%s/%s", argv[1], entry->d_name);
        
        // Obtener información del archivo
        if (stat(path, &file_stat) == 0) {
            // Verificar que es un archivo regular (no directorio, no enlace simbólico)
            if (S_ISREG(file_stat.st_mode)) {
                // Convertir tiempo a formato legible
                char time_str[30];
                struct tm *tm_info = localtime(&file_stat.st_mtime);
                strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm_info);
                
                // Escribir en el archivo
                fprintf(output, "%-50s %-15ld %-30s\n", 
                       entry->d_name, 
                       (long)file_stat.st_size, 
                       time_str);
                
                total_archivos++;
                total_tamano += file_stat.st_size;
            }
        }
    }

    // Escribir resumen
    fprintf(output, "================================================================================\n");
    fprintf(output, "RESUMEN:\n");
    fprintf(output, "  - Total de archivos: %d\n", total_archivos);
    fprintf(output, "  - Tamaño total: %ld bytes (%.2f KB, %.2f MB)\n", 
            total_tamano, 
            total_tamano / 1024.0, 
            total_tamano / (1024.0 * 1024.0));
    fprintf(output, "  - Archivo generado: %s\n", OUTPUT_FILE);

    // Cerrar archivos
    fclose(output);
    closedir(dir);
    
    // Mostrar mensaje en consola
    printf("Se ha creado el archivo '%s' con información de %d archivos.\n", 
           OUTPUT_FILE, total_archivos);
    printf("Tamaño total: %ld bytes\n", total_tamano);
    
    return 0;
}