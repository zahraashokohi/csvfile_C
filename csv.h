#ifndef _CSV_H
#define _CSV_H

#include "csvport.h"
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

#define  SIZE_OF_FIELD     30

/*
 * Enum representing the supported field types that can be
 * stored in or read from the CSV file.
 */
typedef enum
{
    TYPE_UINT8,      // Integer value
    TYPE_INT,      // Integer value
    TYPE_FLOAT,    // Float value
    TYPE_DOUBLE,   // Double precision floating point value
    TYPE_STRING    // Null-terminated string
} FieldType;

/*
 * Describes how a structure field maps to a CSV column.
 * This allows generic reading/writing of structs to CSV files.
 */
typedef struct
{
    const char *name;  // Column name in the CSV file
    FieldType type;    // Data type of the field
    void* value;
} FieldDescriptor;


/*
 * Writes one row of data from a struct into a CSV file.
 *
 * Parameters:
 * - filePath: path of the CSV file to create/write
 * - structPtr: pointer to the struct containing the data
 * - fields: array describing the struct fields and their CSV mapping
 * - fieldCount: number of fields in the descriptor array
 *
 * Returns:
 * - 1 on success
 * - 0 on failure
 */
int32_t writeCSVRow(const char *filePath, FieldDescriptor fields[]);

/*
 * Reads one row of data from a CSV file and stores it into a struct.
 *
 * Parameters:
 * - filePath: path of the CSV file to read
 * - structPtr: pointer to the struct where data will be stored
 * - fields: array describing the struct fields and their CSV mapping
 * - fieldCount: number of fields in the descriptor array
 *
 * Returns:
 * - 1 on success
 * - 0 on failure
 */
int32_t readCSVRow(const char *filePath, FieldDescriptor fields[]);

#endif // _CSV_H
