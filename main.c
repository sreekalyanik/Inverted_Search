#include "inverted_index.h"

int main(int argc, char *argv[])
{
    MainNode *hash_table[HASH_SIZE] = {NULL};
    FileNode *file_list = NULL;

    int choice;
    char continue_choice;
    char word[50];
    char file_name[50];

    if (argc < 2)
    {
        printf(RED "Usage : %s file1 file2 ...\n" RESET, argv[0]);
        return 0;
    }
    for (int i = 1; i < argc; i++)
    {
        if (file_exists(file_list, argv[i]))
        {
            printf(RED "Error : The file %s is repeated\n" RESET, argv[i]);
            continue;
        }

        if (add_file_to_list(&file_list, argv[i]) == SUCCESS)
        {
            printf(GREEN "Successful : %s Added to the list\n" RESET, argv[i]);
        }
        else
        {
            printf(RED "Error : Unable to add %s to the list\n" RESET, argv[i]);
        }
    }

    do
    {
        printf(BLUE "1. Create Database\n" RESET);
        printf(BLUE "2. Display Database\n" RESET);
        printf(BLUE "3. Search Database\n" RESET);
        printf(BLUE "4. Update Database\n" RESET);
        printf(BLUE "5.Save Database\n" RESET);

        printf(RED "Please Enter your choice : " RESET);
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                create_database(hash_table, file_list);
                break;
            case 2:
                display_database(hash_table);
                break;
            case 3:
                printf(CYAN "Enter the word to search : " RESET);

                scanf("%s", word);
                search_database(hash_table, word);
                break;
            case 4:
                printf(CYAN "Enter the filename : " RESET);
                scanf("%s", file_name);
                update_database(hash_table, &file_list, file_name);
                break;
            case 5:
                printf(CYAN "Enter the backup filename : " RESET);
                scanf("%s", file_name);
                save_database(hash_table, file_name);
                break;
            default:
                printf(RED "Invalid choice\n" RESET);
        }
        printf("Do you want to continue(y/Y) ? ");
        scanf(" %c", &continue_choice);
    } while (continue_choice == 'y' || continue_choice == 'Y');
    return 0;
}