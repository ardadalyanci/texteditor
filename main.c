#include <stdio.h>
#include <stdlib.h>
#include "texteditor.h"



int main(){
TextEditor myEditor;
myEditor.text = NULL;
myEditor.length = 0;
myEditor.capacity = 0;
myEditor.autospace = 0;

printf("Welcome to the Text Editor!\n");
loadTextFromFile(&myEditor);
while(1){
printf("Please select an option:\n");
printf("1. Insert Text\n");
printf("2. Delete Text\n");
printf("3. Print Text\n");
printf("4. Save Text to File \n");
printf("5. Settings\n");
printf("6. Exit\n");
int choice;
if (scanf("%d", &choice) != 1){
    printf("Invalid input. Please enter a number. \n");
    while(getchar()!='\n');
    continue;
}
else{
while(getchar() != '\n');
}
switch(choice){
    case 1:
        insertText(&myEditor);
        break;
    case 2:
        deleteText(&myEditor);
        break;
    case 3:
        printText(&myEditor);
        break;
    case 4:
        saveTextToFile(&myEditor);
        break;
    case 5:
    int toogle;
        printf("\nAuto-Space is currently %s, Press 9. to toggle it. Press 0 to return: \n", (myEditor.autospace == 1) ? "On" : "Off" );
        while(1){
            if(scanf("%d", &toogle) != 1){
                printf("Error: Please enter a valid integer.\n");
                while(getchar() != '\n');
                continue;
            }
            
            else if (toogle == 9){
                while(getchar() != '\n');
                myEditor.autospace = (myEditor.autospace == 1) ? 0 : 1;
                printf("\nNow Auto-Space is: %s\n", (myEditor.autospace == 1)? "On":"Off");
                break;
            }
            else if(toogle == 0){
                printf("Returning back to the menu...\n");
                break;
            }
        }
        break;
    case 6:
        freeCapacity(&myEditor);
        printf("Exiting the Text Editor Goodbye!\n");
        return 0;
    default:
        printf("Invalid choice. Please select a valid option. \n");

}

}




    return 0;
}