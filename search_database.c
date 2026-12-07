#include "inverted_index.h"

void search_database(MainNode *hash_table[], char *word)
{
    int index = get_index(word);
    MainNode *main_temp = hash_table[index];
    while (main_temp != NULL)
    {
        if (strcmp(main_temp->word, word) == 0)
        {
            SubNode *sub_temp = main_temp->sub_link;
            printf(GREEN "Word [%s] found\n" RESET, word);
            printf("%d file(s) : ", main_temp->file_count);
            while (sub_temp != NULL)
            {
                printf("File : ");
                printf(CYAN "%s" RESET, sub_temp->file_name);
                printf("\t%d time(s)", sub_temp->word_count);
                if (sub_temp->link != NULL)
                {
                    printf(" -> ");
                }
                sub_temp = sub_temp->link;
            }
            printf("\n");
            return;
        }
        main_temp = main_temp->link;
    }
    printf(RED "Word [%s] not found\n" RESET, word);
}