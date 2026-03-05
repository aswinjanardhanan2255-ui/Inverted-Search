#include "inverted_search.h"

filename_t *head = NULL;
word_t *DB_head[27] = {NULL};

int main(int argc, char *argv[])
{
    // Check for command line arguments
    if(argc == 1) {
    printf("ERROR : No files are passed through CLA\n");
    printf("Usage: ./inverted.exe <file1.txt> <file2.txt> ...\n");
    return FAILURE;
     }

    // Validate files and build the linked list of valid filenames
    if (validate_filenames(argv, &head) != SUCCESS) {
    printf("ERROR: No valid files were added to the list or repeated file.\n");
    return FAILURE; 
    }
    printf("Validation of files completed\n\n");

    // Create Database from validated files
    if (create_DB(DB_head, head) != SUCCESS) {
        printf("ERROR : Failed to create the DataBase\n");
        return FAILURE;
    }
    printf("Create Database is completed\n");

    int choice;
    char s_word[50];
    char ch = 'y';

    while (ch == 'y' || ch == 'Y')
    {
        printf("\nSelect your choice among following options:\n");

        printf("1. Create DATABASE (Initial creation only)\n");
        printf("2. Display Database\n");
        printf("3. Update DATABASE (Add a new file)\n");
        printf("4. Search\n");
        printf("5. Save Database\n");

        printf("Enter your choice\n");
        scanf("%d", &choice);
           
        switch (choice)
        {
            case 1:
                printf("Database already created. Use option 3 to add files.\n");
                break;
            case 2:
                display_DB(DB_head);
                break;
            case 3:
                update_DB(DB_head, &head);
                break;
            case 4:
                printf("Enter the word to search: ");
                scanf("%s", s_word);
                search_DB(DB_head, s_word);
                break;
            case 5:
                save_DB(DB_head);
                break;
            default:
                printf("Invalid choice.\n");
        }

        printf("\nDo you want to continue?\n");
        printf("Enter y/Y to continue and n/N to discontinue\n");
        scanf(" %c", &ch); 
    }
    
    return 0;
}
