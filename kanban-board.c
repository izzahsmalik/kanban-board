#include <stdio.h>
#include <stdlib.h>
#include <string.h>
 
#define MAX_LEN 100
 
//item: single task inside list (singularly linked - for next item)
typedef struct itemNode {
    char name[MAX_LEN];
    struct itemNode *next;
} ItemNode;
 
//list: named column on the board (doubly linked - for previous/next list)
typedef struct listNode {
    char board[MAX_LEN];
    ItemNode *items;        //pointer to the first item in the list
    struct listNode *next;
    struct listNode *prev;
} ListNode;
 
ListNode *start = NULL; //global pointer to the start of the list
 
void clearScreen(void);
void menu(void);
void newFile(void);
void loadFile(void);
void deleteFile(void);
void display(void);
void saveFile(void);
void editList(void);
void editBoard(void);
void displayascii(void);
void pause(void);
void freeMemory(void);

ListNode  *findList(const char *name);
ItemNode  *findItem(ListNode *list, const char *name);
void       appendItem(ListNode *list, ItemNode *newItem);
 
int main(void) {
    menu();
    return 0;
}
 
void clearScreen(){
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
ListNode *findList(const char *name){
    ListNode *temp = start;
    while (temp != NULL){
        if (strcmp(temp->board, name) == 0) //refactored search 
        return temp;
        temp = temp->next;
    }
    return NULL;
}
 
ItemNode *findItem(ListNode *list, const char *name){
    ItemNode *item = list->items;
    while (item != NULL){
        if (strcmp(item->name, name) == 0) //refactored search
        return item;
        item = item->next;
    }
    return NULL;
}
 
void appendItem(ListNode *list, ItemNode *newItem){
    if (list->items == NULL){ list->items = newItem; return; }//refactored append
    ItemNode *t = list->items;
    while (t->next) t = t->next;
    t->next = newItem;
}
void menu(){
    int choice;
    while (1){
        clearScreen();
        printf("1. Display board\n");
        printf("2. Load board from a file\n");
        printf("3. Edit list\n");
        printf("4. Edit board\n");
        printf("5. Save board to a file\n");
        printf("6. Delete File\n");
        printf("0. Exit\n");
        printf("Pls select an option: ");
        scanf("%d", &choice);
        switch (choice){
            case 1:
                display();
                break;
            case 2:
                loadFile();
                break;
            case 3:
                editList();
                break;
            case 4:
                editBoard();
                break;
            case 5:
                saveFile();
                break;
            case 6:
                deleteFile();
                break;
            case 0:
                exit(0);
            default:
                printf("Invalid choice. Please try again.");
                pause();
                break;
        }
    }
}
 
void newFile(){ // file is saved to the location program is executed from, ie desktop etc
    clearScreen();
    printf("Enter the new filename: ");
    char filename[MAX_LEN];
    scanf("%99s", filename);
    FILE *fp = fopen(filename, "w");
    if (fp == NULL){
        printf("Error creating file. Please check the filename and try again.");
        pause();
    } else {
        fclose(fp);
    }
}
 
void loadFile(){
    clearScreen();
    printf("Enter the filename to load: ");
    char filename[MAX_LEN];
    scanf("%99s", filename);
    
    if (strcasecmp(filename, "doorhole") == 0){ displayascii(); 
        return; }
    if (strcasecmp(filename, "new") == 0){ newFile(); 
        return; 
}
    freeMemory(); //clear existing board from memory before loading new one
    FILE *fp = fopen(filename, "r");
    if (fp == NULL){
        printf("Error opening file. Please check the filename and try again.");
        pause();
        return;
    }
 
    char line[MAX_LEN]; //buffer to read lines from file
    ListNode *tail = NULL; //track the tail to append nodes in order
    ListNode *currentList = NULL; //tracks which list we r currently adding items to
 
    while (fgets(line, sizeof(line), fp)){ //read line by line
        line[strcspn(line, "\n")] = '\0'; //fgets keeps the \n, strip it or string comparisons will fail later
        if (strlen(line) == 0) continue;  //skip blank lines in the file
 
        if (line[0] != ' '){
            //no leading space = itis a list name
            ListNode *newNode = (ListNode *)malloc(sizeof(ListNode));//allocate memory for new node
            if (newNode == NULL) break;//guard against malloc failure
            strncpy(newNode->board, line, MAX_LEN - 1);//copy line to node's board
            newNode->board[MAX_LEN - 1] = '\0';//ensure null termination
            newNode->items = NULL;
            newNode->next = NULL;//new node points to nothing yet
            newNode->prev = tail; //double linked
 
            if (start == NULL){//first node — both start and tail point to it
                start = newNode;
                tail = newNode;
            } else { //subsequent nodes — tag onto the end
                tail->next = newNode;//insert node at the end of the list
                tail = newNode;//update tail to point to the new node
            }
            currentList = newNode;
 
        } else {
            //leading space = its an item belonging to the current list
            if (currentList == NULL) continue; //safety check (no list to add to yet)
            ItemNode *newItem = (ItemNode *)malloc(sizeof(ItemNode)); //allocate memory for new item
            if (newItem == NULL) break; //guard against malloc failure
            strncpy(newItem->name, line + 1, MAX_LEN - 1); //copy item name, +1 skips thee leading space
            newItem->name[MAX_LEN - 1] = '\0'; //ensure null termination
            newItem->next = NULL; //new item points to nothing yet
            appendItem(currentList, newItem);
        }
    }
    fclose(fp);
}
 
void deleteFile(){
    clearScreen();
    printf("Enter the filename to delete: ");
    char filename[MAX_LEN];
    scanf("%99s", filename);
    if (strcmp(filename, "main.c") == 0){ //me being stupid protection (haha lol)
        printf("Cannot delete the main file. Nice try though :)");
        pause();
        return;
    }
    if (remove(filename) == 0){ //remove function part of stdio.h
        printf("File deleted successfully.\n");
    } else {
        printf("File not found.");
    }
    pause();
}
 
void display() {
    clearScreen();
    ListNode *temp = start;
 
    if (temp == NULL) {
        printf("The board is currently empty. Load a file first!\n");
    } else {
        while (temp != NULL) {
            printf("%s\n", temp->board); //print list name
            ItemNode *item = temp->items;
            while (item != NULL) {
                printf(" %s\n", item->name); //print each item indented
                item = item->next;
            }
            temp = temp->next;
        }
    }
    pause();
}
 
void saveFile(){
    clearScreen();
    printf("Enter filename to save as/overwrite: ");
    char filename[MAX_LEN];
    scanf("%99s", filename);
    FILE *fp = fopen(filename, "w");
    if (fp == NULL){
        printf("Error saving file.");
        pause();
        return;
    }
    ListNode *temp = start; //start at thee first list
    while (temp != NULL){
        fprintf(fp, "%s\n", temp->board); //write list name
        ItemNode *item = temp->items; //start at first item in this list
        while (item != NULL){
            fprintf(fp, " %s\n", item->name); //write item with leading space
            item = item->next; //move to next item
        }
        temp = temp->next; //move to next list
    }
    fclose(fp);
    printf("Board saved successfully.\n");
    pause();
}
 
void editList(){
    clearScreen();
    printf("Enter the name of the list to edit: ");
    char listName[MAX_LEN];
    scanf(" %[^\n]", listName); //read full line including spaces
 
    //search for the list
    ListNode *list = findList(listName);
    if (list == NULL){ 
        printf("Can't find list.\n"); 
        pause(); 
        return; }
 
    //submenu
    int choice;
    while (1){
        clearScreen();
        printf("Editing list: %s\n", list->board);
        printf("1. Edit an item\n");
        printf("2. Add a new item\n");
        printf("3. Delete an item\n");
        printf("4. Return to main menu\n");
        printf("Pls select an option: ");
        scanf("%d", &choice);
 
        if (choice == 1){
            //edit item
            printf("Enter the name of the item to edit: ");
            char itemName[MAX_LEN];
            scanf(" %[^\n]", itemName);
            ItemNode *item = findItem(list, itemName);
            if (item == NULL){ printf("Can't find item.\n"); pause(); 
            } else { 
                printf("Enter new name: "); 
                scanf(" %[^\n]", item->name); } //overwrite name directly
 
        } else if (choice == 2){
            //add item
            printf("Enter the name of the new item: ");
            ItemNode *newItem = (ItemNode *)malloc(sizeof(ItemNode));
            if (newItem == NULL) return;
            scanf(" %[^\n]", newItem->name);
            newItem->next = NULL;
            appendItem(list, newItem);
 
        } else if (choice == 3){
            //delete a nitem
            printf("Enter the name of the item to delete: ");
            char itemName[MAX_LEN];
            scanf(" %[^\n]", itemName);
            ItemNode *prev = NULL;
            ItemNode *item = list->items;
            while (item != NULL){
                if (strcmp(item->name, itemName) == 0) break;
                prev = item;
                item = item->next;
            }
            if (item == NULL){ printf("Can't find item.\n"); pause(); 
            } else {
                if (prev == NULL) list->items = item->next; //it was the first item
                else prev->next = item->next;
                free(item);
                printf("Item deleted.\n");
                pause();
            }
 
        } else if (choice == 4){
            return; //back to main menu
        } else {
            printf("Invalid choice. Try again.");
            pause();
        }
    }
}
void editBoard(){
    int choice;
    while (1){
        clearScreen();
        printf("1. Edit the name of a list\n");
        printf("2. Add a new list\n");
        printf("3. Delete a list\n");
        printf("4. Return to main menu\n");
        printf("Pls select an option: ");
        scanf("%d", &choice);
 
        if (choice == 1){
            //edit list name
            printf("Enter the name of the list to edit: ");
            char listName[MAX_LEN];
            scanf(" %[^\n]", listName);
            ListNode *temp = findList(listName);
            if (temp == NULL){ printf("Can't find list.\n"); 
                pause(); 
            } else { 
                printf("Enter new name: "); 
                scanf(" %[^\n]", temp->board); } //overwrite name directly
 
        } else if (choice == 2){
            //add new list
            printf("Enter the name of the new list: ");
            ListNode *newNode = (ListNode *)malloc(sizeof(ListNode));
            if (newNode == NULL) return;
            scanf(" %[^\n]", newNode->board);
            newNode->items = NULL;
            newNode->next = NULL;
 
            if (start == NULL){
                newNode->prev = NULL;
                start = newNode;
            } else {
                ListNode *temp = start;
                while (temp->next != NULL) temp = temp->next; //walk to end
                temp->next = newNode;
                newNode->prev = temp; //doubly linked
            }
 
        } else if (choice == 3){
            //delete a list
            printf("Enter the name of the list to delete: ");
            char listName[MAX_LEN];
            scanf(" %[^\n]", listName);
            ListNode *temp = findList(listName);
            if (temp == NULL){ printf("Can't find list.\n"); 
                pause(); 
            } else {
                if (temp->prev != NULL) temp->prev->next = temp->next; //skip over this node
                else start = temp->next; //it was the first list
                if (temp->next != NULL) temp->next->prev = temp->prev; //fix prev pointer
                free(temp);
                printf("List deleted.\n");
                pause();
            }
 
        } else if (choice == 4){
            return; //back to main menu
        } else {
            printf("Invalid choice. Please try again.");
            pause();
        }
    }
}
void displayascii(){
    clearScreen();
    printf("Drake, where's the board?\n");
    printf("\n\n\n");
    printf("                                                                               $&&&&&&                              X$&$$&&&$$&$                              \n");
    printf("                                                                            $$$$&$&&&&&&                        XX$&&&&&&&&&&&$$$$&&                          \n");
    printf("                                                                          X$$$$$&&&&&&&&&                       $$$$&&&&&&&&&&&&&&$$$                         \n");
    printf("                                                                         $$$$$$$&&$$$X$$&&                     $$$$$$$&&&&&&&&&&&&&$$$                        \n");
    printf("                                                                         $$$$$$$x$$$XxxX$&                    X$$$$$$$&&&$&&&&&&&&&&$$$                       \n");
    printf("                                                                          $$$&&$:::;;x$$X$                    XXX$$$$$$$$$&$$&&&&&&&&&$X                      \n");
    printf("                                                                          X$$$$+;XXX++XXXX                    $$$$$$$$$$$$$$$$$$$$$&&$$$                      \n");
    printf("                                                                           $$&$;+Xxx;:+Xxx                    $X$$$$$$$$$$$$$$$$$$$$$$$$                      \n");
    printf("                                                                            ++$+;;;;;xXXxx                     +x$$$$$$$$$$$$$&$$$$$$$$X                      \n");
    printf("                                                                            ;;:+;;;;;;+XXXX                    ;;X$$$$&&$$$$$&&&&&&$$$$                       \n");
    printf("                                                                               +;;+;;++xxXX                     ;x$+$$$$$$&&&&&&||&&&$                       \n");
    printf("                                                                                ;;++++++xX$                     ;;Xxx+$$$&&!&&&&&&&&                        \n");
    printf("                                                                                 ;;;++xXXXX$$                   ;;;;;+X$$&&!&&&&&&&&                        \n");
    printf("                                                                                  ;;+++++X$$XXXXXXx              ;;;;;;;X$$$$&&!&&&&&&&                       \n");
    printf("                                                                                 xX;++:+$XXXXxXXXXXXXX            xxx;;;;;;;;+++x$XxX                         \n");
    printf("                                                                               ;;+xx$$XxxxXXxX$XXXXXXX$X             ;;;;;;;;;:;;:$$$$$X                      \n");
    printf("                                                                            ++x;xxxxxxxxxxxxxXXxXXXXXXXX$              ;;;;;;;::&$$$$$$$$&X                   \n");
    printf("                                                                          ++xx+:xxxxxxxxxxxxxXXXXXXXXXXX$X              ;;;;;:$$$$$$$$$$$$$$$                 \n");
    printf("                                                                         ;xxx+xxxxxxxxxxxxxxxxXXXXXXXXXXX$               ;::&$$$$$$$$$$$$$$$$$                \n");
    printf("                                                                        x+xx+xxxxxxxxxxxxxxxxxXXXXXXXXXXX$$            $$$$$$$$$$$$$$$$$$$$$$&x              \n");
    printf("                                                                        ++x+xxxxxxxxxxxxxxxxxXXXxxxXXXXXX$$$            $$$$$$$$$$$$$$$$$$$$$$&$X             \n");
    printf("                                                                        ;+++xxxxxxxxxxxxxXxxXXX$xxxXXXXXX$$$           x$$$$$$$$$$$$$$$$$$$$$$&$$             \n");
    printf("                                                                       ;;X+x++xxxxxxxxxxxxXXXXXXxxXXXXXXXXX            x$$$$$$$$$$$$$$$$$$$$$$$&$             \n");
    printf("                                                                       x+xxxx+xxxxxxxxxxxxxXXXXXXX$$$$$$$$$           xX$$$$$$$&$$$$$$$$$$$$$$$&&$            \n");
    printf("                                                                       +xxxx++xxxxxxxxxxxxxXXXXX;.::;;+++x           +x$$$$$$$$$$$$$$$$$$$$$$$$&&$            \n");
    printf("                                                                       ;xxxx++xxxxxxxXxxxxXxXXX::::;;;+++x           +XXX$$$$$$$$$$$$$$$$$$$$$$&&&$           \n");
    printf("                                                                       X$$$$xxxxxxxxxXXxxxXxXXX::::;;;+++x           ;xX$$$$$$$$$$$$$$$$$$$$$$$$&$$           \n");
    printf("                                                                      :.::::+xxxxxxxxxXxxxXXxXX:::;;;;+++           +;+x$$$$$$$$&$$$$$$$$$$$$$$$$$$           \n");
    printf("                                                                      .::+:;+xxxxxxxxxXXxxXXxXX::::;;++xx           +++$$$$$$$$$$$$$$$$$$$$$$$$$&$$           \n");
    printf("                                                                      .:::;+xxxxxxxxxxXXxxXXXXX:::;;+++xx           ;;+$$X$$$$$$$$$$$$$$$$$$$$$$&&$           \n");
    printf("                                                                      .::::;+xxxxxxxxxxXXxXXXXX:::;;++xxX           x;$XxXX$$$$$$$$$$$$$$$$$$$$$&$&           \n");
    printf("                                                                      ::;;;++xxxxxxxxxxXXXXXXX::::;+++xX            ;;X++xXX$$$$$$$$$$$$XXXX$&&&&$$           \n");
    printf("                                                                      :::;;+xXxxxxxxxxxXXXXXX::::;;++xXX            +;;;++X$$$$$$$$::::::;;++xx$$$$$          \n");
    printf("                                                                      ::::;+xXxxxxxxxxxXXXXX:::;;;++x$$$           X+;;+$$$$$$$$$$$;::::;;;++xx$$$$$          \n");
    printf("                                                                      ::::;;+XxxxxxxxxxXXXX::::;;++x$$$X           x+;X$$$$$$$$$$$$;:::;;;;++xx&&$$$          \n");
    printf("                                                                       ::::;++xxxxxxxxxxXX::::;;++X$$XXXX          x+++$$$$$$$$$$$$x:::;;;;++xx$$&&$          \n");
    printf("                                                                       ::::;++XXxxxxXXxXX::::;;++X$XX$XXX         ;X;X$$$$$$$$$$$$$$:::;;;;++xx$$$$$          \n");
    printf("                                                                        ::::;;xXxXxxxxXX::::;;+xX$XXXX$$$         xX+$$$$$$$$$$$$$$$X:;;;;+++xx$&&$$          \n");
    printf("                                                                         ::::;+$$$xxxxx:::;;;+x$$$XX$XXX$         x$X$$$$$$$$$$$$$$$$:::;;+++xx$$$$$          \n");
    printf("                                                                          ::::;+$XxXxX;;;;;++$$XXXX$$X$$          $$$$$$$$$$$$$$$$$X:::;++++xx$$$$$          \n");
    printf("                                                                           :+;+$$$xx:.x++x+x$XXXXXXXXXXX$          $$$$$$$$$$$$$$$$;::;;xx++xx&&$$$          \n");
    printf("                                                                           $+X+;++;;;.X+X$$$$XXXXXXXXX$$&          $$$$$$$$$$$$$$$$$;;;;:++++xX&:$$$          \n");
    printf("                                                                           $$$$+;;;+++X+X$$XXXXX$$$&$$$$&          $$$$$$$$$$$$$$$$+:;;;::::;X$;$$$$          \n");
    printf("                                                                          $$$x++++++++x$&&&&$$$&&&&&&&&&&$         $$$$$$$$$$$$$$$$;:::::;;;;;;;;$$$          \n");
    printf("                                                                         $$$++$+++;++x$$$$&$$$$$$$&&&&&&&&         $$$$$$$$$$$$$$$:::::;;;;;;;+..&&X;         \n");
    printf("                                                                         $$$$+++++++X$XX$$$$&$&$$$&&&&&&&$&        $$$$$$$$$$$$&&&:  : . .      ;;&$          \n");
    printf("                                                                        $$$$$$X+$$+X$$XXX$&&&$$$$$&&&&&&$&         $$$$$$$$$$$$$&;:        .    ;;;;:;        \n");
    printf("                                                                        $$$$$$$&XXx$$$$$XX$$$$$$$$&&&&&&&x         $$$$$$$$$$$$.::: .    :  :.+;;;;$          \n");
    printf("                                                                       $$$$$$$$$&$$$$$$$$$$$$$$$$$$$&&&&&$         $$$$$$$$$$$$$$:: .:;;;;;;;;;;;;x:          \n");
    printf("\n\n\n");
    pause();
}
void pause(void){
    printf("\n[Press Enter to continue]");
    getchar(); // catch newline char
    getchar(); 
}
void freeMemory(void) {
    ListNode *list = start;
    while (list != NULL) {
        ItemNode *item = list->items;
        while (item != NULL) { //free each item in the list
        ItemNode *nextItem = item->next;
        free(item);
        item = nextItem;
    }
        ListNode *nextList = list->next;//free the list itself after its items are freed
        free(list);
        list = nextList;
    }
    start = NULL;
}