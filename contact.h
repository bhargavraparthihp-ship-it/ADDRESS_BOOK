#ifndef CONTACT_H   // Include guard start (prevents multiple inclusion of this header)
#define CONTACT_H

#define MAX_CONTACTS 100   // Maximum number of contacts allowed

// Structure to store a single contact's details
typedef struct {
    char name[70];    // Contact name (max 69 chars + '\0')
    char phone[20];   // Contact phone number (max 19 chars + '\0')
    char email[50];   // Contact email (max 49 chars + '\0')
} Contact;

// Structure to store the whole address book
typedef struct {
    Contact contacts[100];   // Array of contacts (size 100)
    int contactCount;        // Number of contacts currently stored
} AddressBook;

// Function prototypes (declared here, defined in .c file)
void createContact(AddressBook *addressBook);      // Create a new contact
void searchContact(AddressBook *addressBook);      // Search for a contact
void editContact(AddressBook *addressBook);        // Edit an existing contact
void deleteContact(AddressBook *addressBook);      // Delete a contact
void listContacts(AddressBook *addressBook);       // List all contacts
void initialize(AddressBook *addressBook);         // Initialize address book (set count=0)
void saveContactsToFile(AddressBook *addressBook); // Save all contacts to file
void loadContactsFromFile(AddressBook *addressBook); // Load contacts from file

#endif   // End of include guard
