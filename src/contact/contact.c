#include "contact.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static ContactNode * create_node(Contact contact);

void push_contact(ContactNode ** contacts, Contact contact) {
    ContactNode * current = *contacts;

    if (current == NULL) {
        *contacts = create_node(contact);
        return;
    }

    while (current->next != NULL) current = current->next;
    current->next = create_node(contact);
}

void print_contacts(ContactNode ** contacts) {
    ContactNode * current = *contacts;

    if (current == NULL) printf("- No contacts are available. \n");

    while (current != NULL) {
        Contact contact = current->data;
        printf("- Name: %s, Age: %d, Phone number: %s \n", contact.name, contact.age, contact.phone);
        current = current->next;
    }
}

Contact * search_contact_by_name(ContactNode ** contacts, char * name) {
    ContactNode * current = *contacts;

    while (current != NULL) {
        if (strcasecmp(current->data.name, name) == 0) return &current->data;
        current = current->next;
    }

    return NULL;
}

bool delete_contact_by_name(ContactNode ** contacts, char * name) {
    ContactNode * current = *contacts;
    ContactNode * previous = NULL;

    if (current == NULL) return false;

    if (strcasecmp(current->data.name, name) == 0) {
        *contacts = current->next;
        free(current);
        return true;
    }

    while (current != NULL) {
        if (strcasecmp(current->data.name, name) == 0) {
            previous->next = current->next;
            free(current);
            return true;
        }

        previous = current;
        current = current->next;
    }

    return false;
}

int count_contacts(ContactNode ** contacts) {
    ContactNode * current = *contacts;
    if (current == NULL) return 0;
    return 1 + count_contacts(&current->next);
}

void free_contacts(ContactNode ** contacts) {
    ContactNode * current = *contacts;
    while (current != NULL) {
        ContactNode * temp = current;
        current = current->next;
        free(temp);
    }
}

static ContactNode * create_node(Contact contact) {
    ContactNode * new_node = (ContactNode *) malloc(sizeof(ContactNode));
    new_node->data = contact;
    new_node->next = NULL;
    return new_node;
}
