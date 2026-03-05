#include "inverted_search.h"

int search_DB(word_t **DB_head, const char *word)
{
    char s_word[50];
    strcpy(s_word, word);
    to_lowercase_word(s_word);

    // 1. Calculate the hash index
    int index;
    if (isalpha(s_word[0]))
        index = s_word[0] - 'a';
    else
        index = 26; 

    // 2. Traverse the main node list
    word_t *main_temp = DB_head[index];

    while (main_temp != NULL)
    {
        // Compare using the cleaned (lowercase) word
        if (strcmp(main_temp->word, s_word) == 0)
        {
            printf("Word '%s' is present in %d file(s):\n", main_temp->word, main_temp->File_count);
            
            // 3. Traverse the sub-node list to display file details
            table_link_t *sub_temp = main_temp->link_to_subnode;
            
            while (sub_temp != NULL)
            {
                printf("In file: %s %d time/s\n", sub_temp->file_name, sub_temp->word_count);
                sub_temp = sub_temp->next_subnode_link;
            }
            
            return SUCCESS; // Word found and displayed
        }

        main_temp = main_temp->next_mainNode_link;
    }

    // 4. Word not found
    printf("Word '%s' is NOT found in the database.\n", word);
    return FAILURE;

}