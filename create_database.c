#include "inverted_index.h"

int get_index(char *word)
{
    if (isalpha((unsigned char)word[0]))
    {
        return tolower((unsigned char)word[0]) - 'a';
    }
    return 26;
}

int file_exists(FileNode *head, char *file_name)
{
    FileNode *temp = head;
    while (temp != NULL)
    {
        if (strcmp(temp->file_name, file_name) == 0)
        {
            return 1;
        }
        temp = temp->link;
    }
    return 0;
}

int add_file_to_list(FileNode **head, char *file_name)
{
    FILE *fp;
    fp = fopen(file_name, "r");
    if (fp == NULL)
    {
        return FAILURE;
    }
    fclose(fp);
    FileNode *new_node = malloc(sizeof(FileNode));
    if (new_node == NULL)
    {
        return FAILURE;
    }
    strcpy(new_node->file_name, file_name);
    new_node->link = NULL;
    if (*head == NULL)
    {
        *head = new_node;
    }
    else
    {
        FileNode *temp = *head;
        while (temp->link != NULL)
        {
            temp = temp->link;
        }
        temp->link = new_node;
    }
    return SUCCESS;
}

int insert_word(MainNode *hash_table[], char *word, char *file_name)
{
    int index = get_index(word);
    MainNode *main_temp = hash_table[index];
    while (main_temp != NULL)
    {
        if (strcmp(main_temp->word, word) == 0)
        {
            SubNode *sub_temp = main_temp->sub_link;
            while (sub_temp != NULL)
            {
                if (strcmp(sub_temp->file_name, file_name) == 0)
                {
                    sub_temp->word_count++;
                    return SUCCESS;
                }
                sub_temp = sub_temp->link;
            }
            SubNode *new_sub = malloc(sizeof(SubNode));
            if (new_sub == NULL)
            {
                return FAILURE;
            }
            strcpy(new_sub->file_name, file_name);
            new_sub->word_count = 1;
            new_sub->link = NULL;
            if (main_temp->sub_link == NULL)
            {
                main_temp->sub_link = new_sub;
            }
            else
            {
                SubNode *temp = main_temp->sub_link;
                while (temp->link != NULL)
                {
                    temp = temp->link;
                }
                temp->link = new_sub;
            }
            main_temp->file_count++;
            return SUCCESS;
        }
        main_temp = main_temp->link;
    }
    MainNode *new_main = malloc(sizeof(MainNode));

    if (new_main == NULL)
    {
        return FAILURE;
    }
    strcpy(new_main->word, word);
    new_main->file_count = 1;
    new_main->link = NULL;
    SubNode *new_sub = malloc(sizeof(SubNode));
    if (new_sub == NULL)
    {
        free(new_main);
        return FAILURE;
    }
    strcpy(new_sub->file_name, file_name);
    new_sub->word_count = 1;
    new_sub->link = NULL;
    new_main->sub_link = new_sub;
    if (hash_table[index] == NULL)
    {
        hash_table[index] = new_main;
    }
    else
    {
        main_temp = hash_table[index];
        while (main_temp->link != NULL)
        {
            main_temp = main_temp->link;
        }
        main_temp->link = new_main;
    }
    return SUCCESS;
}

int create_database(MainNode *hash_table[], FileNode *file_list)
{
    FileNode *file_temp = file_list;
    char word[50];
    if (file_list == NULL)
    {
        printf(RED "Error : File list is empty\n" RESET);
        return FAILURE;
    }
    while (file_temp != NULL)
    {
        FILE *fp =
            fopen(file_temp->file_name, "r");
        if (fp == NULL)
        {
            printf(RED "Error : Unable to open %s\n" RESET, file_temp->file_name);
            file_temp = file_temp->link;
            continue;
        }
        while (fscanf(fp, "%49s", word) != EOF)
        {
            insert_word(hash_table, word, file_temp->file_name);
        }
        fclose(fp);
        file_temp = file_temp->link;
    }
    printf(GREEN
           "Successful : Creation of database for file %s\n" RESET, file_list->file_name);
    return SUCCESS;
}