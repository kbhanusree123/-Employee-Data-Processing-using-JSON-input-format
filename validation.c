#include "employee.h"
#include <limits.h>

/* Validate Employee ID */
int validate_employee_id(const char *input)
{
    long value;
    char *end;

    if (input == NULL || input[0] == '\0')
        return 0;

    for (int i = 0; input[i] != '\0'; i++)
    {
        if (!isdigit((unsigned char)input[i]))
        {
            printf("Invalid employee ID\n");
            return 0;
        }
    }

    value = strtol(input, &end, 10);

    if (*end != '\0' || value <= 0 || value > INT_MAX)
    {
        printf("Invalid employee ID\n");
        return 0;
    }

    return 1;
}

/* Validate Employee Name */
int validate_name(const char *name)
{
    int i;

    if (name == NULL || name[0] == '\0')
        return 0;

    for (i = 0; name[i] != '\0'; i++)
    {
        if (!isalpha((unsigned char)name[i]) && name[i] != ' ')
        {
            printf("Invalid name\n");
            return 0;
        }
    }

    return 1;
}

/* Validate Mobile Number */
int validate_mobile(const char *mobile)
{
    int i;

    if (mobile == NULL)
        return 0;

    for (i = 0; mobile[i] != '\0'; i++)
    {
        if (!isdigit((unsigned char)mobile[i]))
        {
            printf("Mobile number cannot contain alphabets or special characters\n");
            return 0;
        }
    }

    if (i != 10)
    {
        printf("Mobile number should be only 10 digits\n");
        return 0;
    }

    return 1;
}

/* Validate Age */
int validate_age(const char *age)
{
    char *end;
    double value;

    if (age == NULL || age[0] == '\0')
    {
        printf("Invalid age entered\n");
        return 0;
    }

    value = strtod(age, &end);

    if (end == age || *end != '\0')
    {
        printf("Invalid age entered\n");
        return 0;
    }

    if (value < 18 || value > 100)
    {
        printf("Age is outside allowed limits\n");
        return 0;
    }

    return 1;
}

