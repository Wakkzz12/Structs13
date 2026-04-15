/*
CABELIN, Joaquin Emmanuel
PULIDO, Vicente
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME_EMP "EMPLOYEE.dat"
#define FILE_NAME_WORK_SCHEDULE "WORKSCHEDULE.dat"
#define FILE_NAME_DTR "DTR.dat"


// Structure for storing employee info
typedef struct{
    char employee_id[10];
    char employee_name[50];
} Employee;


// structure for work schedule info
typedef struct{
    char employee_id[10];
    int start_date[3];  // year, month, day
    int end_date[3];    // year, month, day
    int start_time[2];  // hour, minute
    int end_time[2];    // hour, minute
} WorkSchedule;


// structure for daily time records
typedef struct{
    char employee_id[10];
    int record_date[3];  // year, month, day
    int time_in[2];      // hour, minute
    int time_out[2];     // hour, minute
    int late_minutes;
    int undertime_minutes;
} DailyTimeRecord;

// structurw to link everything for an employee
typedef struct{
    Employee employee;
    WorkSchedule *work_schedules;
    DailyTimeRecord *time_records;
    int schedule_count;
    int time_record_count;
    int total_tardiness_minutes;
} EmployeeData;

//function declarations
void read_employee_data(EmployeeData **employees, int *employee_count);
void read_work_schedule_data(EmployeeData *employees, int employee_count);
void read_time_record_data(EmployeeData *employees, int employee_count);
int calculate_time_difference(int hour1, int minute1, int hour2, int minute2);
void calculate_tardiness(EmployeeData *employees, int employee_count);
void display_tardiness_summary(EmployeeData *employees, int employee_count);

int main(){
    EmployeeData *employees; //pointer for all employeee data
    int employee_count; // total number of employee

    read_employee_data(&employees, &employee_count);
    read_work_schedule_data(employees, employee_count);
    read_time_record_data(employees, employee_count);
    calculate_tardiness(employees, employee_count);
    display_tardiness_summary(employees, employee_count);

    //clean up memory we used for each employee
    for (int i = 0; i < employee_count; i++) {
        free(employees[i].work_schedules);
        free(employees[i].time_records);
    }
    free(employees);

    return 0;
}
// calculates the difference between two times in minutes
int calculate_time_difference(int hour1, int minute1, int hour2, int minute2){
    return (hour1 * 60 + minute1) - (hour2 * 60 + minute2);
}
// reads employee data from the file and stores it in memory
void read_employee_data(EmployeeData **employees, int *employee_count){
    FILE *file = fopen(FILE_NAME_EMP, "r");
    if (file == NULL){
        perror("Failed to open employee data file");
        exit(0);
    }

    char line[100];
    *employee_count = 0;
    while (fgets(line, sizeof(line), file)){
        (*employee_count)++;
    }
    rewind(file);

// allocate memory for employees
    *employees = malloc(*employee_count * sizeof(EmployeeData));
    int index = 0;
    while (fgets(line, sizeof(line), file)){
        //instead of strtok we use sscanf
        sscanf(line, "%[^,], %[^\n]", (*employees)[index].employee.employee_id, (*employees)[index].employee.employee_name);
        (*employees)[index].work_schedules = NULL;
        (*employees)[index].time_records = NULL;
        (*employees)[index].schedule_count = 0;
        (*employees)[index].time_record_count = 0;
        (*employees)[index].total_tardiness_minutes = 0;
        index++;
    }
    fclose(file);
}
// reads work schedules and assigns them to the correct employees
void read_work_schedule_data(EmployeeData *employees, int employee_count) {
    FILE *file = fopen(FILE_NAME_WORK_SCHEDULE, "r");
    if (!file) {
        perror("Failed to open work schedule data file");
        exit(EXIT_FAILURE);
    }

    char line[100];
    while (fgets(line, sizeof(line), file)) {
        char employee_id[10];
        int start_date[3], end_date[3];  // year, month, day
        int start_time[2], end_time[2];  // hour, minute

// Read data from the file line
        sscanf(line, "%[^,], %d-%d-%d, %d-%d-%d, %d:%d, %d:%d",
               employee_id, &start_date[0], &start_date[1], &start_date[2],
               &end_date[0], &end_date[1], &end_date[2],
               &start_time[0], &start_time[1],
               &end_time[0], &end_time[1]);

// find the matching employee
        for (int i = 0; i < employee_count; i++) {

     // Add this schedule to their work schedule list
        if (strcmp(employees[i].employee.employee_id, employee_id) == 0) {
                employees[i].schedule_count++;
                employees[i].work_schedules = realloc(employees[i].work_schedules, employees[i].schedule_count * sizeof(WorkSchedule)); // fill the schedule info
                employees[i].work_schedules[employees[i].schedule_count - 1].start_date[0] = start_date[0];
                employees[i].work_schedules[employees[i].schedule_count - 1].start_date[1] = start_date[1];
                employees[i].work_schedules[employees[i].schedule_count - 1].start_date[2] = start_date[2];
                employees[i].work_schedules[employees[i].schedule_count - 1].end_date[0] = end_date[0];
                employees[i].work_schedules[employees[i].schedule_count - 1].end_date[1] = end_date[1];
                employees[i].work_schedules[employees[i].schedule_count - 1].end_date[2] = end_date[2];
                employees[i].work_schedules[employees[i].schedule_count - 1].start_time[0] = start_time[0];
                employees[i].work_schedules[employees[i].schedule_count - 1].start_time[1] = start_time[1];
                employees[i].work_schedules[employees[i].schedule_count - 1].end_time[0] = end_time[0];
                employees[i].work_schedules[employees[i].schedule_count - 1].end_time[1] = end_time[1];
                strcpy(employees[i].work_schedules[employees[i].schedule_count - 1].employee_id, employee_id);
                break;
            }
        }
    }
    fclose(file);
}
// reads daily time records and links them to employees
void read_time_record_data(EmployeeData *employees, int employee_count) {
    FILE *file = fopen(FILE_NAME_DTR, "r");
    if (!file) {
        perror("Failed to open DTR data file");
        exit(EXIT_FAILURE);
    }

    char line[100];


    while (fgets(line, sizeof(line), file)) {
        char employee_id[10];
        int record_date[3], time_in[2], time_out[2];

        sscanf(line, "%[^,], %d-%d-%d, %d:%d, %d:%d",
               employee_id, &record_date[0], &record_date[1], &record_date[2],
               &time_in[0], &time_in[1],
               &time_out[0], &time_out[1]);
 // finds the employee by ID and adds a new daily time record with the corresponding time and date details.

        for (int i = 0; i < employee_count; i++) {
            if (strcmp(employees[i].employee.employee_id, employee_id) == 0) {
                employees[i].time_record_count++;
                employees[i].time_records = realloc(employees[i].time_records, employees[i].time_record_count * sizeof(DailyTimeRecord));
                employees[i].time_records[employees[i].time_record_count - 1].record_date[0] = record_date[0];
                employees[i].time_records[employees[i].time_record_count - 1].record_date[1] = record_date[1];
                employees[i].time_records[employees[i].time_record_count - 1].record_date[2] = record_date[2];
                employees[i].time_records[employees[i].time_record_count - 1].time_in[0] = time_in[0];
                employees[i].time_records[employees[i].time_record_count - 1].time_in[1] = time_in[1];
                employees[i].time_records[employees[i].time_record_count - 1].time_out[0] = time_out[0];
                employees[i].time_records[employees[i].time_record_count - 1].time_out[1] = time_out[1];
                employees[i].time_records[employees[i].time_record_count - 1].late_minutes = 0;
                employees[i].time_records[employees[i].time_record_count - 1].undertime_minutes = 0;
                strcpy(employees[i].time_records[employees[i].time_record_count - 1].employee_id, employee_id);
                break;
            }
        }
    }
    fclose(file);
}

void calculate_tardiness(EmployeeData *employees, int employee_count) {
    for (int i = 0; i < employee_count; i++) {
        employees[i].total_tardiness_minutes = 0;
        for (int j = 0; j < employees[i].time_record_count; j++) {
            DailyTimeRecord *record = &employees[i].time_records[j];
            int daily_tardiness = 0; // Reset daily tardiness

            for (int k = 0; k < employees[i].schedule_count; k++) {
                WorkSchedule *schedule = &employees[i].work_schedules[k];

                // Check if the DTR date falls within the work schedule range
                if ((record->record_date[0] > schedule->start_date[0] ||
                     (record->record_date[0] == schedule->start_date[0] && record->record_date[1] > schedule->start_date[1]) ||
                     (record->record_date[0] == schedule->start_date[0] && record->record_date[1] == schedule->start_date[1] && record->record_date[2] >= schedule->start_date[2])) &&
                    (record->record_date[0] < schedule->end_date[0] ||
                     (record->record_date[0] == schedule->end_date[0] && record->record_date[1] < schedule->end_date[1]) ||
                     (record->record_date[0] == schedule->end_date[0] && record->record_date[1] == schedule->end_date[1] && record->record_date[2] <= schedule->end_date[2]))) {

                    // Calculate tardiness if the employee is late
                    if (record->time_in[0] > schedule->start_time[0] ||
                        (record->time_in[0] == schedule->start_time[0] && record->time_in[1] > schedule->start_time[1])) {
                        record->late_minutes = calculate_time_difference(record->time_in[0], record->time_in[1], schedule->start_time[0], schedule->start_time[1]);
                        daily_tardiness += record->late_minutes;
                    }

                    // Calculate undertime if the employee leaves early
                    if (record->time_out[0] < schedule->end_time[0] ||
                        (record->time_out[0] == schedule->end_time[0] && record->time_out[1] < schedule->end_time[1])) {
                        record->undertime_minutes = calculate_time_difference(schedule->end_time[0], schedule->end_time[1], record->time_out[0], record->time_out[1]);
                        daily_tardiness += record->undertime_minutes;
                    }
                }
            }

            employees[i].total_tardiness_minutes += daily_tardiness;
        }
    }
}
// displays the tardiness summary for each employee, including daily details (late and undertime minutes) and
// a monthly total, showing the total tardiness in minutes as well as the equivalent in days, hours, and minutes.
void display_tardiness_summary(EmployeeData *employees, int employee_count) {
    for (int i = 0; i < employee_count; i++) {
        for (int j = 0; j < employees[i].time_record_count; j++) {
            DailyTimeRecord *record = &employees[i].time_records[j];
            int total_minutes = record->late_minutes + record->undertime_minutes;

            printf("Employee ID: %s\n", employees[i].employee.employee_id);
            printf("Name: %s\n", employees[i].employee.employee_name);
            printf("Date: %04d-%02d-%02d\n", record->record_date[0], record->record_date[1], record->record_date[2]);
            printf("Late: %d mins\n", record->late_minutes);
            printf("Undertime: %d mins\n", record->undertime_minutes);
            printf("Total: %d mins\n\n", total_minutes);
        }

        int total_tardiness_minutes = employees[i].total_tardiness_minutes;
        int tardiness_days = total_tardiness_minutes / (24 * 60);
        int tardiness_hours = (total_tardiness_minutes % (24 * 60)) / 60;
        int tardiness_minutes = total_tardiness_minutes % 60;

        printf("Monthly Summary:\n");
        printf("Employee ID: %s\n", employees[i].employee.employee_id);
        printf("Name: %s\n", employees[i].employee.employee_name);
        printf("Monthly Tardiness: %d mins (%02d:%02d:%02d)\n\n",total_tardiness_minutes, tardiness_days, tardiness_hours, tardiness_minutes);
        printf("-----------------------------------------------------\n\n");
    }
}

