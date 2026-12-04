#ifndef DB_H
#define DB_H

typedef struct {
    int id;
    char employee_name[101];
} IntervenerRecord;

int load_employees(EmployeeRecord **lista_out);

#endif

