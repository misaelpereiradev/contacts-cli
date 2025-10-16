#include <stdio.h>
#include <stdlib.h>

#include "contact/contact.h"

const char * PROGRAM_NAME = "Contact-App";
const char * AUTHOR = "Misael Pereira";

void welcome();
void print_menu();
int read_option();
void create_contact();
void show_contacts();
void search_contact();
void delete_contact();
void total_contacts();

static ContactNode * contacts = NULL;
static int contact_count = 0;

int main() {
    welcome();

    while (true) {
        print_menu();
        int option = read_option();

        if (option < 0 || option > 5) {
            printf("Invalid option, the value must be between 0 and 5. \n");
            printf("\n");
        }

        if (option == 1) create_contact();
        if (option == 2) show_contacts();
        if (option == 3) search_contact();
        if (option == 4) delete_contact();
        if (option == 5) total_contacts();
        if (option == 0) break;
    }

    free_contacts(&contacts);
    return 0;
}

void welcome() {
    printf("Welcome to the %s :) \n", PROGRAM_NAME);
    printf("Program made by: %s \n", AUTHOR);
    printf("\n");
}


void print_menu() {
    printf("1. Create a contact. \n");
    printf("2. Show all contacts. \n");
    printf("3. Search a contact. \n");
    printf("4. Delete a contact. \n");
    printf("5. Total contacts. \n");
    printf("0. Exit.\n");
    printf("\n");
}

int read_option() {
    int option = 0;
    printf("Please enter a valid option: ");
    scanf("%d", &option);
    return option;
}

void create_contact() {
    printf("Please enter the following data: \n");

    printf("Contact's name: ");
    char * name = (char *) malloc(sizeof(char));
    scanf("%s", name);

    printf("Contact's age: ");
    int age = 0;
    scanf("%d", &age);

    printf("Contact's phone number: ");
    char * phone = (char *) malloc(sizeof(char));
    scanf("%s", phone);

    Contact contact = { name, age, phone };
    push_contact(&contacts, contact);
    contact_count++;

    printf("Contact created succesfully: \n");
    printf("- Name: %s, Age: %d, Phone number: %s \n", name, age, phone);
    printf("Total contacts ever created: %d \n", contact_count);
    printf("\n");
}

void show_contacts() {
    printf("Available contacts: \n");
    print_contacts(&contacts);
    printf("\n");
}

void search_contact() {
    printf("Please enter a contact's name: ");
    char * name = (char *) malloc(sizeof(char));
    scanf("%s", name);

    Contact * contact_found = search_contact_by_name(&contacts, name);

    if (contact_found == NULL) {
        printf("Contact with the name \"%s\" not found. \n", name);
        printf("\n");
        return;
    }

    printf("Contact found: \n");
    printf("- Name: %s, Age: %d, Phone number: %s \n", contact_found->name, contact_found->age, contact_found->phone);
    printf("\n");
}

void delete_contact() {
    printf("Please enter a contact's name: ");
    char * name = (char *) malloc(sizeof(char));
    scanf("%s", name);

    const bool result = delete_contact_by_name(&contacts, name);

    if (!result) {
        printf("Contact with the name \"%s\" not found. \n", name);
        printf("\n");
        return;
    }

    printf("Contact with the name \"%s\" deleted succesfully. \n", name);
    printf("\n");
}

void total_contacts() {
    const int total = count_contacts(&contacts);
    printf("Total conctacts available: %d \n", total);
    printf("\n");
}
