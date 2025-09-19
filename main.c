/**************************************************************************************************
 * project:inverter search
 * author:Lokesh k.m
 * data : 19/09/2025
 **************************************************************************************************/
#include "search.h"
//read and validation
int read_and_validdation(int argc, char *argv[], file_list **head) {
    if (argc == 1) 
    {
        printf("ERROR: No arguments passed.\n");
        return FAILURE;
    }
    int i = 1;
    while (i < argc)
    { 
        char *str = strstr(argv[i], ".txt");   // check the file having a .txt extension or not
        if (str != NULL && strcmp(str, ".txt") == 0)
        {
            FILE *fp = fopen(argv[i], "r+");            // open the file in r+ mode
            if (fp == NULL) {
                printf("ERROR: %s file could not be opened.\n", argv[i]);  // file not opened
                return FAILURE;
            }
            // Check if file is empty
            fseek(fp, 0, SEEK_END);
            long file_size = ftell(fp);
            if (file_size == 0) 
            {
                printf("ERROR: %s is empty.\n", argv[i]);      // Specific error for empty file
                fclose(fp);
                return FAILURE;
            }
            fclose(fp);                 // Close file to prevent leaks
            file_list *new = malloc(sizeof(file_list));
            if (new == NULL) {
                printf("ERROR: Memory allocation failed.\n");
                return FAILURE;
            }
            strcpy(new->filename, argv[i]); 
            new->link = NULL;
            file_list *temp = *head;
            file_list *prev = NULL;
            while (temp != NULL)
            { 
                if (strcmp(new->filename, temp->filename) == 0) 
                {
                    printf("ERROR: Duplicate file %s found.\n", new->filename);
                    free(new);
                    return FAILURE;
                }
                prev = temp;
                temp = temp->link;
            }
            if (*head == NULL) 
            {
                *head = new;     // insert file names in linked list
            }
            else 
            {
                prev->link = new;   // Append to the last node
            }
        }
        i++;
    }
    return SUCCESS;
}

void print_list(file_list **head)           // print the linked list data
{
    file_list *temp = *head;
    if(*head == NULL)
    {
        printf("ERROR:List is Empty.\n");
        return ;
    }
    printf("Head-->");
    while(temp != NULL)         // travers the nodes print the node data
    {
        printf("%s-->",temp->filename);
        temp = temp->link;
    }
    printf("\n");

}
int main(int argc,char *argv[])
{
    file_list *head = NULL;
    main_node *hash_table[] ={0}; 
    if(read_and_validdation(argc,argv,&head) == 1)          // read and validation
    {
        printf("ERROR: validation failed.\n");
        return FAILURE;
    }
    else
    {
        print_list(&head);
    }

    while (1)
    {
        // display menu 
        printf("select option:\n");
        printf("1.Create database\n2.Display database\n3.Search database\n4.Save data base\n5.Update database\n6.Exit\n");
        int option;
        printf("select option: ");
        scanf("%d",&option);
        switch(option)
        {
            case 1:
                printf("******************selected create database*************************\n");
                main_node **hash_table = malloc(27*sizeof(main_node*));
                if(create_database(&head,hash_table) == failure)
                {
                    printf("ERROR: Fail database create.\n");
                    return failure;
                }
                else
                {
                    printf("\n");
                    printf("**************************************************************\n");
                    printf("*                  ");
                    printf("Successfully created database             *\n");
                    printf("*                                                            *\n");
                    printf("**************************************************************\n");
                }
                break;
            case 2:
                printf("********************selected display data base**********************\n");
                display_data(hash_table);
                printf("********************************************************************\n");
                break;
            case 3:
                printf("*******************Selected search database**************************\n");
                if(search_data(hash_table) == failure)
                {
                    printf("ERROR: search database failed.\n");
                    return failure;
                }
                break;
            case 4:
                printf("*******************Selected save database**************************\n");
                if(save_database(hash_table) == failure) 
                {
                    printf("ERROR: Save database failied\n");
                    return  failure;
                }
                else
                {
                    printf("INFO: Save database Sucessfully.\n");
                    return  success;
                }
                break;
            case 5:
                printf("*******************Selected update database**************************\n");
                if(update_database(hash_table,&head) == failure) 
                {
                    printf("ERROR: update database failied\n");
                    return  failure;
                }
                else
                {
                     printf("INFO : Database is updated successfully\n");
                }
                break;
            case 6:
                return failure;
                break;
        }
    }
    
    
}
