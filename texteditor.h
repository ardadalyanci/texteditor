#ifndef TEXTEDITOR_H
#define TEXTEDITOR_H


typedef struct {
    char* text;
    int length;
    int capacity;
    int autospace;
} TextEditor;

void expandCapacity(TextEditor *editor, int capacity_needed);
void freeCapacity(TextEditor * editor);
void insertText(TextEditor * editor);
void deleteText(TextEditor * editor);
void printText(const TextEditor *editor);
void saveTextToFile(TextEditor * editor);
void loadTextFromFile(TextEditor *editor);









#endif