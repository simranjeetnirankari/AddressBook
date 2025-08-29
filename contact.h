#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100
//Creating a contact structure
typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;
//Creating array of contacts structure
typedef struct {
    Contact contacts[MAX_CONTACTS];
    int contactCount;
} AddressBook;
//Function declaration for creating contact
void createContact(AddressBook *addressBook);
//Function declaration for searching contact
int searchContact(AddressBook *addressBook);
//Function declaration for edit contact
void editContact(AddressBook *addressBook);
//Function declaration for delete the contact
void deleteContact(AddressBook *addressBook);
//Function declaration for listing all contact
void listContacts(AddressBook *addressBook);
//Function declaration for initializing all the contacts to the structure
void initialize(AddressBook *addressBook);
//function declaration for saving all changes and contacts to the file
void saveContactsToFile(AddressBook *AddressBook);
//sorted names function
void sort_elements(AddressBook *addressBook);
#endif
