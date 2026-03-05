#ifndef INVERTED_SEARCH_H
#define INVERTED_SEARCH_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define SUCCESS 0
#define FAILURE 1
#define FILE_NOT_FOUND -1
#define FILE_EMPTY 2
#define FILE_REPEATED 3

//define structure for subnode
typedef struct sub_node{
    int word_count;
    char *file_name;
    struct sub_node *next_subnode_link;
} table_link_t;

//define structure for main_node
typedef struct main_node{
    int File_count;
    char* word;
    table_link_t *link_to_subnode;
    struct main_node *next_mainNode_link;
} word_t;

//define structure for file
typedef struct fnode {
    char *filename;
    struct fnode *nextnode_link;

} filename_t;

//global head for filename list
extern filename_t *head;
extern word_t *DB_head[27];

//all functions prototype are here
int validate_filenames(char *argv[], filename_t **fhead);
int IsFileExist(char *filename);
int insert_filename(filename_t **head, char* fname);

// Database Creation
int create_DB(word_t **DB_head, filename_t *fhead);
int scan_createDB(word_t **DB_head, char *fname);
void to_lowercase_word(char *word);

// Database Operations
void display_DB(word_t **DB_head);
int search_DB(word_t **DB_head, const char *word);
int update_DB(word_t **DB_head, filename_t **fhead);
int save_DB(word_t **DB_head); 

#endif