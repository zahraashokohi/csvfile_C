#include "csvport.h"
#include <string.h>

#ifdef STM32_PLATFORM


CSV_FILE* csv_open(const char *path, const char *mode)
{
    FIL *file = malloc(sizeof(FIL));
    if(file == NULL)
        return NULL;

    BYTE flags = 0;

    if (strchr(mode,'w'))
        flags = FA_CREATE_ALWAYS | FA_WRITE;
    else if (strchr(mode,'r'))
        flags = FA_READ;

    if (f_open(file, path, flags) != FR_OK)
    {
        free(file);
        return NULL;
    }

    return file;
}

int csv_close(CSV_FILE *file)
{
    f_close(file);
    free(file);
    return 0;
}

int csv_write(CSV_FILE *file, const char *str)
{
    if (file == NULL || str == NULL)
    {
        return -1;
    }

    UINT bytesWritten = 0;
    UINT len = strlen(str);

    FRESULT res = f_write(file, str, len, &bytesWritten);

    if (res != FR_OK)
    {
        return -1;
    }

    return (int)bytesWritten;
}

int csv_readline(CSV_FILE *file, char *buffer, int maxlen)
{
    if (file == NULL || buffer == NULL || maxlen <= 0)
    {
        return -1;
    }

    UINT bytesRead = 0;
    char c;
    int i = 0;

    while (i < maxlen - 1)
    {
        FRESULT res = f_read(file, &c, 1, &bytesRead);

        if (res != FR_OK)
        {
            buffer[i] = '\0';
            return -1;
        }

        // End of file
        if (bytesRead == 0)
        {
            break;
        }

        // End of line for Unix/Linux
        if (c == '\n')
        {
            break;
        }

        // Ignore Windows carriage return
        if (c == '\r')
        {
            continue;
        }

        buffer[i++] = c;
    }

    buffer[i] = '\0';

    return i;
}
#else

CSV_FILE* csv_open(const char *path, const char *mode)
{
    return fopen(path, mode);
}

int csv_close(CSV_FILE *file)
{
    return fclose(file);
}

int csv_write(CSV_FILE *file, const char *str)
{
    return fprintf(file,"%s",str);
}

int csv_readline(CSV_FILE *file, char *buffer, int maxlen)
{
    if(fgets(buffer,maxlen,file)==NULL)
        return 0;
    return strlen(buffer);
}

#endif
