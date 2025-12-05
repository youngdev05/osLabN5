#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Использование: %s <имя_файла> <N>\n", argv[0]);
        printf("N=0 - вывод всего файла\n");
        printf("N>0 - вывод по N строк с паузой\n");
        return 1;
    }
    
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Ошибка открытия файла для чтения.\n");
        return 1;
    }
    
    int n = atoi(argv[2]);
    int lines = 0;
    int ch;
    
    if (n == 0) {
        while ((ch = fgetc(file)) != EOF) {
            putchar(ch);
        }
    } else {
        printf("Нажмите любую клавишу для продолжения...\n");
        getchar();
        
        while ((ch = fgetc(file)) != EOF) {
            putchar(ch);
            if (ch == '\n') {
                lines++;
                if (lines % n == 0) {
                    printf("\nНажмите любую клавишу для продолжения\n");
                    getchar();
                }
            }
        }
    }
    
    if (fclose(file) != 0) {
        printf("Ошибка закрытия файла.\n");
        return 1;
    }
    
    printf("\nКонец файла.\n");
    return 0;
}
