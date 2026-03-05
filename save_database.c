#include "inverted_search.h"

int save_DB(word_t **DB_head)   //same as display function
{
    char backup_fname[50];
    printf("Enter the file name to save database: ");
    scanf("%s", backup_fname);
    
    FILE *fptr = fopen(backup_fname, "w");
    if (fptr == NULL) {
        printf("ERROR: Could not open file %s for writing.\n", backup_fname);
        return FAILURE;
    }

    word_t *word_temp;
    table_link_t *sub_temp;

    for (int i = 0; i < 27; i++) {
        word_temp = DB_head[i];

        if (word_temp == NULL) 
            continue; //skip the empty index

        // Write Hash Index (e.g., # : 7)
        fprintf(fptr, "#: %d\n", i);
        
        while (word_temp != NULL) {
    
            // Write Word and File Count (e.g., hi:2)
            fprintf(fptr, "%s:%d:", word_temp->word, word_temp->File_count);
            
            // Write Sub-Node (File details) (e.g., file1.txt:6:file2.txt:1)
            sub_temp = word_temp->link_to_subnode;
            while (sub_temp != NULL) 
            {
                fprintf(fptr, "%s:%d", sub_temp->file_name, sub_temp->word_count);
                sub_temp = sub_temp->next_subnode_link;
            }
            
            // End of line marker
            fprintf(fptr, " :#\n");
            word_temp = word_temp->next_mainNode_link;
        }
    }

    fclose(fptr);
    printf("Database is saved to: %s\n", backup_fname);
    return SUCCESS;
}