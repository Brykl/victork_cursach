#include "parse_csv.h"

#include <stdio.h>
#define COUNT_NUMBERS_OF_YEAR 4
#define COUNT_NUMBERS_OF_MONTH 2 
#define COUNT_NUMBERS_OF_DAY 2
#define COUNT_NUMBERS_OF_HOUR 2
#define COUNT_NUMBERS_OF_MINUTE 2
#define COUNT_NUMBERS_OF_VALUE 3

enum {
    CSV_ERROR = -1,
    CSV_LINE_SIZE = 256
};

int read_csv(const char *filename, SensorData *data, int max_records) {
    if (filename == NULL || data == NULL || max_records <= 0) {
        fprintf(stderr, "Некорректные параметры чтения CSV.\n");
        return CSV_ERROR;
    }

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Не удалось открыть файл: %s\n", filename);
        return CSV_ERROR;
    }

    char line[CSV_LINE_SIZE];
    int records_count = 0;
    int bad_records_count = 0;
    // int line_number = 0;

    while (records_count < max_records && fgets(line, sizeof(line), file) != NULL) { 
        int year, month, day, hour, minute, value;
        int parsed = sscanf(line, "%d;%d;%d;%d;%d;%d", &year, &month, &day, &hour, &minute, &value);

        if (parsed == 6 && value >= -99 && value <= 99) {
        data[records_count].year = year;
        data[records_count].month = month;
        data[records_count].day = day;
        data[records_count].hour = hour;
        data[records_count].minute = minute;
        data[records_count].value = value;

        records_count++;
        } else {
            bad_records_count++;
        }
    }
    (void)line;

    if (ferror(file)) {
        fprintf(stderr, "Ошибка чтения файла: %s\n", filename);
        fclose(file);
        return CSV_ERROR;
    }

    fclose(file);

    printf("Количество битых строчек: %d\n", bad_records_count);

    return records_count;
}
