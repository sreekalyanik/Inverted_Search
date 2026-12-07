#ifndef INVERTED_INDEX_H
#define INVERTED_INDEX_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define BLUE    "\033[1;34m"
#define CYAN    "\033[1;36m"
#define RESET   "\033[0m"

#define HASH_SIZE 27

#define SUCCESS 1
#define FAILURE 0

typedef struct sub_node
{
    char file_name[50];
    int word_count;
    struct sub_node *link;
} SubNode;

typedef struct main_node
{
    char word[50];
    int file_count;
    SubNode *sub_link;
    struct main_node *link;
} MainNode;

typedef struct file_node
{
    char file_name[50];
    struct file_node *link;
} FileNode;

int add_file_to_list(FileNode **head, char *file_name);
int file_exists(FileNode *head, char *file_name);

int get_index(char *word);

int create_database(MainNode *hash_table[], FileNode *file_list);

int insert_word(MainNode *hash_table[], char *word, char *file_name);

void display_database(MainNode *hash_table[]);

void search_database(MainNode *hash_table[], char *word);

int update_database(MainNode *hash_table[], FileNode **file_list, char *file_name);

int save_database(MainNode *hash_table[], char *file_name);
#endif