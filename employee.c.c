
#include "employee.h"
#include <limits.h>

/* Read user input safely */
static void read_input(char *buffer, size_t size)
{
    if (fgets(buffer, size, stdin) != NULL)
    {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

/* Parse JSON file */
struct json_object *parse_json_file(const char *filename)
{
    struct json_object *root;
    struct json_object *employees;

    root = json_object_from_file(filename);

    if (root == NULL)
    {
        printf("Unable to open or parse JSON file\n");
        return NULL;
    }

    if (!json_object_object_get_ex(root, "employees", &employees) ||
        !json_object_is_type(employees, json_type_array))
    {
        printf("Invalid JSON structure\n");
        json_object_put(root);
        return NULL;
    }

    return root;
}

/* Find employee using employee ID */
int find_employee(struct json_object *employees, int emp_id)
{
    int i;
    int length;

    length = json_object_array_length(employees);

    for (i = 0; i < length; i++)
    {
        struct json_object *employee;
        struct json_object *id;

        employee = json_object_array_get_idx(employees, i);

        if (json_object_object_get_ex(employee, "employee_ID", &id))
        {
            if (json_object_get_int(id) == emp_id)
                return i;
        }
    }

    return -1;
}

/* Display employee details */
void display_employee(struct json_object *employee)
{
    struct json_object *id, *details, *name, *age;
    struct json_object *contact, *mobile, *email, *address;

    json_object_object_get_ex(employee, "employee_ID", &id);
    json_object_object_get_ex(employee, "employee_details", &details);

    json_object_object_get_ex(details, "name", &name);
    json_object_object_get_ex(details, "age", &age);

    json_object_object_get_ex(details, "contact_details", &contact);

    json_object_object_get_ex(contact, "Mobile_number", &mobile);
    json_object_object_get_ex(contact, "email", &email);
    json_object_object_get_ex(contact, "address", &address);

    printf("\n----------------------------------\n");
    printf("Employee ID : %d\n", json_object_get_int(id));
    printf("Name        : %s\n", json_object_get_string(name));
    printf("Mobile      : %s\n", json_object_get_string(mobile));
    printf("Email       : %s\n", json_object_get_string(email));
    printf("Age         : %s\n", json_object_to_json_string(age));
    printf("Address     : %s\n", json_object_get_string(address));
    printf("----------------------------------\n");
}

/* Save updated JSON data */
void save_json_file(struct json_object *root)
{
    if (json_object_to_file_ext(FILE_NAME, root,
                                JSON_C_TO_STRING_PRETTY) == 0)
    {
        printf("\nEmployee data saved successfully!\n");
    }
    else
    {
        printf("\nError saving JSON file\n");
    }
}

/* Get valid existing employee ID */
static int get_existing_id(struct json_object *employees)
{
    char input[100];
    int id;

    while (1)
    {
        printf("\nEnter Employee ID: ");
       //  read_input(input, sizeof(input));

       // if (!validate_employee_id(input))
         //   continue;
       
        id = read_rfid();

        if (find_employee(employees, id) == -1)
        {
            printf("Employee ID doesn't exist\n");
            continue;
        }

        printf("Employee ID exists\n");
        return id;
    }
}

/* Query employee details */
void query_employee(struct json_object *employees)
{
    int id, index;

    id = get_existing_id(employees);
    index = find_employee(employees, id);

    struct json_object *employee;

    employee = json_object_array_get_idx(employees, index);

    display_employee(employee);

    printf("\nPress Enter to return to main menu...");
    char input[10];
    read_input(input, sizeof(input));
}

/* Modify employee details */
void modify_employee(struct json_object *employees,
                     struct json_object *root)
{
    char mobile[100];
    char address[200];
    char choice[20];

    int id, index;

    struct json_object *employee;
    struct json_object *details;
    struct json_object *contact;
    struct json_object *name;

    id = get_existing_id(employees);
    index = find_employee(employees, id);

    employee = json_object_array_get_idx(employees, index);

    json_object_object_get_ex(employee, "employee_details", &details);
    json_object_object_get_ex(details, "contact_details", &contact);
    json_object_object_get_ex(details, "name", &name);

    printf("\nOnly mobile number and address can be changed.\n");
    printf("Employee Name: %s\n", json_object_get_string(name));

    while (1)
    {
        printf("Enter new mobile number: ");
        read_input(mobile, sizeof(mobile));

        if (validate_mobile(mobile))
            break;
    }

    printf("Enter new address: ");
    read_input(address, sizeof(address));

    printf("\nNew Employee Details:\n");
    printf("Name    : %s\n", json_object_get_string(name));
    printf("Mobile  : %s\n", mobile);
    printf("Address : %s\n", address);

    printf("\nProceed? (Y/N/E): ");
    read_input(choice, sizeof(choice));

    if (strcmp(choice, "Y") == 0 || strcmp(choice, "y") == 0)
    {
        json_object_object_add(contact, "Mobile_number",
                               json_object_new_string(mobile));

        json_object_object_add(contact, "address",
                               json_object_new_string(address));

        save_json_file(root);
    }
    else if (strcmp(choice, "N") == 0 || strcmp(choice, "n") == 0)
    {
        modify_employee(employees, root);
    }
    else
    {
        printf("Returning to main menu.\n");
    }
}

/* Add employee details */
void add_employee(struct json_object *employees,
                  struct json_object *root)
{
    char input[100];
    char name[100];
    char mobile[100];
    char age[100];
    char address[200];
    char choice[20];
    char email[200];

    int id;
    double employee_age;

    struct json_object *employee;
    struct json_object *details;
    struct json_object *contact;

    while (1)
    {
        printf("\nEnter New Employee ID: ");
       	//read_input(input, sizeof(input));

       // if (!validate_employee_id(input))
         //   continue;

       	id = read_rfid();

        if (find_employee(employees, id) != -1)
        {
            printf("Employee ID already exists\n");
            continue;
        }

        break;
    }

    while (1)
    {
        printf("Enter Employee Name: ");
        read_input(name, sizeof(name));

        if (validate_name(name))
            break;
    }

    while (1)
    {
        printf("Enter Mobile Number: ");
        read_input(mobile, sizeof(mobile));

        if (validate_mobile(mobile))
            break;
    }

    while (1)
    {
        printf("Enter Employee Age: ");
        read_input(age, sizeof(age));

        if (validate_age(age))
            break;
    }

    employee_age = strtod(age, NULL);

    printf("Enter Employee Address: ");
    read_input(address, sizeof(address));

    /* Display entered details */
    printf("\nEmployee Details:\n");
    printf("Employee ID : %d\n", id);
    printf("Name        : %s\n", name);
    printf("Mobile      : %s\n", mobile);
    printf("Age         : %g\n", employee_age);
    printf("Address     : %s\n", address);

    printf("\nProceed? (Y/N/E): ");
    read_input(choice, sizeof(choice));

    if (strcmp(choice, "Y") == 0 || strcmp(choice, "y") == 0)
    {
        char email_name[100];
        int j = 0;

        /* Generate email without spaces */
        for (int i = 0; name[i] != '\0' && j < 90; i++)
        {
            if (name[i] != ' ')
                email_name[j++] = (char)tolower((unsigned char)name[i]);
        }

        email_name[j] = '\0';

        snprintf(email, sizeof(email),
                 "%s@maven-silicon.com", email_name);

        /* Create JSON employee object */
        employee = json_object_new_object();
        details = json_object_new_object();
        contact = json_object_new_object();

        json_object_object_add(employee, "employee_ID",
                               json_object_new_int(id));

        json_object_object_add(details, "name",
                               json_object_new_string(name));

        json_object_object_add(details, "age",
                               json_object_new_double(employee_age));

        json_object_object_add(details, "attendance",
                               json_object_new_boolean(1));

        json_object_object_add(contact, "Mobile_number",
                               json_object_new_string(mobile));

        json_object_object_add(contact, "email",
                               json_object_new_string(email));

        json_object_object_add(contact, "address",
                               json_object_new_string(address));

        json_object_object_add(details, "contact_details", contact);

        json_object_object_add(employee, "employee_details", details);

        json_object_array_add(employees, employee);

        printf("\nEmployee added successfully!\n");
        printf("Generated Email: %s\n", email);

        save_json_file(root);
    }
    else if (strcmp(choice, "N") == 0 || strcmp(choice, "n") == 0)
    {
        add_employee(employees, root);
    }
    else
    {
        printf("Returning to main menu.\n");
    }
}

/* Delete employee details */
void delete_employee(struct json_object *employees,
                     struct json_object *root)
{
    int id, index;

    char choice[20];

    struct json_object *employee;

    id = get_existing_id(employees);

    index = find_employee(employees, id);

    employee = json_object_array_get_idx(employees, index);

    display_employee(employee);

    printf("\nAre you sure you want to delete? (Y/N): ");
    read_input(choice, sizeof(choice));

    if (strcmp(choice, "Y") == 0 || strcmp(choice, "y") == 0)
    {
        json_object_array_del_idx(employees, index, 1);

        save_json_file(root);

        printf("The employee details for employee ID %d "
               "have been deleted.\n", id);
    }
    else
    {
        printf("Deletion cancelled. Returning to main menu.\n");
    }
}

