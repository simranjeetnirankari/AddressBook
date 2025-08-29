#define _GNU_SOURCE//for using the function strcasestr
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include <ctype.h>

// #define MAX_CONTACTS 100
// Initialize the address book with default values and populate it
void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0; // Set the initial contact count to 0
    // populateAddressBook(addressBook);// Populate address book with initial contacts

    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

// Print all the contacts in the address book
void printAddressbook(AddressBook *addressBook)
{
    printf("AddressBook Contacts: \n");
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%d. ", i + 1);
        printf("%s ", addressBook->contacts[i].name);   // Print contact name
        printf("%s ", addressBook->contacts[i].phone);  // Print contact number
        printf("%s\n", addressBook->contacts[i].email); // Print contact email
    }
}
// Search for a contact by number and return 1 if found, 0 otherwise
int search_val(char *number, AddressBook *addressBook)
{
    int i = 0;
    for (i = 0; i < (addressBook->contactCount); i++)
    {
        if (!(strcmp(number, (addressBook->contacts[i].phone))))
        {
            return 1; // Phone number found
        }
    }
    return 0; // Phone number not found
}
// Search for a contact by email and return 1 if found, 0 otherwise
int search_mail(char *email, AddressBook *addressBook)
{
    int i = 0;
    char *ptr;
    for (i = 0; i < (addressBook->contactCount); i++)
    {
        ptr = (strcasestr((addressBook->contacts[i].email),email));
        if (ptr)
        {
            return 1; // Email found
        }
    }
    return 0; // Email not found
}
// Validate if the email ends with "@gmail.com"
int email_val(char *email, int count)
{
    int val = count - 10; // To check the last 10 characters of email
    int i = 0;
    char temp[50];
    while (email[i] != '\0') // Copy the last part of email into temp
    {
        temp[i] = email[val + i];
        i++;
    }
    char str[11] = "@gmail.com"; // checks if the email ends with "@gmail.com"
    if (!(strcmp(temp, str)))
    {
        return 1; // Email is valid
    }
    return 0; // Email is not valid
}
// Validate if the phone number is exactly 10 digits long and contains only numbers
int phone_val(char *number)
{

    int i = 0;
    int count = 0;
    while (number[count++])
        ; // Calculate length of phone number
    --count;
    if (count != 10) // Check if it is exactly 10 digits
    {
        printf("Error : Enter 10 Digits only.\n");
        return 1; // Invalid phone number
    }
    // Check if all characters are digits
    while (number[i] != '\0')
    {
        if (!(number[i] >= '0' && number[i] <= '9'))
        {

            printf("Error : Enter Digits only.\n");
            return 1; // Invalid phone number
        }
        i++;
    }
}
// Create a new contact and add it to the address book
void createContact(AddressBook *addressBook)
{
    /* Define the logic to create a Contacts */
    // take temp var for name and phone number
    // STEP1: Read a name from user
    char name[20];
    int flag;
    do
    {
        flag = 0;
        printf("Enter a name.\n");
        scanf(" %[^\n]", name); // Read the name
        int i = 0;
        while (name[i] != '\0')
        {
            // Validate name input (must contain only alphabets and spaces)
            if (!((name[i] >= 'A' && name[i] <= 'Z') || (name[i] >= 'a' && name[i] <= 'z') || (name[i] == ' ')))
            {

                printf("Error : Enter Alphabets only.\n");
                flag = 1;
                break;
            }
            i++;
        }
    } while (flag == 1);
    // Validate phone number input (10 digits, not already in address book)
    char number[11];
    do
    {
        flag = 0;
        printf("Enter a mobile number.\n");
        scanf("%s", number); // Read the phone number

        flag = phone_val(number); // Validate phone number format
        if (search_val(number, addressBook) != 0)
        {
            printf("Error :Number already exists! Enter Another number.\n");
            flag = 1;
        }
    } while (flag == 1);
    // Validate email input (must be unique and end with "@gmail.com")
    char email[50];
    int count;
    do
    {
        flag = 0;
        printf("Enter an e-mail id.\n");
        scanf("%s", email); // Read the email
        int i = 0;
        count = 0;
        // Calculate length of email
        while (email[count++])
            ;
        --count;
        if (!(email_val(email, count)))
        {

            printf("Error : Enter correct email only.\n");
            flag = 1;
        }

        if (search_mail(email, addressBook) != 0)
        {
            printf("Error :E-mail already exists! Enter Another e-mail.\n");
            flag = 1;
        }
    } while (flag == 1);
    // Add the new contact to the address book
    if ((addressBook->contactCount < MAX_CONTACTS))
    {
        int c = addressBook->contactCount++;
        strcpy(addressBook->contacts[c].name, name);    // Store name to the structure
        strcpy(addressBook->contacts[c].phone, number); // Store number to the structure
        strcpy(addressBook->contacts[c].email, email);  // Store email to the structure
        printf("Contact Created.");
    }
    else
    {
        printf("Error : Contact can not be created! Contacts have reached the maximum limit.");
    }
    sort_elements(addressBook);
    // printAddressbook(addressBook);
}

// Step2: Validate the name -> Alphabets
// True -> GoTo STEP3, False -> print error, GoTo STEP1
// STEP3: Read mobile number

// STEP4: Validate the mobile number -> Digit & 10 Digits & unique
// True -> GoTo STEP5, False -> print error, GoTo STEP3
// STEP5: Read email_ID -> @gmail.com & unique
// True -> GoTo STEP6, False -> print error, GoTo STEP5
// STEP5: Store into structure[contact_count]

// Search for a contact by name
int search_name(char *name, AddressBook *addressBook)
{
    int i = 0;
    char *cont;
    int flag = 0;
    for (i = 0; i < (addressBook->contactCount); i++)
    {
        cont = strcasestr((addressBook->contacts[i].name), name); // searches the contact using given needle despite of case
        if (cont != NULL)
        {
            printf("%d. %s\n", i, cont); // prints the contact's name and index
            flag = 1;
        }
    }
    if (flag == 1)
    {
        printf("Enter the contact's index : ");
        scanf("%d", &i);
        printf("Name : %s\n", addressBook->contacts[i].name);
        printf("Phone number : %s\n", addressBook->contacts[i].phone);
        printf("E-mail. ID %s\n", addressBook->contacts[i].email);
        if (i == 0) // if the index is zero
        {
            return 101; // return non-zero value
        }
        else
        {
            return i; // returns index of the contact
        }
    }
    else
    {
        return 0; // contact not found
    }
}
// Search for a contact by phone number
int search_number(char *number, AddressBook *addressBook)
{
    int i = 0;
    for (i = 0; i < (addressBook->contactCount); i++)
    {
        if (!(strcmp(number, (addressBook->contacts[i].phone))))
        {
            printf("Name : %s\n", addressBook->contacts[i].name);
            printf("Phone number : %s\n", addressBook->contacts[i].phone);
            printf("E-mail. ID %s\n", addressBook->contacts[i].email);
            if (i == 0) // if the index is zero
            {
                return 101; // return non-zero value
            }
            else
            {
                return i; // returns index of the contact
            }
        }   
    }
    return 0;
}
    // Search for a contact by email
    int search_email(char *email, AddressBook *addressBook)
    {
        int i = 0;
        char *cont;
        int flag = 0;
        for (i = 0; i < (addressBook->contactCount); i++)
        {
            cont = strcasestr((addressBook->contacts[i].email), email); // searches the contact using given needle despite of case
            if (cont != NULL)
            {
                printf("%d. %s\n", i, cont); // prints the contact's name and index
                flag = 1;
            }
        }
        if (flag == 1)
        {
            printf("Enter the contact's index : ");
            scanf("%d", &i);
            printf("Name : %s\n", addressBook->contacts[i].name);
            printf("Phone number : %s\n", addressBook->contacts[i].phone);
            printf("E-mail. ID : %s\n", addressBook->contacts[i].email);
            if (i == 0) // if the index is zero
            {
                return 101; // return non-zero value
            }
            else
            {
                return i; // returns index of the contact
            }
        }
        else
        {
            return 0; // contact not found
        }
    }
    // Search for a contact by name, phone number, or email
    int searchContact(AddressBook * addressBook)
    {
        /* Define the logic for search */
        // STEP1: Print the menu Based on what searching
        int choice, index;

        do
        {
            printf("\nSearch Address Book Contact:\n");
            printf("Enter your choice to search contact by: \n");
            printf("1. Name\n");
            printf("2. Number\n");
            printf("3. Email\n");
            printf("4. Exit\n");

            scanf("%d", &choice);
            // STEP2: Choose the menu
            // 1-> Name
            // Read name
            // Search the entered name is present in database or not
            // Yes -> Print the details about that contact, NO -> Print error, GoTo STEP1.
            switch (choice)
            {
            case 1:
                char name[20];
                printf("Enter a name.\n");
                scanf(" %[^\n]", name); // Read name
                index = (search_name(name, addressBook));
                if (index == 101) // search if the contact present or not in database
                {
                    return 0;
                }
                else if (index)
                {
                    return index;
                }
                else
                {
                    printf("Contact with that Name does not exist.");
                    continue;
                }
                break;
                // 2. Mobile number
                // Read mobile_no.
                // Search the entered mobile_no. is present in database or not
                // Yes -> Print the details about that contact, NO -> Print error, GoTo STEP1.
            case 2:
                char number[20];
                printf("Enter a number.\n");
                scanf(" %[^\n]", number); // Read number
                index = (search_number(number, addressBook));
                if (index == 101) // search if the contact present or not in database
                {
                    return 0;
                }
                else if (index) // Search the entered mobile_no. is present in database or not
                {
                    return index;
                }
                else
                {
                    printf("Contact with that Number does not exist.");
                    continue;
                }
                break;
            case 3:
                char email[20];
                printf("Enter a email.\n");
                scanf(" %[^\n]", email); // Read email
                index = (search_email(email, addressBook));
                if (index == 101) // search if the contact present or not in database
                {
                    return 0;
                }
                else if (index) // Search the entered Email_id is present in database or not
                {
                    return index;
                }
                else
                {
                    printf("Contact with that Email does not exist.");
                    continue;
                }
                break;
            case 4:
                printf("Saving and Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
            }
        } while (choice != 4);
        // 3. Email_id
        // read Email_id
        // Search the entered Email_id is present in database or not
        // Yes -> Print the details about that contact, NO -> Print error, GoTo STEP1.
    }
    // Function to edit a contact's name
    void edit_name(int i, AddressBook *addressBook)
    {
        // int i = 0;
        char ename[20];
        printf("Enter a name to edit.\n");
        scanf(" %[^\n]", ename);

        strcpy(addressBook->contacts[i].name, ename); // Update the name
    }
    // Function to edit a contact's number
    void edit_number(char i, AddressBook *addressBook)
    {
        char number[20];

        int flag;
        do
        {
            printf("Enter a number to edit.\n");
            scanf(" %[^\n]", number);
            flag = 0;
            flag = phone_val(number); // Validate phone number
            if (search_val(number, addressBook) != 0)
            {
                printf("Error :Number already exists! Enter Another number.\n");
                flag = 1;
            }
        } while (flag == 1);
        strcpy(addressBook->contacts[i].phone, number); // Update phone number
    }
    // Function to edit a contact's email
    void edit_email(int i, AddressBook *addressBook)
    {
        int flag;
        int count;
        char email[20];
        do
        {

            printf("Enter an email to edit.\n");
            scanf(" %[^\n]", email); // Read the new email
            count = 0;
            flag = 0;
            while (email[count++])
                ; // Calculate length of email
            --count;
            if (!(email_val(email, count))) // Validate email
            {
                printf("Error : Enter correct email only.\n");
                flag = 1;
            }
            if (search_mail(email, addressBook) != 0)
            {
                printf("Error :E-mail already exists! Enter Another e-mail.\n");
                flag = 1;
            }

        } while (flag == 1);
        strcpy(addressBook->contacts[i].email, email);
    }
    // Function to edit a contact's name
    void editContact(AddressBook * addressBook)
    {
        /* Define the logic for Editcontact */
        int index = searchContact(addressBook); // Search for a contact in database to edit
        int choice;

        do
        {
            printf("\nEdit Address Book Contact:\n");
            printf("Enter your choice to edit: \n");
            printf("1. Name\n");
            printf("2. Number\n");
            printf("3. Email\n");
            printf("4. Exit\n");

            scanf("%d", &choice); // Choose an option to edit
            switch (choice)
            {
            case 1:
            {
                (edit_name(index, addressBook)); // Edit name
                printf("Contact with the Name entered edited.");
                break;
            }

            case 2:
            {
                (edit_number(index, addressBook)); // Edit number
                printf("Contact with the Number entered edited.");
                break;
            }
            case 3:
            {
                (edit_email(index, addressBook)); // Edit email
                printf("Contact with the Email entered edited.");
                break;
            }
            case 4:
                printf("Saving and Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
            }
        } while (choice != 4);
        sort_elements(addressBook);
    }
    // Function Delete a contact from the address book
    void del(int index, AddressBook *addressBook)
    {
        int i;
        for (i = index; i < (addressBook->contactCount); i++)
        {
            addressBook->contacts[i] = addressBook->contacts[i + 1]; // Shift contacts
        }
        addressBook->contactCount--;
        // Decrease contact count
    }
    // Delete a contact from the address book
    void deleteContact(AddressBook * addressBook)
    {
        /* Define the logic for deletecontact */
        int index = searchContact(addressBook);

        del(index, addressBook);
        printf("Contact deleted.");
    }
    // List all contact from the address book
    void listContacts(AddressBook * addressBook)
    {
        // Sort contacts based on the chosen criteria
        printAddressbook(addressBook);
    }
    // Sort the contacts
    void sort_elements(AddressBook * addressBook)
    {
        Contact temp;
        // sorting contacts
        for (int i = 0; i < (addressBook->contactCount) - 1; i++)
        {
            for (int j = i + 1; j < (addressBook->contactCount); j++)
            {
                if (strcasecmp(addressBook->contacts[i].name, addressBook->contacts[j].name) > 0)
                {
                    // Swap the contact
                    temp = addressBook->contacts[i];
                    addressBook->contacts[i] = addressBook->contacts[j];
                    addressBook->contacts[j] = temp;
                }
            }
        }
    }