#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Использование: %s <исходный_файл> <целевой_файл>\n", argv[0]);
        return 1;
    }
    
    FILE *source = fopen(argv[1], "r");
    if (source == NULL) {
        printf("Ошибка открытия исходного файла.\n");
        return 1;
    }
    
    FILE *dest = fopen(argv[2], "w");
    if (dest == NULL) {
        printf("Ошибка открытия целевого файла.\n");
        fclose(source);
        return 1;
    }
    
    int ch;
    while ((ch = fgetc(source)) != EOF) {
        fputc(ch, dest);
    }
    
    fclose(source);
    fclose(dest);
    
    struct stat st;
    if (stat(argv[1], &st) == 0) {
        chmod(argv[2], st.st_mode);
        printf("Права доступа скопированы.\n");
    }
    
    printf("Файл успешно скопирован.\n");
    return 0;
}
