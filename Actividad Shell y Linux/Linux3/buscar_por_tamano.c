#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <ctype.h>

#define MAX_PATH 4096

// Función para verificar si un string es numérico
int es_numerico(const char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isdigit(str[i])) {
            return 0;
        }
    }
    return 1;
}

// Función para convertir con sufijo (K, M, G)
long convertir_tamano(const char *str) {
    long valor;
    char sufijo;
    
    if (sscanf(str, "%ld%c", &valor, &sufijo) == 2) {
        switch (toupper(sufijo)) {
            case 'K': return valor * 1024;
            case 'M': return valor * 1024 * 1024;
            case 'G': return valor * 1024 * 1024 * 1024;
            default: return valor;
        }
    }
    
    return atol(str);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Uso: %s <directorio> <tamaño_min> <tamaño_max>\n", argv[0]);
        printf("Ejemplos:\n");
        printf("  %s /home/usuario 1024 1048576\n", argv[0]);
        printf("  %s /etc 1K 1M           (K=KB, M=MB, G=GB)\n", argv[0]);
        printf("  %s . 0 1000             (archivos de 0 a 1000 bytes)\n", argv[0]);
        return 1;
    }

    char *dir_path = argv[1];
    long min_size = convertir_tamano(argv[2]);
    long max_size = convertir_tamano(argv[3]);
    
    if (min_size < 0 || max_size < 0) {
        printf("Error: Los tamaños no pueden ser negativos\n");
        return 1;
    }
    
    if (min_size > max_size) {
        printf("Error: El tamaño mínimo no puede ser mayor que el máximo\n");
        return 1;
    }

    DIR *dir = opendir(dir_path);
    if (dir == NULL) {
        printf("Error: No se puede abrir el directorio '%s': %s\n", dir_path, strerror(errno));
        return 1;
    }

    struct dirent *entry;
    struct stat file_stat;
    char path[MAX_PATH];
    int encontrados = 0;
    long total_tamano = 0;
    
    printf("BUSQUEDA DE ARCHIVOS POR TAMAÑO\n");
    printf("================================\n");
    printf("Directorio: %s\n", dir_path);
    printf("Rango de tamaño: %ld - %ld bytes\n", min_size, max_size);
    if (max_size >= 1024) {
        printf("              (%.2f KB - %.2f KB)\n", 
               min_size / 1024.0, max_size / 1024.0);
    }
    if (max_size >= 1024 * 1024) {
        printf("              (%.2f MB - %.2f MB)\n", 
               min_size / (1024.0 * 1024.0), max_size / (1024.0 * 1024.0));
    }
    printf("\n");
    printf("%-50s %-15s %-10s\n", "NOMBRE", "TAMAÑO (bytes)", "TAMAÑO (KB)");
    printf("------------------------------------------------------------------------\n");

    while ((entry = readdir(dir)) != NULL) {
        // Ignorar directorios especiales
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        // Construir la ruta completa
        snprintf(path, sizeof(path), "%s/%s", dir_path, entry->d_name);
        
        // Obtener información del archivo
        if (stat(path, &file_stat) == 0) {
            // Verificar que es un archivo regular
            if (S_ISREG(file_stat.st_mode)) {
                long file_size = (long)file_stat.st_size;
                
                // Verificar si el tamaño está en el rango especificado
                if (file_size >= min_size && file_size <= max_size) {
                    printf("%-50s %-15ld %-10.2f\n", 
                           entry->d_name, 
                           file_size, 
                           file_size / 1024.0);
                    encontrados++;
                    total_tamano += file_size;
                }
            }
        }
    }

    closedir(dir);
    
    printf("------------------------------------------------------------------------\n");
    if (encontrados == 0) {
        printf("\nNo se encontraron archivos en el rango especificado.\n");
    } else {
        printf("\nRESULTADOS:\n");
        printf("  - Archivos encontrados: %d\n", encontrados);
        printf("  - Tamaño total: %ld bytes (%.2f KB, %.2f MB)\n", 
               total_tamano, 
               total_tamano / 1024.0, 
               total_tamano / (1024.0 * 1024.0));
        printf("  - Tamaño promedio: %.2f bytes\n", (double)total_tamano / encontrados);
    }

    return 0;
}