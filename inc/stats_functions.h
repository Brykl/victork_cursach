#ifndef STATS_FUNCTIONS_H
#define STATS_FUNCTIONS_H

#include "parse_csv.h"


typedef struct {
    const char *month_name;
    float average_month_voltage;
    int max_month_voltage;
    int min_month_voltage;
} MonthReportData;




float get_average_month_voltage(SensorData *data, int records_count, int number_of_month);
int get_min_month_voltage(SensorData *data, int records_count, int number_of_month);
int get_max_month_voltage(SensorData *data, int records_count, int number_of_month);
int print_month_stats(SensorData *data, int records_count);
int print_year_stats(void);

#endif
