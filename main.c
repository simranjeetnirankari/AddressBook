/*
Name : Simranjeet Nirankari
Date : 25-09-2024
Description : Design an AddressBook in which you can perform various functions on the contact.
 */
#include <stdio.h>
#include "contact.h"

int main() {
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book
    sort_elements(&addressBook);
    do {
        //Printing the menu for selecting the desired option.
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);//reads the option choise made by user
        
        switch (choice) 
		{
            case 1:
                createContact(&addressBook);//function call for creating a new contact
                break;
            case 2:
                searchContact(&addressBook);//function call for searching a particular contact
                break;
            case 3:
                editContact(&addressBook);//function call to edit the existing contact
                break;
            case 4:
                deleteContact(&addressBook);//function call for a function to delete a contact
                break;
            case 5:
                listContacts(&addressBook);//function call for listing all the addressbook contacts
                break;
            case 6:
                printf("Saving and Exiting...\n");
                saveContactsToFile(&addressBook);//function call for saving all changes and contacts to the file
                break;
            default:
                printf("Invalid choice. Please try again.\n");//if an invalid choice is made
        }
    } while (choice != 6);
    
       return 0;
}
