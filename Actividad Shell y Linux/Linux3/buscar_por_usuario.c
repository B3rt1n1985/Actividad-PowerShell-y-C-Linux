#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <string.h>
#include <pwd.h>
#include <unistd.h>
#include <errno.h>
#include <ctype.h>

#define MAX_PATH 4096

// Función para mostrar información de un usuario
void mostrar_info_usuario(uid_t uid) {
    struct passwd *pwd = getpwuid(uid);
    if (pwd != NULL) {
        printf("  Usuario: %s\n", pwd->pw_name);
        printf("  UID: %d\n", pwd->pw_uid);
        printf("  GID: %d\n", pwd->pw_gid);
        printf("  Directorio home: %s\n", pwd->pw_dir);
        printf("  Shell: %s\n", pwd->pw_shell);
    } else {
        printf("  UID: %d (usuario no encontrado en /etc/passwd)\n", uid);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Uso: %s <directorio> <UID|nombre_usuario>\n", argv[0]);
        printf("Ejemplos:\n");
        printf("  %s /home 1000           (busca por UID)\n", argv[0]);
        printf("  %s /etc root            (busca por nombre de usuario)\n", argv[0]);
        printf("  %s /var/log 0           (archivos de root)\n", argv[0]);
        printf("\nPara conocer tu UID actual: id -u\n");
        return 1;
    }

    char *dir_path = argv[1];
    char *usuario_input = argv[2];
    uid_t target_uid;
    
    // Determinar si el input es numérico (UID) o nombre de usuario
    int es_numerico = 1;
    for (int i = 0; usuario_input[i] != '\0'; i++) {
        if (!isdigit(usuario_input[i])) {
            es_numerico = 0;
            break;
        }
    }
    
    if (es_numerico) {
        // Input es un UID numérico
        target_uid = (uid_t)atoi(usuario_input);
    } else {
        // Input es un nombre de usuario, buscar su UID
        struct passwd *pwd = getpwnam(usuario_input);
        if (pwd == NULL) {
            printf("Error: Usuario '%s' no encontrado\n", usuario_input);
            printf("Usuarios disponibles en el sistema:\n");
            printf("  root (UID: 0)\n");
            printf("  Para ver todos: getent passwd | cut -d: -f1\n");
            return 1;
        }
        target_uid = pwd->pw_uid;
    }
    
    // Mostrar información del usuario buscado
    printf("BUSQUEDA DE ARCHIVOS POR PROPIETARIO\n");
    printf("====================================\n");
    printf("Directorio: %s\n", dir_path);
    printf("Propietario buscado:\n");
    mostrar_info_usuario(target_uid);
    printf("\n");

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
    
    printf("%-50s %-20s %-15s\n", "NOMBRE", "PROPIETARIO", "TAMAÑO (bytes)");
    printf("--------------------------------------------------------------\n");

    while ((entry = readdir(dir)) != NULL) {
        // Ignorar directorios especiales
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        // Construir la ruta completa
        snprintf(path, sizeof(path), "%s/%s", dir_path, entry->d_name);
        
        // Obtener información del archivo
        if (stat(path, &file_stat) == 0) {
            // Verificar si el archivo pertenece al usuario objetivo
            if (file_stat.st_uid == target_uid) {
                // Obtener nombre del propietario
                struct passwd *owner_pwd = getpwuid(file_stat.st_uid);
                char owner_name[50];
                
                if (owner_pwd != NULL) {
                    snprintf(owner_name, sizeof(owner_name), "%s", owner_pwd->pw_name);
                } else {
                    snprintf(owner_name, sizeof(owner_name), "UID:%d", (int)file_stat.st_uid);
                }
                
                printf("%-50s %-20s %-15ld\n", 
                       entry->d_name, 
                       owner_name, 
                       (long)file_stat.st_size);
                
                encontrados++;
                total_tamano += file_stat.st_size;
            }
        }
    }

    closedir(dir);
    
    printf("--------------------------------------------------------------\n");
    if (encontrados == 0) {
        printf("\nNo se encontraron archivos propiedad del usuario especificado.\n");
    } else {
        printf("\nRESULTADOS:\n");
        printf("  - Archivos encontrados: %d\n", encontrados);
        printf("  - Tamaño total: %ld bytes (%.2f KB, %.2f MB)\n", 
               total_tamano, 
               total_tamano / 1024.0, 
               total_tamano / (1024.0 * 1024.0));
        
        // Mostrar información del usuario actual para comparación
        printf("\nInformación del usuario actual:\n");
        mostrar_info_usuario(getuid());
    }

    return 0;
}