#include "stats_functions.h"

#include <stdio.h>

#define COUNT_OF_MONTHS 12

const char * const MonthNames[] = {
    "Январь",
    "Февраль",
    "Март",
    "Апрель",
    "Май",
    "Июнь",
    "Июль",
    "Август",
    "Сентябрь",
    "Октябрь",
    "Ноябрь",
    "Декабрь"
};

const char * const MonthPadding[] = {
    "  ", // Январь
    " ",  // Февраль
    "    ", // Март
    "  ",  // Апрель
    "     ", // Май
    "    ", // Июнь
    "    ", // Июль
    "  ",  // Август
    "",    // Сентябрь
    " ",  // Октябрь
    "  ",  // Ноябрь
    " "   // Декабрь
};


float get_average_month_voltage(SensorData *data, int records_count, int number_of_month) {
    int sum = 0;
    int count = 0;

    for (int i = 0; i < records_count; i++) {
        if (data[i].month == number_of_month) {
            count += 1;
            sum += data[i].value;
        }
    }

    if (count == 0) {
        return 0;
    }

    return (float)sum / count;
}


int get_min_month_voltage(SensorData *data, int records_count, int number_of_month) {
    int min = 0;

    for (int i = 0; i < records_count; i++) {
        if (data[i].month == number_of_month && min > data[i].value) {
            min = data[i].value;
        }
    }

    return min;
}

int get_max_month_voltage(SensorData *data, int records_count, int number_of_month) {
   int max = 0;

    for (int i = 0; i < records_count; i++) {
        if (data[i].month == number_of_month && max < data[i].value) {
            max = data[i].value;
        }
    }
    
    return max;
}

int get_month_stats(SensorData *data, int records_count, MonthReportData *month_reports) {
    for (int i = 0; i < COUNT_OF_MONTHS; i++) {
        int month = i + 1;

        month_reports[i].month_name = MonthNames[i];
        month_reports[i].average_month_voltage =
            get_average_month_voltage(data, records_count, month);
        month_reports[i].min_month_voltage =
            get_min_month_voltage(data, records_count, month);
        month_reports[i].max_month_voltage =
            get_max_month_voltage(data, records_count, month);
    }

    return 0;
}


int print_month_stats(SensorData *data, int records_count) {
    MonthReportData month_reports[COUNT_OF_MONTHS];
    get_month_stats(data, records_count, month_reports);
    printf("----------------------------------------------------------\n");
printf("| %-9s | %10s | %10s | %10s |\n",
       "Month", "Avg Val", "Min Val", "Max Val");
printf("----------------------------------------------------------\n");

for (int i = 0; i < COUNT_OF_MONTHS; i++) {
    printf("| %s%s | %10.2f | %10d | %10d |\n",
           month_reports[i].month_name,
           MonthPadding[i],
           month_reports[i].average_month_voltage,
           month_reports[i].min_month_voltage,
           month_reports[i].max_month_voltage);
}

printf("----------------------------------------------------------\n");



    
    return 0;
}


int print_year_stats(void) {
    return 0;
}
