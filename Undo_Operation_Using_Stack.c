#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 50      /* maximum number of saved states in the stack */
#define LEN 200     /* maximum length of the text */

/* ---------- Stack (array implementation) ---------- */
char stack[MAX][LEN];   /* each element is one saved version of the text */
int  top = -1;          /* index of the top element, -1 means empty      */

int isEmpty(void) {
    return top == -1;
}

int isFull(void) {
    return top == MAX - 1;
}

/* PUSH: returns 1 on success, 0 if the stack is full (overflow) */
int push(const char *text) {
    if (isFull()) {
        return 0;
    }
    top++;
    strcpy(stack[top], text);
    return 1;
}

/* POP: copies the top element into 'out'. Returns 1 on success, 0 if empty (underflow) */
int pop(char *out) {
    if (isEmpty()) {
        return 0;
    }
    strcpy(out, stack[top]);
    top--;
    return 1;
}

/* ---------- Editor ---------- */
char current[LEN] = "";   /* the text currently in the editor */

void display(void) {
    int i;

    printf("\n-------------------------------------------\n");
    if (current[0] == '\0') {
        printf("Current text : (editor is empty)\n");
    } else {
        printf("Current text : \"%s\"\n", current);
    }

    printf("Stack size   : %d    TOP index : %d\n", top + 1, top);
    printf("Undo history (top first):\n");
    if (isEmpty()) {
        printf("   [stack is empty]\n");
    } else {
        for (i = top; i >= 0; i--) {
            if (stack[i][0] == '\0') {
                printf("   [%d] (empty text)%s\n", i, (i == top) ? "   <-- TOP" : "");
            } else {
                printf("   [%d] \"%s\"%s\n", i, stack[i], (i == top) ? "   <-- TOP" : "");
            }
        }
    }
    printf("-------------------------------------------\n");
}

void enterText(void) {
    char input[LEN];
    int  needSpace;

    printf("Enter text to add: ");
    if (fgets(input, sizeof(input), stdin) == NULL) {
        return;
    }
    input[strcspn(input, "\n")] = '\0';          /* remove the newline */

    if (input[0] == '\0') {
        printf("Nothing entered.\n");
        return;
    }

    needSpace = (current[0] != '\0');            /* put a space between words */
    if (strlen(current) + needSpace + strlen(input) >= LEN) {
        printf("Text is too long! Cannot add.\n");
        return;
    }

    if (!push(current)) {                        /* PUSH the OLD text */
        printf("Stack overflow! Undo history is full (%d states).\n", MAX);
        return;
    }

    if (needSpace) {
        strcat(current, " ");
    }
    strcat(current, input);
    printf("Text added. Previous state pushed onto the stack.\n");
}

void undo(void) {
    char restored[LEN];

    if (!pop(restored)) {                        /* POP */
        printf("Stack is empty! There is nothing to undo.\n");
        return;
    }
    strcpy(current, restored);
    printf("Undo done. Popped the top state and restored it.\n");
}

void clearEditor(void) {
    if (current[0] == '\0') {
        printf("The editor is already empty.\n");
        return;
    }
    if (!push(current)) {                        /* save so Clear can be undone */
        printf("Stack overflow! Undo history is full (%d states).\n", MAX);
        return;
    }
    current[0] = '\0';
    printf("Editor cleared. Use Undo to bring the text back.\n");
}

/* ---------- main ---------- */
int main(void) {
    char line[32];
    int  choice;

    printf("=== UNDO OPERATION - TEXT EDITOR USING STACK ===\n");

    while (1) {
        printf("\n1. Enter text\n2. Undo (POP)\n3. Clear\n4. Display\n5. Exit\n");
        printf("Enter your choice: ");

        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;                               /* end of input */
        }
        choice = atoi(line);

        switch (choice) {
            case 1: enterText();   display(); break;
            case 2: undo();        display(); break;
            case 3: clearEditor(); display(); break;
            case 4: display();                break;
            case 5: printf("Exiting program. Goodbye!\n"); return 0;
            default: printf("Invalid choice! Please enter 1 to 5.\n");
        }
    }
    return 0;
}

OUTPUT:
Enter text to add: Hello
Current text : "Hello"
Stack size   : 1    TOP index : 0
   [0] (empty text)   <-- TOP

Enter text to add: World
Current text : "Hello World"
Stack size   : 2    TOP index : 1
   [1] "Hello"   <-- TOP
   [0] (empty text)

Enter text to add: DSA
Current text : "Hello World DSA"
Stack size   : 3    TOP index : 2
   [2] "Hello World"   <-- TOP
   [1] "Hello"
   [0] (empty text)

Undo done. Popped the top state and restored it.
Current text : "Hello World"
Stack size   : 2    TOP index : 1

Undo done. Popped the top state and restored it.
Current text : "Hello"
Stack size   : 1    TOP index : 0

Editor cleared. Use Undo to bring the text back.
Current text : (editor is empty)
Stack size   : 2    TOP index : 1
   [1] "Hello"   <-- TOP

Undo done.      -> Current text : "Hello"
Undo done.      -> Current text : (editor is empty), Stack size 0, TOP -1
Stack is empty! There is nothing to undo.
Invalid choice! Please enter 1 to 5.
Exiting program. Goodbye!