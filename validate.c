 #include <stdio.h>      // Standard I/O functions (printf, scanf, etc.)
#include <string.h>     // String handling functions (strlen, strcmp, strcpy, etc.)
#include <ctype.h>      // Character checking functions (isalpha, isdigit, etc.)
#include "contact.h"    // Custom header file with AddressBook and Contact definitions
#include "file.h"       // Custom header file for file handling functions

// Function prototypes for validation and listing
int validatename(char *name, AddressBook *addressBook);    // Validate contact name
int validatephone(char *phone, AddressBook *addressBook);  // Validate phone number
int validateemail(char *email, AddressBook *addressBook);  // Validate email address
void list(AddressBook *addressBook);                      // List all contacts

// Function definition starts here

int validatephone(char *phone, AddressBook *addressBook) // Function to check if phone number is valid
{// Implement phone number validation logic here
    int condition1 = 0;   // (unused variable, could be removed)
    int k = 0, l = 0;     // k = return flag, l = duplicate counter
    int len = strlen(phone);   // Get length of entered phone number

    // Check if phone number already exists in address book
    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        if (strcmp(phone, addressBook->contacts[i].phone) == 0)   // Compare with existing contact phones
        {
            l++;   // Found duplicate
        }
    }

    // If duplicate found, return invalid
    if (l > 0) 
    {
        printf("\033[1;31m !! Phone.no already exists\033[0m\n");   // Show error in red
        return k;   // Return 0 (invalid)
    }
    else 
    {
        // Validate phone number format (digits only and exactly 10 digits)
        for (int i = 0; i < len; i++) 
        {
            if (((phone[i] >= '0') && (phone[i] <= '9')) && (len == 10))   // Check digit & length=10
            {
                if (i == len - 1)   // If reached last digit successfully
                {
                    return 1;   // Valid phone number
                }
                continue;   // Keep checking next digit
            }
            else 
            {
                printf("\033[1;31m<<<<<<<<< Enter a valid Phone.no >>>>>>>>>\033[0m\n");   // Error message
                return 0;   // Invalid phone number
            }
        }
    }
}

int validatename(char *name, AddressBook *addressBook)
{
    int k = 0, l = 0;                 // k = return flag (0 = invalid, 1 = valid), l is unused here
    int len = strlen(name);           // Get length of entered name

    // Start validating characters of the name from index 1 (skip first char for special check)
    for (int i = 0; i < len; i++) 
    {
        if (isalpha(name[i]))   // First character must be an alphabet
        {
            // Allow only alphabets, spaces, and dots for the rest of the characters
            if ((islower(name[i]) || isupper(name[i])) || (name[i] == ' ') || (name[i] == '.')) 
            {
                if (i == len - 1)   // If reached the last character successfully
                {
                    k = 1;   // Mark as valid
                    return k;
                }
                continue;   // Continue checking next character
            }
            else 
            {
                // Invalid character found
                printf("\033[1;31m<<<<<<<<< Enter a valid Name >>>>>>>>>\033[0m\n");
                return 0;   // Return 0 (invalid)
            }
        }
        else 
        {
            // First character is not alphabet
            printf("\033[1;31m<<<<<<<<< Enter a valid Name >>>>>>>>>\033[0m\n");
            return 0;   // Return 0 (invalid)
        }
        return 0;   // Default return (redundant, loop always returns earlier)
    }
}

int validateemail(char *email, AddressBook *addressBook)
{
    int k = 0, g = 0;  // k = loop counter, g = flag for duplicate email

    // Check if email already exists in address book
    for (k; k < addressBook->contactCount; k++)
    {
        if (strcmp(email, addressBook->contacts[k].email) == 0)  // Compare with existing emails
        {
            g++;  // Duplicate found
            break;
        }
    }

    if (g == 0)  // No duplicate found, proceed to format validation
    {
        int len = strlen(email);   // Length of email
        int mark = 0;              // Flag to check '@' presence
        int mark1 = 0;             // Flag to check '.' presence
        int note = 0;               // Store index of '@'

        for (int i = 0; i < len; i++)
        {
            // First character should not be '@' or '.'
            if ((email[0] != '@') && (email[0] != '.'))
            {
                if (email[i] == '@')   // Check for '@'
                {
                    mark = 1;
                    note = i;          // Save position of '@'
                }

                if (email[i] == '.')  // Check for '.'
                    mark1 = 1;

                if (mark == 1)  // If '@' encountered
                {
                    // Character immediately after '@' should not be '.' or '@'
                    if ((email[note + 1] != '.') && (email[note + 1] != '@') && (email[note-1] != '.') && (email[note-1] != '@'))
                    {
                        // Allow lowercase letters, '@' or '.'
                        if ((islower(email[i])) || (email[i] == '@') || (email[i] == '.'))
                        {
                            if (i == len - 1)   // If last character
                            {
                                if (mark1 == 1)  // '.' must exist after '@'
                                {
                                    return 1;   // Valid email
                                }
                                else
                                {
                                    printf("\033[1;31m<<<<<<<<< Enter a valid mail.id >>>>>>>>>\033[0m\n");
                                    return 0;   // Invalid email
                                }
                            }
                            continue;  // Continue checking next character
                        }
                        else
                        {
                            printf("\033[1;31m<<<<<<<<< Enter a valid mail.id >>>>>>>>>\033[0m\n");
                            return 0;  // Invalid character
                        }
                    }
                    else
                    {
                        printf("\033[1;31m<<<<<<<<< Enter a valid mail.id >>>>>>>>>\033[0m\n");
                        return 0;  // Invalid sequence after '@'
                    }
                }

                // If '@' not yet found, check allowed characters before '@'
                if (mark != 1)
                {
                    if ((islower(email[i]) || isdigit(email[i])) || (email[i] == '_' || email[i] == '.'))
                    {
                        if (i == len - 1)  // If last character without '@' found
                        {
                            printf("\033[1;31m<<<<<<<<< Enter a valid mail.id >>>>>>>>>\033[0m\n");
                            return 0;  // Invalid email
                        }
                        else
                            continue;  // Valid character, continue checking
                    }
                    else
                    {
                        printf("\033[1;31m<<<<<<<<< Enter a valid mail.id >>>>>>>>>\033[0m\n");
                        return 0;  // Invalid character before '@'
                    }
                }
            }
            else
            {
                printf("\033[1;31m<<<<<<<<< Enter a valid mail.id >>>>>>>>>\033[0m\n");
                return 0;  // First character invalid
            }
        }
    }

    if (g > 0)  // Email already exists
    {
        printf("\033[1;31m !! Email id already exists\033[0m\n");
        return 0;
    }
}


