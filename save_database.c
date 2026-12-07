#include "inverted_index.h"

int save_database(MainNode *hash_table[], char *file_name)
{
    FILE *fp;
    fp = fopen(file_name, "w");
    if (fp == NULL)
    {
        printf(RED "Error : Unable to create %s\n" RESET, file_name);
        return FAILURE;
    }
    for (int i = 0; i < HASH_SIZE; i++)
    {
        MainNode *main_temp = hash_table[i];
        while (main_temp != NULL)
        {
            fprintf(fp, "#%d;%s;%d;", i, main_temp->word, main_temp->file_count);
            SubNode *sub_temp = main_temp->sub_link;
            while (sub_temp != NULL)
            {
                fprintf(fp, "%s;%d;", sub_temp->file_name, sub_temp->word_count);
                sub_temp = sub_temp->link;
            }

            fprintf(fp, "#\n");
            main_temp = main_temp->link;
        }
    }
    fclose(fp);
    printf(GREEN "Successful : Database saved in %s file\n" RESET, file_name);
    return SUCCESS;
}