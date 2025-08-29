#ifndef FILE_H
#define FILE_H

#include "contact.h"
//Function declaration for initializing all the contacts to the structure
void saveContactsToFile(AddressBook *addressBook);
//function declaration for saving all changes and contacts to the file
void loadContactsFromFile(AddressBook *addressBook);
#endif