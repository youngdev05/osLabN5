#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>

int main(int argc, char *argv[]) {
    DIR *dir;
    struct dirent *entry;
    
    printf("Содержимое текущего каталога:\n");
    
    dir = opendir(".");
    if (dir == NULL) {
        printf("Ошибка открытия текущего каталога.\n");
        return 1;
    }
    
    while ((entry = readdir(dir)) != NULL) {
        printf("%s\n", entry->d_name);
    }
    
    closedir(dir);
    printf("\n");
    
    if (argc > 1) {
        printf("Содержимое каталога '%s':\n", argv[1]);
        
        dir = opendir(argv[1]);
        if (dir == NULL) {
            printf("Ошибка открытия каталога '%s'.\n", argv[1]);
            return 1;
        }
        
        while ((entry = readdir(dir)) != NULL) {
            printf("%s\n", entry->d_name);
        }
        
        closedir(dir);
    }
    
    return 0;
}
