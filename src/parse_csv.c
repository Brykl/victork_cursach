#include "parse_csv.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    CSV_OK = 0,
    CSV_ERROR = -1,
    CSV_FIELDS_COUNT = 6,
    CSV_LINE_SIZE = 256,
    CSV_MAX_PRINTED_ERRORS = 10
};

static int parse_line(const char *line, SensorData *row) {
    int fields[CSV_FIELDS_COUNT];
    const char *cursor = line;

    for (int i = 0; i < CSV_FIELDS_COUNT; i++) {
        char *end = NULL;
        long value = strtol(cursor, &end, 10);

        if (cursor == end) {
            return CSV_ERROR;
        }

        fields[i] = (int)value;

        if (i < CSV_FIELDS_COUNT - 1) {
            if (*end != ';') {
                return CSV_ERROR;
            }
            cursor = end + 1;
        } else {
            while (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r') {
                end++;
            }

            if (*end != '\0') {
                return CSV_ERROR;
            }
        }
    }

    if (fields[1] < 1 || fields[1] > 12 ||
        fields[2] < 1 || fields[2] > 31 ||
        fields[3] < 0 || fields[3] > 23 ||
        fields[4] < 0 || fields[4] > 59) {
        return CSV_ERROR;
    }

    row->year = fields[0];
    row->month = fields[1];
    row->day = fields[2];
    row->hour = fields[3];
    row->minute = fields[4];
    row->value = fields[5];

    return CSV_OK;
}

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
    int line_number = 0;
    int skipped_count = 0;
    int printed_errors = 0;

    while (records_count < max_records && fgets(line, sizeof(line), file) != NULL) {
        SensorData row;
        line_number++;

        if (strchr(line, '\n') == NULL && !feof(file)) {
            int ch;
            while ((ch = fgetc(file)) != '\n' && ch != EOF) {
            }
            if (printed_errors < CSV_MAX_PRINTED_ERRORS) {
                fprintf(stderr, "Некорректная строка %d: слишком длинная.\n", line_number);
                printed_errors++;
            }
            skipped_count++;
            continue;
        }

        if (parse_line(line, &row) != CSV_OK) {
            if (printed_errors < CSV_MAX_PRINTED_ERRORS) {
                fprintf(stderr, "Некорректная строка %d: %s", line_number, line);
                printed_errors++;
            }
            skipped_count++;
            continue;
        }

        data[records_count] = row;
        records_count++;
    }

    if (ferror(file)) {
        fprintf(stderr, "Ошибка чтения файла: %s\n", filename);
        fclose(file);
        return CSV_ERROR;
    }

    if (records_count == max_records && fgets(line, sizeof(line), file) != NULL) {
        fprintf(stderr, "Достигнут лимит записей: %d. Остальные строки не прочитаны.\n", max_records);
    }

    fclose(file);

    if (skipped_count > printed_errors) {
        fprintf(stderr, "Всего пропущено некорректных строк: %d.\n", skipped_count);
    }

    return records_count;
}
