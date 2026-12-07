#include "inverted_index.h"

void display_database(MainNode *hash_table[])
{
    int i;
    for (i = 0; i < HASH_SIZE; i++)
    {
        MainNode *main_temp = hash_table[i];
        int first = 1;
        while (main_temp != NULL)
        {
            if (first)
            {
                printf(BLUE "[%d]" RESET, i);
                first = 0;
            }
            else
            {
                printf("   ");
            }
            printf("\t");
            printf(GREEN "[%s]" RESET, main_temp->word);
            printf("\t%d file(s) : ", main_temp->file_count);
            SubNode *sub_temp = main_temp->sub_link;
            while (sub_temp != NULL)
            {
                printf("File : ");
                printf(CYAN "%s" RESET, sub_temp->file_name);
                printf("\t%d time(s) -> ", sub_temp->word_count);
                if (sub_temp->link == NULL)
                {
                    printf("NULL");
                }
                sub_temp = sub_temp->link;
            }
            printf("\n");
            main_temp = main_temp->link;
        }
    }
}