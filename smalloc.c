#include <stdlib.h>
#include <stdio.h>
#include "smalloc.h"
#undef malloc
#undef free

struct MyStruct {
    int *add_of_memory;
    int size_of_memory;
    char *folder_add;
    int row_count;
    struct MyStruct *next;
};

struct MyStruct *head = NULL;
int flag = 0;

void give_report() {
    struct MyStruct *reader = head;
    
    while (reader != NULL){
        printf("%s file, %d line, %d memory", reader->folder_add, reader->row_count, reader->size_of_memory);
        reader = reader->next;
    }
}

void *override_malloc(int x, char *folder, int row) {
    
    
    if (flag == 0){
        atexit(give_report);
        flag = 1;
    }
    
    struct MyStruct *s1 = malloc(sizeof(struct MyStruct));
    
    
    int *p = malloc(x);
    
    s1->add_of_memory = p;
    s1->size_of_memory = x;
    s1->folder_add = folder;
    s1->row_count = row;
    s1->next = head;
    
    head = s1;
    
    printf("\nSistem Ele Gecirildi!\n%s dosyasindan\n%d.satirinda\n%d kadar bellek calindi!\n", folder, row, x);
    
    return p;
    
}
void override_free(void *memory_address) {
    
    struct MyStruct *reader = head;
    struct MyStruct *follower = NULL;
    
    while (reader != NULL){
        
        if (reader->add_of_memory == memory_address){
            break;
        }
        else{
            
            follower = reader;
            reader = reader->next;
            
        }
    }
    if (reader == NULL){
        return;
    }
    if (follower == NULL){
        head = reader->next;
    }
    else {
        follower->next = reader->next;
    }
    
    free(reader);
    free(memory_address);
}



