/* NAME : RAPARTHI BHARGAV
DATE : 23/09/2025
BATCH : 25021_191
DESCRIPTION : The **Address Book Management System** is a C program that allows users to store and manage contact details.
It supports adding, viewing, editing, searching, and deleting contacts.
Data is stored persistently using file handling for future access.
This project demonstrates practical use of structures, strings, and file I/O in C.*/s
#include <stdio.h>
#include "contact.h"

int main() 
{
    int choice;   // variable to store user menu choice
    
    AddressBook addressBook;   // create an AddressBook instance
    initialize(&addressBook);  // Initialize the address book (set count=0 etc.)
    loadContactsFromFile(&addressBook);   // Load saved contacts from file

    do {
        choice = 0; // reset choice before reading input
        // Print the menu in a box format
        printf("╔═════════════════════════════════════════════════════════╗\n");
        printf("║\033[0;33m >>>> Address Book Menu.   \033[0m                              ║\n");
        printf("╠═════════════════════════════════════════════════════════╣\n");
        printf("║ 1.  Create Contact                                      ║\n");
        printf("║ 2.  Search Contact                                      ║\n");
        printf("║ 3.  Edit Contact                                        ║\n");
        printf("║ 4.  Delete Contact                                      ║\n");
        printf("║ 5.  List all Contacts                                   ║\n");
        printf("║ 6.  Save Contacts                                       ║\n");		
        printf("║ 7.  Exit                                                ║\n");
        printf("║ \033[0;30m>> Enter Your Choice :\033[0m                                  ║\n");
        printf("╚═════════════════════════════════════════════════════════╝\n");
        
        scanf("%d", &choice);   // read user choice

        switch (choice) {
            case 1:   // Create a new contact
                createContact(&addressBook);
                saveContactsToFile(&addressBook);
                break;
            case 2:   // Search for an existing contact
                searchContact(&addressBook);
                saveContactsToFile(&addressBook);
                break;
            case 3:   // Edit an existing contact
                if (addressBook.contactCount == 0) {   // check if list is empty
                    printf("No contacts available to edit. Please create a contact first.\n");
                    break;
                }
                editContact(&addressBook);
                saveContactsToFile(&addressBook);
                break;
            case 4:   // Delete a contact
                deleteContact(&addressBook);
                saveContactsToFile(&addressBook);
                break;
            case 5:   // List all contacts
                listContacts(&addressBook);   // show contacts
                saveContactsToFile(&addressBook);
                break;
            case 6:   // Save contacts manually
                printf("Saving and Exiting...\n");
                saveContactsToFile(&addressBook);
                break;
            case 7:   // Exit program
                ///// extra exit code if needed
                ///
                break;
            default:   // Handle invalid input
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7 && choice != 0);   // loop until user exits
    
    return 0;   // end program
}
