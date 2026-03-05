#include "inverted_search.h"

int update_DB(word_t **DB_head, filename_t **fhead) //same as create DB logic
{
    char new_fname[50];
    char *argv_single[2];

    printf("Enter the file name to update data: ");
    scanf("%s", new_fname);

    // 1. Validate and insert the new file name (using validate_filenames logic)
    argv_single[0] = new_fname;
    argv_single[1] = NULL;
    
    // Check file existence/empty first
    if (IsFileExist(new_fname) != SUCCESS) {
        printf("ERROR: File is not valid for updating (not found or empty).\n");
        return FAILURE;
    }

    // Check for repetition and insert into filename list
    if (insert_filename(fhead, new_fname) == FILE_REPEATED) {
        printf("ERROR: File '%s' already exists in the database.\n", new_fname);
        return FAILURE;
    }
    
    // 2. Scan the new file and update the database
    printf("Successful: inserting file name : %s into file linked list\n", new_fname);

    if (scan_createDB(DB_head, new_fname) == SUCCESS) {
        printf("Successful : Creation of DATABASE for file: %s\n", new_fname);
        return SUCCESS;
    } else {
        printf("ERROR: Failed to update database with file: %s\n", new_fname);
        return FAILURE;
    }
}