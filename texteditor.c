#include "texteditor.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void expandCapacity(TextEditor *editor, int capacity_needed){
    if(editor->capacity == 0){
        if(capacity_needed > 64){
            editor->capacity = capacity_needed +1;
            editor->text = (char*) malloc(editor->capacity * sizeof(char));
            if (editor->text == NULL){ 
            printf("Fatal Error: Memory allocation failed."); 
            exit(1);
            }
            editor->text[0] = '\0';
        }
        else{
            editor->capacity = 65;
            editor->text = (char*) malloc(editor->capacity * sizeof(char));
           if (editor->text == NULL){ 
            printf("Fatal Error: Memory allocation failed."); 
            exit(1);
            }
            editor->text[0] = '\0';
        }
    }
    else if (editor->capacity - editor->length < capacity_needed){
        int capacity = editor->capacity;
        while(capacity - editor->length < capacity_needed){
            capacity = 2 * capacity;
        } 
        editor->capacity = capacity;
        char* temp = (char*) realloc(editor->text, editor->capacity * sizeof(char));
        if (temp !=NULL) editor->text = temp;
        else printf("Warning: Could not expand memory! Data is safe but no more can be added.\n ");
    }
}

void freeCapacity(TextEditor *editor){
    if(editor->text != NULL){
        free(editor->text);
    }
    editor->text = NULL;
    editor->length = 0;
    editor->capacity = 0;
    printf("Memory successfully freed.\n");
}

void insertText(TextEditor *editor){
    printf("\n------ Current Progress -------\n");
    printText(editor);
    char userInput[2048];
    
    printf("\nEnter the text you want to add: \n");
    fgets(userInput, 2048, stdin);
    userInput[strcspn(userInput, "\n")] = '\0' ;
    int countlen = strlen(userInput);
    if(countlen == 0) return;
    if(editor->autospace == 1 && editor->length > 0){
    countlen ++;
    expandCapacity(editor, countlen);
    strcat(editor->text, " ");
    strcat(editor->text, userInput);
    editor->length += countlen;
    }
    else{
    expandCapacity(editor, countlen);
    strcat(editor->text, userInput);
    editor->length += countlen;
    }
    
}

void deleteText(TextEditor *editor){

    if (editor->text == NULL || editor->length == 0){
        printf("Alert: Nothing to delete, editor is already emphty..");
        return;
    }

    printf("\n ------------ Current Progress Before Deletion ------------\n");
    printText(editor);
    int numToDelete;
    while(1){
    printf("\nHow many characters do you want to delete from end? To exit (0). \n");
    if(scanf("%d", &numToDelete) == 1){
        if(numToDelete == 0){
            printf("Nothing is deleted returning to main menu now..");
            return;
            }
        else if(numToDelete < 0){
            printf("Error: Please enter a positive numer can not delete negative count long character..");
            while(getchar() != '\n');
            continue;
        }
        while(getchar() != '\n');
        break;
    }
    else{
        printf("Error: Please enter a valid number!\n");
        while(getchar() != '\n');
        }
    }
    if(numToDelete >= editor->length){
    editor->text[0] = '\0';
    editor->length = 0;
    printf("Success: All has been cleared..\n");
    } 
    else{
        int newLength = editor->length - numToDelete;
        editor->text[newLength] = '\0';
        editor->length = newLength;
        printf("Success: %d characters have been cleared..\n", numToDelete);
    }

    
}


void printText(const TextEditor *editor){

    if(editor->text ==NULL || editor->length == 0){
        fprintf(stderr, "Nothing to print editor is empty already..\n");
        return;
    }
    printf("%s\n", editor->text);

}

void saveTextToFile(TextEditor *editor){
    FILE* f = fopen("not.txt", "w");
    if(f == NULL){
        perror("Error: There was an issue with the file..\n");
        return;
    }   
    if(editor->text == NULL){
        fprintf(stderr, "Nothing to print editor is empty already..\n");
        return;
    }

    if(fputs(editor->text, f) == EOF) perror("Couldnt write to the file.\n");
    else printf("Success saved to not.txt file..\n");

    fclose(f);

}

void loadTextFromFile(TextEditor *editor){

    FILE *f = fopen("not.txt", "r");
    if(f == NULL){
        printf("No previous file found starting fresh!\n");
        return;
    }
    fseek(f, 0, SEEK_END);
    long filesize = ftell(f);
    fseek(f, 0, SEEK_SET);
    
    if(filesize > 0){
        expandCapacity(editor, (int) filesize);
        size_t realsize = fread(editor->text, 1, filesize,f );
        editor->text[realsize] = '\0';
        editor->length = (int) realsize;
        printf("Successfully %zu characters loaded from file..\n", realsize);
        return;
    }
    printf("File was empty starting fresh!\n");
    
}