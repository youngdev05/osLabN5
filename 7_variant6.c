#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <string.h>
#include <unistd.h>

void search_files(const char *dir_path, long min_size, long max_size, 
                  FILE *output, int *file_count, int *found_count) {
    DIR *dir = opendir(dir_path);
    if (dir == NULL) {
        printf("Не удалось открыть каталог: %s\n", dir_path);
        return;
    }
    
    struct dirent *entry;
    char full_path[1024];
    
    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }
        
        snprintf(full_path, sizeof(full_path), "%s/%s", dir_path, entry->d_name);
        
        struct stat file_stat;
        if (stat(full_path, &file_stat) == -1) {
            continue;
        }
        
        (*file_count)++;
        
        if (S_ISREG(file_stat.st_mode)) {
            long size = file_stat.st_size;
            
            if (size >= min_size && size <= max_size) {
                (*found_count)++;
                fprintf(output, "%s, %s, %ld байт\n", 
                       full_path, entry->d_name, size);
                printf("Найден файл: %s (%ld байт)\n", full_path, size);
            }
        }
        else if (S_ISDIR(file_stat.st_mode)) {
            search_files(full_path, min_size, max_size, output, file_count, found_count);
        }
    }
    
    closedir(dir);
}

int main(int argc, char *argv[]) {
    if (argc != 5) {
        printf("Использование: %s <каталог> <min_размер> <max_размер> <выходной_файл>\n", argv[0]);
        return 1;
    }
    
    char *dir_path = argv[1];
    long min_size = atol(argv[2]);
    long max_size = atol(argv[3]);
    char *output_file = argv[4];
    
    if (min_size < 0 || max_size < 0 || min_size > max_size) {
        printf("Неверный диапазон размеров.\n");
        return 1;
    }
    
    FILE *output = fopen(output_file, "w");
    if (output == NULL) {
        printf("Не удалось открыть выходной файл.\n");
        return 1;
    }
    
    fprintf(output, "Результаты поиска файлов размером от %ld до %ld байт в каталоге %s:\n", 
            min_size, max_size, dir_path);
    
    int file_count = 0;
    int found_count = 0;
    
    printf("Начинаем поиск файлов...\n");
    search_files(dir_path, min_size, max_size, output, &file_count, &found_count);
    
    fprintf(output, "\nИтого: найдено %d файлов из %d просмотренных.\n", found_count, file_count);
    fclose(output);
    
    printf("\nПоиск завершен.\n");
    printf("Просмотрено файлов: %d\n", file_count);
    printf("Найдено подходящих файлов: %d\n", found_count);
    printf("Результаты сохранены в файл: %s\n", output_file);
    
    return 0;
}
