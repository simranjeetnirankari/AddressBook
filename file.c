#include <stdio.h>
#include "file.h"
// function for saving contacts of the address book in file with new value and populate it
void saveContactsToFile(AddressBook *addressBook) 
{
    FILE *fp;
    fp = fopen("contacts.csv", "w");//opens the file for writing operation
    fprintf(fp, "%d\n", addressBook->contactCount);//prints the current contactcouont
    for (int i = 0; i < (addressBook->contactCount)  && (addressBook->contactCount < MAX_CONTACTS); i++)
    {
        fprintf(fp, "%s, ", addressBook->contacts[i].name);// Print contact name to the file
        fprintf(fp, "%s, ", addressBook->contacts[i].phone);// Print contact number to the file
        fprintf(fp, "%s\n", addressBook->contacts[i].email);// Print contact email to the file
    }
}
 // Function for Loading the  contacts from file during initialization (After files)
void loadContactsFromFile(AddressBook *addressBook)
 {
    FILE *fp;
    int i;
    fp = fopen("contacts.csv", "r");//opens the file for reading operation
    fscanf(fp, "%d ", &addressBook->contactCount);//reads the contactcount
    for (i = 0; i < (addressBook->contactCount)  && (addressBook->contactCount < MAX_CONTACTS); i++)
    {
        fscanf(fp,"%[^,], %[^,], %[^\n] ",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);//loadiing the contacts in structure from file
    } 
    fclose(fp);//closes the file
}