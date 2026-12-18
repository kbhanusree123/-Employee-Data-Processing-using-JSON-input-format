#include "employee.h"
#include "rfid.h"

int read_rfid()
{

	int rfid;
	rfid = rfid_main();
	printf("%d",rfid);
	printf("Received RFID %d\n",rfid);
	return rfid;
}


int display_menu(void)
{
    char input[20];
    char *end;
    long option;

    printf("\n====================================\n");
    printf(" EMPLOYEE DATA MANAGEMENT SYSTEM\n");
    printf("====================================\n");

    printf("1. Query Employee Data\n");
    printf("2. Update Employee Data\n");
    printf("3. Add Employee Data\n");
    printf("4. Delete Employee Data\n");
    printf("5. Exit\n");

    printf("\nEnter the Option Number: ");

    if (fgets(input, sizeof(input), stdin) == NULL)
        return 5;

    input[strcspn(input, "\n")] = '\0';

    option = strtol(input, &end, 10);

    if (end == input || *end != '\0')
        return 0;

    return (int)option;
}

int main(void)
{
    struct json_object *root;
    struct json_object *employees;

    struct thread_data data;

    pthread_t tid;

    void *(*thread_function)(void *) = NULL;

    int option;
    int ret;

    root = parse_json_file(FILE_NAME);

    if (root == NULL)
        return 1;

    if (!json_object_object_get_ex(root, "employees", &employees))
    {
        printf("Employee array not found\n");
        json_object_put(root);
        return 1;
    }

    data.employees = employees;
    data.root = root;

    while (1)
    {
        option = display_menu();

        switch (option)
        {
            case 1:
                thread_function = query_thread;
                break;

            case 2:
                thread_function = modify_thread;
                break;

            case 3:
                thread_function = add_thread;
                break;

            case 4:
                thread_function = delete_thread;
                break;

            case 5:
                printf("\nExiting Employee Management System\n");

                json_object_put(root);

                return 0;

            default:
                printf("\nInvalid Option!\n");
                continue;
        }

        /* Create thread */
        ret = pthread_create(&tid, NULL,
                             thread_function, &data);

        if (ret != 0)
        {
            printf("Thread creation failed: %d\n", ret);
            continue;
        }

        printf("\nThread created successfully\n");

        /* Wait for thread completion */
        ret = pthread_join(tid, NULL);

        if (ret != 0)
        {
            printf("Thread join failed: %d\n", ret);
            json_object_put(root);
            return 1;
        }

        printf("\nBack to Main Menu\n");
    }

    return 0;
}

