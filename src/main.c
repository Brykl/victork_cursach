#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "parse_csv.h"
#include "stats_functions.h"

#define MAX_RECORDS_FOR_ONE_YEAR 1100000
#define COUNT_OF_FLAGS 3
#define COUNT_OF_FLAGS_WITH_VALUE 2
#define INDEX_OF_FLAG_H 0
#define INDEX_OF_FLAG_F 1
#define INDEX_OF_FLAG_M 2

// first flag is h - get help list
// second flag is f - define path to file (definitely required) 
//      example -f example.csv
// third flag is m - get report for a specific month (optional)
//      example -m 1
const char FLAGS[COUNT_OF_FLAGS + COUNT_OF_FLAGS_WITH_VALUE] = "hf:m:";



void print_usage() {
    printf("Использование: report_tool [OPTIONS]\n\n");
    printf("Доступные ключи:\n");
    printf("  -h                Описание функционала приложения. Список ключей,\n");
    printf("                    которые обрабатывает данное приложение и их назначение.\n");
    printf("  -f <filename.csv> Входной файл CSV для обработки.\n");
    printf("  -m <номер месяца> Если задан данный ключ, то выводится только\n");
    printf("                    статистика за указанный месяц (1-12).\n");
}

void handleFlags (int argc, char **argv, int *flags, char **filename, int *month) {
    int opt;
    
    while ((opt = getopt(argc, argv, FLAGS)) != -1) {
        switch (opt)
        {
        case 'h':
            flags[0] = 1;
            break;
        case 'f':
            flags[1] = 1;
            *filename = optarg;
            break;
        case 'm':
            flags[2] = 1;
            *month = atoi(optarg);
            break;
        
        default:
            break;
        }
    }
}

int main(int argc, char *argv[]) {

    int records_count = 0;

    int flags[COUNT_OF_FLAGS];
    char *filename = NULL;
    int month = 0;
    int i = 0;
    while (i < COUNT_OF_FLAGS) {
        flags[i] = 0;
        i++;
    }

    handleFlags(argc, argv, flags, &filename, &month);

    int flag_h = flags[INDEX_OF_FLAG_H];
    int flag_f = flags[INDEX_OF_FLAG_F];
    int flag_m = flags[INDEX_OF_FLAG_M];

    if (flag_h == 1 || (flag_h != 1 && flag_f != 1 && flag_m != 1)) {
        print_usage();
        return 0;
    }

    switch (flag_f)
    {
    case 1: {
        SensorData *report_data = calloc(MAX_RECORDS_FOR_ONE_YEAR, sizeof(SensorData));
        if (report_data == NULL) {
            printf("Не удалось выделить память для данных отчета.\n");
            return 1;
        }

        records_count = read_csv(filename, report_data, MAX_RECORDS_FOR_ONE_YEAR);


        // //TEST 
        // printf("records_count = %d\n", records_count);

        // for (int i = 0; i < records_count && i < 10; i++) {
        //     printf("%d;%d;%d;%d;%d;%d\n",
        //     report_data[i].year,
        //     report_data[i].month,
        //     report_data[i].day,
        //     report_data[i].hour,
        //     report_data[i].minute,
        //     report_data[i].value);
        // }
        // // END test

        if (records_count < 0) {
            printf("Ошибка парсера csv. выход из программы с кодом 1\n");
            free(report_data);
            return 1;
        }

        printf("Прочитано корректных записей: %d\n", records_count);

        // TODO:
        // написать настоящие функции вывода
        int result = flag_m ? print_month_stats() : print_year_stats();
        (void)result;

        free(report_data);
        break;
    }
    default:
        printf("Флаг f не найден, укажите корректный путь к csv файлу.\n");
        printf("Пример использования ./cli -f example.csv\n");
        return 1;
    }

    return 0;
}
