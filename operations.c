#include "search.h"
#include <ctype.h>

// create database
Status create_database(file_list **head, main_node *hash_table[])
{
    file_list *temp = *head;
    char filedata[100];
    char filename[20];
    int index;

    if (temp == NULL)
    {
        printf("ERROR: Empty nodes.\n");
        return failure;
    }
    while (temp != NULL)
    {
        strcpy(filename, temp->filename);
        FILE *fp = fopen(filename, "r");        // open the txt file and read the data
        if (fp == NULL)
        {
            printf("ERROR: File %s not opened.\n", filename);
            temp = temp->link;
            continue;                       // Skip to next file
        }

        while (fscanf(fp, "%s", filedata) != EOF)
        {
            if (isalpha(filedata[0]))           // check the first index is number or alphabet
            {
                index = tolower(filedata[0]) - 'a';          // Map 'a'-'z' to 0-25 ,calculate the index base on the first charcater
            }
            else
            {
                index = 26;         // if special character means default index 26
            }
            main_node *current_main = hash_table[index];
            main_node *prev_main = NULL;

            // Find existing word or last main_node
            while (current_main != NULL && strcmp(current_main->word, filedata) != 0)
            {
                prev_main = current_main;
                current_main = current_main->next_main_node_link;
            }

            if (current_main == NULL)            // Word not found, create new main_node
            {
                main_node *new_main = malloc(sizeof(main_node));
                sub_node *new_sub = malloc(sizeof(sub_node));
                if (new_main == NULL || new_sub == NULL)
                {
                    free(new_main);              // Free if allocated
                    free(new_sub);
                    printf("ERROR: Memory allocation failed.\n");
                    fclose(fp);
                    return failure;
                }
                strncpy(new_main->word, filedata, sizeof(new_main->word) - 1);   // read the word and other data stored in main_node structure
                new_main->word[sizeof(new_main->word) - 1] = '\0';
                new_main->file_count = 1;           // update the file count
                new_main->next_main_node_link = NULL;
                new_main->sub_node_link = new_sub;

                strncpy(new_sub->file_name, filename, sizeof(new_sub->file_name) - 1);
                new_sub->file_name[sizeof(new_sub->file_name) - 1] = '\0';
                new_sub->word_count = 1;    // update the word count
                new_sub->next_sub_link = NULL;

                if (prev_main == NULL)
                    hash_table[index] = new_main;
                else
                    prev_main->next_main_node_link = new_main;
            }
            else                    // Word exists, update sub_node
            {
                sub_node *current_sub = current_main->sub_node_link;
                sub_node *prev_sub = NULL;

                // Find existing filename or last sub_node
                while (current_sub != NULL && strcmp(current_sub->file_name, filename) != 0)
                {
                    prev_sub = current_sub;
                    current_sub = current_sub->next_sub_link;
                }

                if (current_sub != NULL)        // Filename found
                {
                    current_sub->word_count++;
                }
                else                             // Add new sub_node
                {
                    sub_node *new_sub = malloc(sizeof(sub_node));
                    if (new_sub == NULL)
                    {
                        printf("ERROR: Memory allocation failed.\n");
                        fclose(fp);
                        return failure;
                    }

                    strncpy(new_sub->file_name, filename, sizeof(new_sub->file_name) - 1);
                    new_sub->file_name[sizeof(new_sub->file_name) - 1] = '\0';
                    new_sub->word_count = 1;
                    new_sub->next_sub_link = NULL;

                    if (prev_sub == NULL)
                        current_main->sub_node_link = new_sub;
                    else
                        prev_sub->next_sub_link = new_sub;

                    current_main->file_count++;
                }
            }
        }
        fclose(fp);
        temp = temp->link;  // update main node link with next main_node link
    }
    return success;
}

#define SIZE 26

// display data base
void display_data(main_node*hash_table[27])
 {
     printf("\n+---------------------------------------------------------------------------------------------------------+\n");
     printf("| %-5s | %-15s | %-10s | %-50s |\n", "Index", "Word", "File Count", "File Names (Count)");
     printf("+---------------------------------------------------------------------------------------------------------+\n");
     for (int i = 0; i < 27; i++)
     {
         if (hash_table[i] != NULL)   // travers the hash table index one by one print the main_node data and sub_node data
         {
             main_node *main_node = hash_table[i];
             while (main_node != NULL)
             {
                 printf("| %-5d | %-15s | %-10d | ", i, main_node->word, main_node->file_count);
                 sub_node *sub_node = main_node->sub_node_link;
                 if (sub_node != NULL)
                 {
                     while (sub_node != NULL)       // traverse through the sub node and print sub node data
                     {
                         printf("%s (%d)", sub_node->file_name, sub_node->word_count);
                         sub_node = sub_node->next_sub_link;
                         if (sub_node != NULL)
                             printf(", ");
                     }
                 }
                 else
                 {
                     printf("N/A");
                 }
                 printf(" |\n");
                 main_node = main_node->next_main_node_link;    
             }
         }
     }
     printf("+---------------------------------------------------------------------------------------------------------+\n");
 }

// search the word in data base
int search_data(main_node *hash_table[])
{
    char word[50];                  // Larger buffer for safety
    printf("Enter the word to search in data_base: ");
    scanf("%s",word);
    int index;
    if (isalpha(word[0]))
    {
        index = tolower(word[0]) - 'a';          // Map 'a'-'z' to 0-25
    }
    else
    {
        index = 26;             // for special characters default use index 26
    }

    if (hash_table[index] == NULL)
    {
        printf("ERROR: Data Not Found.\n");
        return failure;
    }

    main_node *temp = hash_table[index];
    while (temp != NULL)
    {
        if (strcmp(temp->word, word) != 0)  // Compare strings correctly
        {
            temp = temp->next_main_node_link;
        }
        else                                            // Word found
        {
            printf("\n");
            printf("*******************DATA FOUND****************************\n");
           
            printf("The word %s is present in %d file%s\n", temp->word, temp->file_count, temp->file_count == 1 ? "" : "s");
            sub_node *sub_temp = temp->sub_node_link;  // Correct sub-node access
            while (sub_temp != NULL)
            {
                printf("In %s, %d time%s\n", sub_temp->file_name, sub_temp->word_count, sub_temp->word_count == 1 ? "" : "s");
                sub_temp = sub_temp->next_sub_link;
            }
            printf("*********************************************************\n");
             printf("\n");
            return success;
        }
    }

    printf("ERROR: Data Not Found.\n");
    return failure;  // Word not found
}

// save the database
int save_database(main_node *hash_table[])
{
    char file[25];
    printf("Enter the file name to save the database: ");
    scanf("%s",file);
    char *str = strstr(file,".txt");            // check the .txt extension is present or not
    if (str == NULL)
    {
        printf("ERROR: File must have a .txt extension\n");
        return failure;
    }
    FILE *fp = fopen(file,"w");         // open the file in writte mode
    if(fp == NULL)
    {
        printf("ERROR: file not opend\n");
        return failure;
    }
    for (int i = 0; i < 27; i++)            //  read the data base data  and store in txt file
    {
        if (hash_table[i] != NULL)
        {
            main_node *main_node = hash_table[i];
            while (main_node != NULL)
            {
                fprintf(fp,"# %d;%s;%d;", i, main_node->word, main_node->file_count );   

                sub_node *sub_temp = main_node->sub_node_link;
                while(sub_temp != NULL)             // read sub node data
                {
                    fprintf(fp,"%s;%d;",sub_temp ->file_name, sub_temp->word_count);
                    sub_temp = sub_temp->next_sub_link;
                }
                fprintf(fp," #\n");
                main_node = main_node->next_main_node_link;
            }
        }
    }
    fclose(fp);
    return success;
}
    
int update_database(main_node *hash_table[],file_list **file_head)   // udate database
{
    char filename[30];
    FILE *fp;
    while(1)
    {
        printf("Enter the backup filename : ");
        scanf(" %s",filename);
        char *ptr = strstr(filename,".txt");
        if(ptr != NULL && strcmp(ptr,".txt") == 0)
        {
            fp = fopen(filename, "r");      // open file in read mode
            if(fp != NULL)
            {
                char first_char = fgetc(fp);            // read char by char
                if(first_char == EOF)
                {
                    printf("INFO: File is emprty\n");
                    fclose(fp);
                    continue;
                }
                fseek(fp, -2, SEEK_END);
                char last_char = fgetc(fp);
                if(first_char == '#' && last_char == '#')
                {
                    printf("INFO: validation successful..\n");
                    break;
                }
                else
                {
                    printf("ERROR: Inavlid backup file formate\n");

                }
                fclose(fp);
            }
            else
            {
                printf("ERROR: File is not in the current directory\n");
            }
        }
        else
        {
            printf("ERROR : File name must end with .txt\n");
        }
    }
    rewind(fp);         // bring the pointer pointing to the first position 
    int index, file_count, word_count;
    char word[30], file_name[30];
    sub_node *sub;
    while(fscanf(fp, "#%d;%[^;];%d;",&index,word,&file_count) == 3)   // read line by line data
    {
        main_node *new_main = create_main_node(word);  // create new node
        new_main->file_count = file_count;

        for(int i=0;i<file_count;i++)
        {
            fscanf(fp,"%[^;];%d",file_name,&word_count);
            sub_node *new_sub = create_sub_node(file_name);
            new_sub->word_count = word_count;

            delete_file_from_list(file_name,file_head);
            if(new_main -> sub_node_link == NULL)
            {
                new_main->sub_node_link = new_sub;
            }
            else
            {
                sub->next_sub_link = new_sub;
            }
            sub = new_sub;
        }
        fscanf(fp,"#\n");
        insert_data_to_table(new_main,hash_table);
    }
    create_database(file_head,hash_table);
    return success;

}
main_node *create_main_node(char word[])
{
    main_node *new = malloc(sizeof(main_node));  // create new node
    if(new == NULL)
    {
        return NULL;
    }
    // update data
    strcpy(new->word,word);
    new->file_count = 1;
    new->sub_node_link = NULL;
    new->next_main_node_link = NULL;
    return new;
}

sub_node *create_sub_node(char file_name[])
{
    //create a new node
    sub_node *new = malloc(sizeof(sub_node));
    if(new == NULL)
    {
        return NULL;
    }

    //update data
    strcpy(new->file_name,file_name);
    new->word_count = 1;
    new->next_sub_link = NULL;
    return new;

}
int delete_file_from_list(char file_name[], file_list **head)
{
    if(*head == NULL)
    {
        return SUCCESS;
    }
    file_list *tmp = *head;
    file_list *prev = NULL;

    //travers nodes untill reaches NULL
    while(tmp != NULL)
    {
        if((strcmp(tmp->filename, file_name)==0))
        {
            printf("INFO: %s removed from list\n",file_name);
            if(prev == NULL)
            {
                *head = tmp->link;
                free(tmp);
                return 1;
            }
            else
            {
                prev ->link = tmp->link;
                free(tmp);
                return 1;
            }
        }
        prev=tmp;
        tmp=tmp->link;
    }
    return 0;
}
int insert_data_to_table(main_node *new, main_node *Hash[])
{
     int index = find_index(new -> word[0]);  // Get index

    if(Hash[index]== NULL)  // If particular index link is NULL
    {
        Hash[index]= new;
        return SUCCESS;
    }

    main_node *temp = Hash[index];
    
    // Traverse till reaches last main node
    while(temp -> next_main_node_link != NULL)  
    {
        temp = temp -> next_main_node_link;
    }

    temp -> next_main_node_link = new;
    return SUCCESS;
}
int find_index(char ch)     // calculate index
{
    if(ch >= 'a' && ch <= 'z')  // lower case
    {
        return ch - 'a';
    }
    else if(ch >= 'A' && ch <= 'Z')  // Upper case
    {
        return ch - 'A';
    }
    else if(ch >= '0' && ch <= '9')  // Digits
    {
        return 26;
    }
    else  // Puncuations
    {
        return 27;
    }
}
