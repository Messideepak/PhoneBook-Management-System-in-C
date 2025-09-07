#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/// Structure Declaration
struct Contact {
    char Name[50];
    char Address[50];
    char Mobile[20];
    char Gmail[50];
} list;

/// Global Variables Declaration
FILE *fp, *ftmp;
char search[50];

/// Function Declarations
void addcontact();
void listcontact();
void searchcontact();
void deletecontact();
void editcontact();

/// Helper function to safely read a string
void readString(char *buffer, int size) {
    if (fgets(buffer, size, stdin)) {
        buffer[strcspn(buffer, "\n")] = '\0';  // remove newline
    }
}

int main() {
    int choice;
    printf("\n\n\t\t***************************************************************");
    printf("\n\t\t************ Welcome to Phone Book Management System ***********");
    printf("\n\t\t***************************************************************");
    printf("\n\n\tHere you can add, edit, remove and view your contacts.");
    printf("\n\tPress ENTER to continue...");
    getchar();

menu:
    system("cls||clear"); // works on both Windows (cls) & Linux/macOS (clear)

    printf("\n\n\t\t---------------------- MAIN MENU ----------------------");
    printf("\n\t\t[1] Add a new contact");
    printf("\n\t\t[2] List all contacts");
    printf("\n\t\t[3] Search a contact");
    printf("\n\t\t[4] Delete a contact");
    printf("\n\t\t[5] Edit a contact");
    printf("\n\t\t[0] Exit");
    printf("\n\t\t-------------------------------------------------------");
    printf("\n\tEnter choice: ");
    scanf("%d", &choice);
    getchar(); // consume newline

    switch (choice) {
        case 0:
            printf("\nExiting program... Goodbye!\n");
            exit(0);
        case 1:
            addcontact();
            break;
        case 2:
            listcontact();
            break;
        case 3:
            searchcontact();
            break;
        case 4:
            deletecontact();
            break;
        case 5:
            editcontact();
            break;
        default:
            printf("\nInvalid choice.");
            break;
    }

    printf("\n\n1. Main Menu");
    printf("\n2. Exit");
    printf("\nEnter choice: ");
    scanf("%d", &choice);
    getchar();

    if (choice == 1) {
        goto menu;
    } else {
        exit(0);
    }

    return 0;
}

/// Function to add a new contact
void addcontact() {
    int N, i;

    fp = fopen("project.txt", "a");
    if (fp == NULL) {
        printf("\nFile could not be opened.");
        exit(1);
    }

    printf("\nHow many records do you want to save? ");
    scanf("%d", &N);
    getchar();

    for (i = 0; i < N; i++) {
        printf("\n--- Enter Contact %d ---\n", i + 1);

        printf("Name: ");
        readString(list.Name, sizeof(list.Name));

        printf("Address: ");
        readString(list.Address, sizeof(list.Address));

        printf("Mobile: ");
        readString(list.Mobile, sizeof(list.Mobile));

        printf("Gmail: ");
        readString(list.Gmail, sizeof(list.Gmail));

        fwrite(&list, sizeof(struct Contact), 1, fp);
    }

    fclose(fp);
    printf("\nContact(s) saved successfully!\n");
}

/// Function to list all contacts
void listcontact() {
    fp = fopen("project.txt", "r");
    if (fp == NULL) {
        printf("\nNo contacts found.\n");
        return;
    }

    printf("\n--- LIST OF CONTACTS ---\n");
    while (fread(&list, sizeof(struct Contact), 1, fp) == 1) {
        printf("\nName   : %s", list.Name);
        printf("\nAddress: %s", list.Address);
        printf("\nMobile : %s", list.Mobile);
        printf("\nGmail  : %s", list.Gmail);
        printf("\n------------------------------\n");
    }

    fclose(fp);
    printf("\nPress ENTER to return...");
    getchar();
}

/// Function to search a contact
void searchcontact() {
    int count = 0;

    fp = fopen("project.txt", "r");
    if (fp == NULL) {
        printf("\nNo contacts found.\n");
        return;
    }

    printf("\nEnter name or mobile number to search: ");
    readString(search, sizeof(search));

    while (fread(&list, sizeof(struct Contact), 1, fp) == 1) {
        if (strcasecmp(list.Name, search) == 0 || strcmp(list.Mobile, search) == 0) {
            count++;
            printf("\n--- Contact Found ---\n");
            printf("Name   : %s\n", list.Name);
            printf("Address: %s\n", list.Address);
            printf("Mobile : %s\n", list.Mobile);
            printf("Gmail  : %s\n", list.Gmail);
        }
    }

    if (count == 0) {
        printf("\nNo matching record found.\n");
    }

    fclose(fp);
    printf("\nPress ENTER to return...");
    getchar();
}

/// Function to edit a contact
void editcontact() {
    char edit[50];
    int found = 0;

    fp = fopen("project.txt", "r");
    if (fp == NULL) {
        printf("\nNo contacts found.\n");
        return;
    }

    ftmp = fopen("temp.txt", "w");
    if (ftmp == NULL) {
        printf("\nError creating temporary file.\n");
        fclose(fp);
        return;
    }

    printf("\nEnter the name of the contact to edit: ");
    readString(edit, sizeof(edit));

    while (fread(&list, sizeof(struct Contact), 1, fp) == 1) {
        if (strcasecmp(list.Name, edit) == 0) {
            found = 1;
            printf("\nEditing contact...\n");

            printf("New Name: ");
            readString(list.Name, sizeof(list.Name));
            printf("New Address: ");
            readString(list.Address, sizeof(list.Address));
            printf("New Mobile: ");
            readString(list.Mobile, sizeof(list.Mobile));
            printf("New Gmail: ");
            readString(list.Gmail, sizeof(list.Gmail));
        }
        fwrite(&list, sizeof(struct Contact), 1, ftmp);
    }

    fclose(fp);
    fclose(ftmp);

    remove("project.txt");
    rename("temp.txt", "project.txt");

    if (found)
        printf("\nContact updated successfully!\n");
    else
        printf("\nContact not found.\n");
}

/// Function to delete a contact
void deletecontact() {
    char del[50];
    int found = 0;

    fp = fopen("project.txt", "r");
    if (fp == NULL) {
        printf("\nNo contacts found.\n");
        return;
    }

    ftmp = fopen("temp.txt", "w");
    if (ftmp == NULL) {
        printf("\nError creating temporary file.\n");
        fclose(fp);
        return;
    }

    printf("\nEnter the name of the contact to delete: ");
    readString(del, sizeof(del));

    while (fread(&list, sizeof(struct Contact), 1, fp) == 1) {
        if (strcasecmp(list.Name, del) != 0) {
            fwrite(&list, sizeof(struct Contact), 1, ftmp);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(ftmp);

    remove("project.txt");
    rename("temp.txt", "project.txt");

    if (found)
        printf("\nContact deleted successfully!\n");
    else
        printf("\nContact not found.\n");
}
