#include "inverted_index.h"

int update_database(MainNode *hash_table[], FileNode **file_list, char *file_name)
{
    FILE *fp;
    char word[50];
    if (file_exists(*file_list, file_name))
    {
        printf(RED "Error : The file %s is repeated\n" RESET, file_name);

        printf(CYAN "So we are not adding this file into the list\n" RESET);
        return FAILURE;
    }
    fp = fopen(file_name, "r");
    if (fp == NULL)
    {
        printf(RED "Error : File %s does not exist\n" RESET, file_name);
        return FAILURE;
    }
    fclose(fp);
    if (add_file_to_list(file_list, file_name) == FAILURE)
    {
        printf(RED "Error : Unable to add %s to the list\n" RESET, file_name);
        return FAILURE;
    }
    fp = fopen(file_name, "r");
    if (fp == NULL)
    {
        return FAILURE;
    }
    while (fscanf(fp, "%49s", word) != EOF)
    {
        insert_word(hash_table, word, file_name);
    }
    fclose(fp);
    printf(GREEN "Successful : Database updated with %s\n" RESET, file_name);
    return SUCCESS;
}