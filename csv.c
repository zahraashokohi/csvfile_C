#include "csv.h"

#define  SIZE_OF_FIELD     30
static void removeNewline(char *str)
{
    str[strcspn(str, "\r\n")] = '\0';
}

int32_t writeCSVRow(const char *filePath,FieldDescriptor fields[])
{
    CSV_FILE *file = csv_open(filePath, "w");
    if (file == NULL)
    {
        return 0;
    }
    char buffer[128];
    // Write header row
    for (int32_t i = 0; i < SIZE_OF_FIELD; i++)
    {
        csv_write(file, fields[i].name);
        if (i < SIZE_OF_FIELD - 1)
        {
            csv_write(file, ",");
        }
    }
    csv_write(file, "\n");
    // Write data row
    for (int32_t i = 0; i < SIZE_OF_FIELD; i++)
    {
        void *fieldPtr = fields[i].value;

        switch (fields[i].type)
        {
            case TYPE_UINT8:
                snprintf(buffer, sizeof(buffer), "%d", *(uint8_t *)fieldPtr);
                csv_write(file, buffer);
                break;
            case TYPE_INT:
                snprintf(buffer, sizeof(buffer), "%d", *(int *)fieldPtr);
                csv_write(file, buffer);
                break;
            case TYPE_FLOAT:
                snprintf(buffer, sizeof(buffer), "%.2f", *(float *)fieldPtr);
                csv_write(file, buffer);
                break;
            case TYPE_DOUBLE:
                snprintf(buffer, sizeof(buffer), "%.6lf", *(double *)fieldPtr);
                csv_write(file, buffer);
                break;
            case TYPE_STRING:
                csv_write(file, (char *)fieldPtr);
                break;
            default:
                break;
        }
        if (i < SIZE_OF_FIELD - 1)
        {
            csv_write(file, ",");
        }
    }
    csv_write(file, "\n");
    csv_close(file);
    return 1;
}

int32_t readCSVRow(const char *filePath, FieldDescriptor fields[])
{
    CSV_FILE *file = csv_open(filePath, "r");
    if (file == NULL)
    {
        return 0;
    }
    char line[1024];
    // Read header row
    if (csv_readline(file, line, sizeof(line)) <= 0)
    {
        csv_close(file);
        return 0;
    }
    // Read data row
    if (csv_readline(file, line, sizeof(line)) <= 0)
    {
        csv_close(file);
        return 0;
    }
    removeNewline(line);
    char *token = strtok(line, ",");
    int32_t i = 0;
    while (token != NULL && i < SIZE_OF_FIELD)
    {
        void *fieldPtr = NULL;
        switch (fields[i].type)
        {
            case TYPE_UINT8:
                *(uint8_t *)fields[i].value = atoi(token);
                printf(" value = %d , toke = %c, i = %d \r\n" , *(uint8_t *)fields[i].value, (token), i );
                break;
            case TYPE_INT:
               // *(int *)fieldPtr = atoi(token);
              //  printf(" value = %d , toke = %d, i = %d \r\n" , *(int *)fields[i].value, (token), i );
                *(int *)fields[i].value = atoi(token);
                printf(" value = %d , toke = %c, i = %d \r\n" , *(int *)fields[i].value, (token), i );
                break;
            case TYPE_FLOAT:
              //  *(float *)fieldPtr = (float)atof(token);
               *(float *)fields[i].value = (float)atof(token);
               printf(" value = %f , toke = %c, i = %d \r\n" , *(float *)fields[i].value, (float)atof(token), i );
                break;
            case TYPE_DOUBLE:
               // *(double *)fieldPtr = atof(token);
                 *(double *)fields[i].value = (double)atof(token);
                break;
            case TYPE_STRING:
               // strncpy((char *)fieldPtr, token, 5);
                //(char *)fields[i].value = (float)atof(token);
                 strncpy((char *)fields[i].value, token, 5);
              //  ((char *)fieldPtr)[5 - 1] = '\0';
                break;
            default:
                break;
        }
    //    fields[i].value = &fieldPtr;
     //
        token = strtok(NULL, ",");
        i++;

    }
    csv_close(file);
    return 1;
}
