#ifndef SEARCH_H
#define SEARCH_H
#define SUCCESS 0
#define FAILURE 1
#define MAX_WORD_LEN 100

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
// file node structure
typedef struct filenama_node
{
    char filename[20];
    struct filenama_node *link;
}file_list;
// main_node structure
typedef struct main_node
{
    int file_count;
    char word[20];
    struct main_node *next_main_node_link;
    struct sub_node *sub_node_link;
}main_node;

//subnode structure
typedef struct sub_node
{
    int word_count;
    char file_name[20];
    struct sub_node *next_sub_link; 
}sub_node;
typedef enum status
{
    success,
    failure
}Status;
// read and validation 
int read_and_validdation(int argc,char *argv[],file_list **head);

//create database
Status create_database(file_list **head,main_node *hash_table[]);

// printf data base
void display_data(main_node *hash_table[]);

// search database
int search_data(main_node *hash_table[]);

// save database
int save_database(main_node *hash_table[]);

// update data base
int update_database(main_node *hash_table[],file_list **file_head);
main_node *create_main_node(char word[]);
sub_node *create_sub_node(char file_name[]);
int delete_file_from_list(char file_name[], file_list **head);
int insert_data_to_table(main_node *new, main_node *hash_table[]);
int find_index(char ch);
#endif