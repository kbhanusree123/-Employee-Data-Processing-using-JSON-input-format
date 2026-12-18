
#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <pthread.h>
#include <json-c/json.h>

int read_rfid();

#define FILE_NAME "employees.json"

struct thread_data
{
    struct json_object *employees;
    struct json_object *root;
};

extern pthread_mutex_t employee_mutex;

/* Menu and JSON functions */
int display_menu(void);

struct json_object *parse_json_file(const char *filename);

void save_json_file(struct json_object *root);

/* Validation functions */
int validate_employee_id(const char *input);
int validate_name(const char *name);
int validate_mobile(const char *mobile);
int validate_age(const char *age);

/* Employee functions */
int find_employee(struct json_object *employees, int emp_id);

void display_employee(struct json_object *employee);

void query_employee(struct json_object *employees);

void modify_employee(struct json_object *employees,
                     struct json_object *root);

void add_employee(struct json_object *employees,
                  struct json_object *root);

void delete_employee(struct json_object *employees,
                     struct json_object *root);

/* Thread functions */
void *query_thread(void *arg);
void *modify_thread(void *arg);
void *add_thread(void *arg);
void *delete_thread(void *arg);

#endif

