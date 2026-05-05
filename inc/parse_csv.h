#ifndef PARSE_CSV_H
#define PARSE_CSV_H

typedef struct {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int value;
} SensorData;

/* Returns number of parsed records, or -1 on file/read errors. */
int read_csv(const char *filename, SensorData *data, int max_records);

#endif
