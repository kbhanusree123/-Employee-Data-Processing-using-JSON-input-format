#include "employee.h"

/* Initialize mutex */
pthread_mutex_t employee_mutex = PTHREAD_MUTEX_INITIALIZER;

/* Query thread */
void *query_thread(void *arg)
{
    struct thread_data *data = (struct thread_data *)arg;

    pthread_mutex_lock(&employee_mutex);

    printf("\nQuery Thread Started\n");

    query_employee(data->employees);

    printf("\nQuery Thread Completed\n");

    pthread_mutex_unlock(&employee_mutex);

    return NULL;
}

/* Modify thread */
void *modify_thread(void *arg)
{
    struct thread_data *data = (struct thread_data *)arg;

    pthread_mutex_lock(&employee_mutex);

    printf("\nUpdate Thread Started\n");

    modify_employee(data->employees, data->root);

    printf("\nUpdate Thread Completed\n");

    pthread_mutex_unlock(&employee_mutex);

    return NULL;
}

/* Add thread */
void *add_thread(void *arg)
{
    struct thread_data *data = (struct thread_data *)arg;

    pthread_mutex_lock(&employee_mutex);

    printf("\nAdd Thread Started\n");

    add_employee(data->employees, data->root);

    printf("\nAdd Thread Completed\n");

    pthread_mutex_unlock(&employee_mutex);

    return NULL;
}

/* Delete thread */
void *delete_thread(void *arg)
{
    struct thread_data *data = (struct thread_data *)arg;

    pthread_mutex_lock(&employee_mutex);

    printf("\nDelete Thread Started\n");

    delete_employee(data->employees, data->root);

    printf("\nDelete Thread Completed\n");

    pthread_mutex_unlock(&employee_mutex);

    return NULL;
}

