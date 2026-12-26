
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 10
#define NAME_SIZE 50
#define PHONE_SIZE 20

typedef struct Contact {
    char name[NAME_SIZE];
    char phone[PHONE_SIZE];
    struct Contact *next;
} Contact;

Contact *hashTable[TABLE_SIZE] = {NULL};


unsigned int hashFunction(const char *name) {
    unsigned int hash = 0;

    while (*name) {
        hash = (hash * 31 + (unsigned char)*name) % TABLE_SIZE;
        name++;
    }

    return hash;
}


void addContact(const char *name, const char *phone) {
    unsigned int index = hashFunction(name);
    Contact *current = hashTable[index];

    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            snprintf(current->phone, PHONE_SIZE, "%s", phone);
            printf("Contact updated successfully!\n");
            return;
        }

        current = current->next;
    }

    Contact *newContact = malloc(sizeof(Contact));

    if (newContact == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    snprintf(newContact->name, NAME_SIZE, "%s", name);
    snprintf(newContact->phone, PHONE_SIZE, "%s", phone);

    newContact->next = hashTable[index];
    hashTable[index] = newContact;

    printf("Contact added successfully!\n");
}


void searchContact(const char *name) {
    unsigned int index = hashFunction(name);
    Contact *current = hashTable[index];

    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            printf("\nContact Found!\n");
            printf("Name: %s\n", current->name);
            printf("Phone: %s\n", current->phone);
            return;
        }

        current = current->next;
    }

    printf("Contact not found!\n");
}


void deleteContact(const char *name) {
    unsigned int index = hashFunction(name);

    Contact *current = hashTable[index];
    Contact *previous = NULL;

    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            if (previous == NULL) {
                hashTable[index] = current->next;
            } else {
                previous->next = current->next;
            }

            free(current);
            printf("Contact deleted successfully!\n");
            return;
        }

        previous = current;
        current = current->next;
    }

    printf("Contact not found!\n");
}


void displayContacts() {
    int found = 0;

    printf("\n===== CONTACT DIRECTORY =====\n");

    for (int i = 0; i < TABLE_SIZE; i++) {
        Contact *current = hashTable[i];

        while (current != NULL) {
            printf("Name: %-20s Phone: %s\n",
                   current->name, current->phone);

            current = current->next;
            found = 1;
        }
    }

    if (!found) {
        printf("No contacts available.\n");
    }
}


void freeContacts() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        Contact *current = hashTable[i];

        while (current != NULL) {
            Contact *temp = current;
            current = current->next;
            free(temp);
        }

        hashTable[i] = NULL;
    }
}


int main() {
    int choice;
    char name[NAME_SIZE];
    char phone[PHONE_SIZE];

    while (1) {
        printf("\n===== CONTACT DIRECTORY =====\n");
        printf("1. Add Contact\n");
        printf("2. Search Contact\n");
        printf("3. Delete Contact\n");
        printf("4. Display Contacts\n");
        printf("5. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            break;
        }

        if (choice == 5) {
            printf("Exiting Contact Directory...\n");
            break;
        }

        if (choice == 1 || choice == 2 || choice == 3) {
            printf("Enter contact name: ");

            if (scanf(" %49[^\n]", name) != 1) {
                printf("Invalid name!\n");
                break;
            }

            if (choice == 1) {
                printf("Enter phone number: ");

                if (scanf(" %19s", phone) != 1) {
                    printf("Invalid phone number!\n");
                    break;
                }

                addContact(name, phone);
            }
            else if (choice == 2) {
                searchContact(name);
            }
            else {
                deleteContact(name);
            }
        }
        else if (choice == 4) {
            displayContacts();
        }
        else {
            printf("Invalid choice!\n");
        }
    }

    freeContacts();
    return 0;
}
