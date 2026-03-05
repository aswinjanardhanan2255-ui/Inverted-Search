#include "inverted_search.h"

void display_DB(word_t **DB_head)
{
    word_t *word_temp ; 
    table_link_t *sub_temp ;
    
    printf("--- Inverted Search Database ---\n");
    printf("[Index]\t[Word]\t\t File Count\tFile/s\tFilename\t word count\n");
    for(int i = 0; i < 27; i++)
    {
        //check if DB[i] == NULL or not
        if(DB_head[i] != NULL)
        {
            word_temp = DB_head[i];

            printf("\n[%d]\t", i);

            while(word_temp != NULL) 
            {
                // Re-initialize sub_temp for the current word_temp
                sub_temp = word_temp->link_to_subnode; 

                printf("[%s]\t\t%d file(s)\t ", word_temp->word, word_temp->File_count);

                while(sub_temp != NULL)
                {
                    printf("File : %s\t %d time(s)\t",sub_temp->file_name, sub_temp->word_count);

                    sub_temp = sub_temp->next_subnode_link;
                }
                
                // Move to the next main node on the chain
                word_temp = word_temp->next_mainNode_link;
                
                // Formatting for subsequent nodes on the chain
                if (word_temp != NULL)
                    printf("\n\t"); 
            }
        }
    }
    printf("\n--------------------------------------------------------------------------------------------------\n");
    return;
}