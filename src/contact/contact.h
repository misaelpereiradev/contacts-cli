#ifndef CONTACT_H
#define CONTACT_H

typedef struct {
    char * name;
    int age;
    char * phone;
} Contact;

typedef struct node {
    Contact data;
    struct node * next;
} ContactNode;

void push_contact(ContactNode ** contacts, Contact contact);
void print_contacts(ContactNode ** contacts);
Contact * search_contact_by_name(ContactNode ** contacts, char * name);
bool delete_contact_by_name(ContactNode ** contacts, char * name);
int count_contacts(ContactNode ** contacts);
void free_contacts(ContactNode ** contacts);

#endif
