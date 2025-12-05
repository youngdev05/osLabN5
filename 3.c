#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Использование: %s <имя_файла>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "w");
    if (fp == NULL) {
        perror("Ошибка открытия файла для записи");
        return 1;
    }

    printf("Введите текст (Ctrl+D для завершения):\n");
    int c;
    while ((c = getchar()) != EOF) {
        if (fputc(c, fp) == EOF) {
            perror("Ошибка записи в файл");
            fclose(fp);
            return 1;
        }
    }

    if (fclose(fp) != 0) {
        perror("Ошибка закрытия файла");
        return 1;
    }

    printf("Данные записаны в файл %s.\n", argv[1]);
    return 0;
}
