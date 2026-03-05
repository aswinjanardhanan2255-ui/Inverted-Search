#include "inverted_search.h"

int IsFileExist(char *fname){
    FILE *fptr = fopen(fname, "r");
    if(fptr == NULL){
        return FILE_NOT_FOUND;
    }
    fseek(fptr , 0 , SEEK_END);
    if(ftell(fptr) == 0) {
        fclose(fptr);
        return FILE_EMPTY;
    }
    fclose(fptr);
    return SUCCESS;
}

int insert_filename(filename_t **head, char* fname) {
    filename_t *curr = *head;
    filename_t *prev = NULL;
    while (curr != NULL)
    {
        if (strcmp(curr->filename, fname) == 0)
            return FILE_REPEATED; 

        prev = curr;
        curr = curr->nextnode_link;
    }
    filename_t *new = malloc(sizeof(filename_t));
    if(!new){
        printf("Memory allocation failed\n");
        return FAILURE;
    }

    new->filename = malloc(strlen(fname) + 1);
    if(!new->filename) {
        printf("Memory allocation failed\n");
        free(new);
        return FAILURE;
    }

    strcpy(new->filename, fname);
    new->nextnode_link = NULL;

    if (*head == NULL) {
        *head = new; 
    } else {
        prev->nextnode_link = new; 
    }
    return SUCCESS;
}


int validate_filenames(char *argv[], filename_t **fhead) 
{
    
    int i = 1;
    int ret; 
    int files_added = 0;

    while(argv[i] != NULL) {

        ret = IsFileExist(argv[i]);
        
        if(ret == FILE_NOT_FOUND) {

            printf("ERROR : File %s not exists\n", argv[i]);
        }
        else if(ret == FILE_EMPTY) {

            printf("ERROR : File %s exists but empty\n", argv[i]);
        }
        else {
            if (insert_filename(&head, argv[i]) == FILE_REPEATED) 
            {
                printf("ERROR : Duplicate found for file %s\n",argv[i]);
            } else {
                printf("Successful: inserting file name : %s into file linked list\n", argv[i]);
                files_added = 1;
            }
        }
        
        i++ ;
    }
    return files_added ? SUCCESS : FAILURE;
}