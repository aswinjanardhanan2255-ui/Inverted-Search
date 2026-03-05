#include "inverted_search.h"

//For case-insensitivity and cleaning
void to_lowercase_word(char *word) {
    size_t len = strlen(word);
    
    // 1. Convert the entire remaining word to lowercase
    for (size_t i = 0; i < len; i++) {
        word[i] = tolower(word[i]);
    }
}

// Create DB by scanning all files in the filename list
int create_DB(word_t **DB_head, filename_t *fhead)
{
    while(fhead != NULL) 
    {
        scan_createDB(DB_head, fhead->filename);
        fhead = fhead->nextnode_link;
    }
    return SUCCESS;
}

// Scan a single file and insert words into the DB
int scan_createDB(word_t **DB_head, char *fname)
{
    FILE *fptr = fopen(fname , "r");
    if(!fptr) {
        printf("ERROR: Unable to open file %s\n",fname);
        return FAILURE;
    }

    char word[50];

    // Read every word in the file
    while(fscanf(fptr, "%s", word) != EOF)
    {
        to_lowercase_word(word);   // make lowercase
        if (strlen(word) == 0)        // empty word – skip
            continue; 
        
        int index;

        // Find hash index: a–z (0–25), others (26)
        if(isalpha(word[0]))
            index = word[0] - 'a'; 
        else 
            index = 26; 

        word_t *main_temp = DB_head[index];
        word_t *prev = NULL;

        //Search main node list for the word
        while(main_temp != NULL) 
        {
            if(strcmp(main_temp->word , word) == 0) 
            {
                // Word already exists → check sub-nodes (files)
                table_link_t *sub_temp = main_temp->link_to_subnode;
                table_link_t *sub_prev = NULL;
                int file_found = 0; 

                // Search file list for this filename
                while (sub_temp != NULL)
                {
                    if(strcmp(sub_temp->file_name, fname) == 0)
                    {
                        sub_temp->word_count++; // // same file → increase count
                        file_found = 1;
                        break; 
                    }
                    sub_prev = sub_temp; 
                    sub_temp = sub_temp->next_subnode_link;
                }

                // File not found → create new sub-node
                if(!file_found)
                {
                    // File not found -> Add new subnode
                    table_link_t *new_sub = malloc(sizeof(table_link_t));
                    if (!new_sub) {
                        printf("Memory allocation failed\n");
                        return FAILURE;
                    }
                    new_sub->file_name = malloc(strlen(fname) + 1);
                    if (!new_sub->file_name) { 
                        printf("Memory allocation failed\n");
                        return FAILURE;
                     }
                    strcpy(new_sub->file_name, fname);

                    new_sub -> word_count = 1;
                    new_sub->next_subnode_link = NULL;

                    
                    sub_prev->next_subnode_link = new_sub;   // add to end
                    main_temp -> File_count++; 
                }
                
                goto next_word;   // done with this word
            }
            prev = main_temp;
            main_temp = main_temp->next_mainNode_link;
        }


        // Word not found -> Create New Main Node
        word_t *new_main = malloc(sizeof(word_t));
        if (!new_main) { 
            printf("Memory allocation failed\n");
            return FAILURE;
         }
        new_main -> word = malloc(strlen(word)+1);
        if (!new_main->word) {
            printf("Memory allocation failed\n");
            return FAILURE;
        }
        strcpy(new_main->word, word);
        new_main->File_count = 1;
        new_main->next_mainNode_link = NULL;

        // Create first sub-node for this file
        table_link_t *new_sub = malloc(sizeof(table_link_t));
        if (!new_sub) { 
            printf("Memory allocation failed\n");
            return FAILURE;
         }
        new_sub->file_name = malloc(strlen(fname)+1);
        if (!new_sub->file_name) {
            printf("Memory allocation failed\n");
            return FAILURE;
         }
        strcpy(new_sub->file_name, fname);
        new_sub->word_count = 1;
        new_sub->next_subnode_link = NULL;

        new_main->link_to_subnode = new_sub;

        // Insert new main node into linked list
        if(prev == NULL)
            DB_head[index] = new_main; // First node 
        else
            prev->next_mainNode_link = new_main; // Append to the end of the list

        next_word:; // label for next loop iteration
    }
    fclose(fptr);
    return SUCCESS;
}