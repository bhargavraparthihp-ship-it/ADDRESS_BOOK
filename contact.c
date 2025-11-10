#include <stdio.h>     // Standard I/O functions (printf, scanf, etc.)
#include <ctype.h>     // Character handling functions (isdigit, isalpha, etc.)
#include <stdlib.h>    // Standard library (malloc, free, exit, etc.)
#include <string.h>    // String handling functions (strlen, strcpy, strcmp, etc.)
#include "contact.h"   // Custom header file for AddressBook and function prototypes
#include "file.h"      // Custom header file for file handling functions
// #include "populate.h" // (Optional) Header for preloading sample data (currently commented out)

// Function prototypes for input validation
int validatename(char *tempname, AddressBook *addressBook);   // Validate contact name
int validatephone(char *phone, AddressBook *addressBook);     // Validate phone number
int validateemail(char *tempphone, AddressBook *addressBook); // Validate email address


void listContacts(AddressBook *addressBook)//, int sortCriteria) 
{
    int choice;                        // Stores user's menu choice
    char tempname[50];                 // Temporary variable for swapping contact names
    char tempphone[50];                // Temporary variable for swapping contact phone numbers
    char tempemail[50];                // Temporary variable for swapping contact emails

    ///////////////////-----Display Listing Menu-----///////////////////
    do {
        printf("\n");  // Add a blank line for spacing
        // Display the box header for Contact Listing
        printf("╔═══════════════════════════════════════════════════════╗\n");
        printf("║ \033[0;33m>>>> Contact Listing.\033[0m                                 ║\n"); 
        printf("╠═══════════════════════════════════════════════════════╣\n");
        printf("║ 1.  List all Contacts                                 ║\n"); // Option 1
        printf("║ 2.  List using the Name                               ║\n"); // Option 2
        printf("║ 3.  List using the Phone.no                           ║\n"); // Option 3
        printf("║ 4.  List using the Email.id                           ║\n"); // Option 4
        printf("║ 5.  Exit                                              ║\n"); // Option 5
        printf("║ \033[0;30m>> Enter Your Choice :\033[0m                                ║\n"); // Prompt
        printf("╚═══════════════════════════════════════════════════════╝\n"); // Box footer

        choice=0;  // Reset choice before reading
        if (scanf("%d", &choice) != 1) {      // If input is not a number
            while (getchar() != '\n');        // Clear invalid input from buffer
            choice = 0;                        // Reset choice to invalid
        }
        if(choice<1 || choice>5)               // If choice is outside valid range
            printf("\033[0;30m>> Enter a valid  choice :\033[0m\n"); // Ask again
    } while(choice<1 || choice>5);           // Repeat menu until valid choice entered

    ///////////////////-----Process Choice-----///////////////////
    switch(choice)
    {
        case 1:     // List all contacts without sorting
            for(int i=0; i<addressBook->contactCount; i++) {  // Loop through all contacts
                // Display each contact's details
                printf("Name : %s | Phone.no : %s | Email.id : %s\n",
                    addressBook->contacts[i].name,
                    addressBook->contacts[i].phone,
                    addressBook->contacts[i].email);
            }
            goto exit1;    // Exit the listing function
        break;

        case 2:     // List contacts sorted alphabetically by Name
            for(int i=0; i<addressBook->contactCount; i++) {             // Outer loop for bubble sort
                for(int j=0; j<addressBook->contactCount-i-1; j++) {     // Inner loop
                    int d = strcmp(addressBook->contacts[j].name, addressBook->contacts[j+1].name); // Compare adjacent names
                    if(d>0) {     // If current name > next name, swap
                        // Store current contact details temporarily
                        strcpy(tempname, addressBook->contacts[j].name);
                        strcpy(tempphone, addressBook->contacts[j].phone);
                        strcpy(tempemail, addressBook->contacts[j].email);

                        // Copy next contact into current position
                        strcpy(addressBook->contacts[j].name, addressBook->contacts[j+1].name);
                        strcpy(addressBook->contacts[j].phone, addressBook->contacts[j+1].phone);
                        strcpy(addressBook->contacts[j].email, addressBook->contacts[j+1].email);

                        // Copy temp contact into next position
                        strcpy(addressBook->contacts[j+1].name, tempname);
                        strcpy(addressBook->contacts[j+1].phone, tempphone);
                        strcpy(addressBook->contacts[j+1].email, tempemail);
                    }
                }
            }
        break;

        case 3:     // List contacts sorted by Phone.no
            for(int i=0; i<addressBook->contactCount; i++) {             // Outer loop for bubble sort
                for(int j=0; j<addressBook->contactCount-i-1; j++) {     // Inner loop
                    int d = strcmp(addressBook->contacts[j].phone, addressBook->contacts[j+1].phone); // Compare adjacent phones
                    if(d>0) {     // Swap if out of order
                        strcpy(tempname, addressBook->contacts[j].name);
                        strcpy(tempphone, addressBook->contacts[j].phone);
                        strcpy(tempemail, addressBook->contacts[j].email);

                        strcpy(addressBook->contacts[j].name, addressBook->contacts[j+1].name);
                        strcpy(addressBook->contacts[j].phone, addressBook->contacts[j+1].phone);
                        strcpy(addressBook->contacts[j].email, addressBook->contacts[j+1].email);

                        strcpy(addressBook->contacts[j+1].name, tempname);
                        strcpy(addressBook->contacts[j+1].phone, tempphone);
                        strcpy(addressBook->contacts[j+1].email, tempemail);
                    }
                }
            }
        break;

        case 4:     // List contacts sorted by Email.id
            for(int i=0; i<addressBook->contactCount; i++) {             // Outer loop for bubble sort
                for(int j=0; j<addressBook->contactCount-i-1; j++) {     // Inner loop
                    int d = strcmp(addressBook->contacts[j].email, addressBook->contacts[j+1].email); // Compare adjacent emails
                    if(d>0) {     // Swap if out of order
                        strcpy(tempname, addressBook->contacts[j].name);
                        strcpy(tempphone, addressBook->contacts[j].phone);
                        strcpy(tempemail, addressBook->contacts[j].email);

                        strcpy(addressBook->contacts[j].name, addressBook->contacts[j+1].name);
                        strcpy(addressBook->contacts[j].phone, addressBook->contacts[j+1].phone);
                        strcpy(addressBook->contacts[j].email, addressBook->contacts[j+1].email);

                        strcpy(addressBook->contacts[j+1].name, tempname);
                        strcpy(addressBook->contacts[j+1].phone, tempphone);
                        strcpy(addressBook->contacts[j+1].email, tempemail);
                    }
                }
            }
        break;

        case 5:     // Exit Listing Menu
            goto exit1;  // Jump to exit label
        break;
    }

    ///////////////////-----Display Sorted/Listed Contacts-----///////////////////
    for(int i=0; i<addressBook->contactCount; i++) {  // Loop through all contacts
        // Print each contact
        printf("Name : %s | Phone.no : %s | Email.id : %s\n",
            addressBook->contacts[i].name,
            addressBook->contacts[i].phone,
            addressBook->contacts[i].email);
    }

    exit1: ;  // Exit label
}

void initialize(AddressBook *addressBook) 
{
    addressBook->contactCount = 0;
   // populateAddressBook(addressBook); 
}

void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fpp;   // Declare a file pointer
    fpp = fopen("store.csv", "r");   // Open "store.csv" file in read mode
    if (fpp == NULL)   // Check if file failed to open
    {
        printf("Error in retrieving data from file\n");   // Print error message
        return;   // Exit function if file not opened
    }
    fscanf(fpp, "%d\n", &addressBook->contactCount);   // Read total number of contacts from file
    for (int i = 0; i < addressBook->contactCount; i++)   // Loop through each contact
    {
        fscanf(fpp, "%[^,],%[^,],%[^\n]\n", 
               addressBook->contacts[i].name,   // Read name (until comma)
               addressBook->contacts[i].phone,  // Read phone (until comma)
               addressBook->contacts[i].email); // Read email (until newline)
    }
    fclose(fpp);   // Close the file
}


void saveContactsToFile(AddressBook *addressBook) // Save contacts to file
{
    FILE *fp;   // Declare a file pointer
    fp = fopen("store.csv", "w");   // Open "store.csv" file in write mode (overwrite existing content)
    if (fp == NULL)   // Check if file failed to open
    {
        printf("Error in opening file\n");   // Print error message
        return;   // Exit function if file not opened
    }
    fprintf(fp, "%d\n", addressBook->contactCount);   // Write total number of contacts to file
    for (int i = 0; i < addressBook->contactCount; i++)   // Loop through each contact
    {
        fprintf(fp, "%s,%s,%s\n", 
                addressBook->contacts[i].name,   // Write name
                addressBook->contacts[i].phone,  // Write phone
                addressBook->contacts[i].email); // Write email
    }
    fclose(fp);   // Close the file
}


void searchContact(AddressBook *addressBook)
{
    int choice;
    do{
    int ret=0;                   // Used for validation or menu handling
                      // Stores user's menu choice

    ///////////////////-----Display Search Menu-----///////////////////
    do { 
        come :
        printf("╔═══════════════════════════════════════════════════════╗\n");
        printf("║\033[0;33m >>>> Contact searching. \033[0m                              ║\n");
        printf("╠═══════════════════════════════════════════════════════╣\n");
        printf("║------------------ 1.Search by Name -------------------║\n");
        printf("║------------------ 2.Search by phone ------------------║\n");
        printf("║------------------ 3.Search by Email ------------------║\n");
        printf("║----------------------- 4.Exit  -----------------------║\n");
        printf("║\033[0;30m<<<<<<<<<<<<<<<<   Enter your choice   >>>>>>>>>>>>>>>>\033[0m║\n");
        printf("╚═══════════════════════════════════════════════════════╝\n");
        
        choice=0;
        if (scanf("%d", &choice) != 1) {       // Handle invalid input
            while (getchar() != '\n');        // Clear input buffer
            choice = 0;                        // Reset choice
        }
        if(choice!=1 && choice!=2 && choice!=3 && choice!=4)
            printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");
    } while(choice!=1 && choice!=2 && choice!=3 && choice!=4);

    ///////////////////-----Process Choice-----///////////////////
    do {
        switch (choice)
         {     

            case 1:     // Search by Name
                char name[20];
                int x=0, mark=0;
                printf(">> Enter the Name of the contact to be Searched\n");
                scanf(" %[^\n]", name);
                for(int i=0; i<addressBook->contactCount; i++) {
                    if(strcmp(addressBook->contacts[i].name, name)==0) {      // Compare entered name with contacts
                        x++;
                        printf("Name : %s | Phone.no : %s | Email.id : %s\n",
                            addressBook->contacts[i].name,
                            addressBook->contacts[i].phone,
                            addressBook->contacts[i].email);
                        mark=i;  
                    }
                }
                if(x==0) {                                               // If no match found
                    printf("\033[0;31m!!\033[0m Name not found\n");
                } else if(x>1) {                                         // If multiple matches found
                    printf(">>>> %d No.of names found\n", x);
                }    
                goto come;
            break;                     

            case 2:     // Search by Phone
                char phone[11];                               
                printf(">> Enter the phone.no of the contact to be Searched\n");
                scanf("%s", phone);                                                           
                int c=0;
                for(int i=0; i<addressBook->contactCount; i++) {
                    if(strcmp(addressBook->contacts[i].phone, phone)==0) {        // Compare phone
                        c++;
                        printf("Name : %s | Phone.no : %s | Email.id : %s\n",
                            addressBook->contacts[i].name,
                            addressBook->contacts[i].phone,
                            addressBook->contacts[i].email);    // Display contact
                    } else if(i==addressBook->contactCount-1 && c==0) {           // Phone not found
                        printf("\033[0;31m!!\033[0m Phone.no not found\n");
                        goto come;
                    }
                }
            break;

            case 3:     // Search by Email
                char email[30];            
                printf(">> Enter the Email.id of the contact to be Searched\n");
                scanf(" %[^\n]", email);
                int c1=0;
                for(int i=0; i<addressBook->contactCount; i++) {
                    if(strcmp(addressBook->contacts[i].email, email)==0) {      // Compare email
                        c1++;
                        printf("Name : %s | Phone.no : %s | Email.id : %s\n",
                            addressBook->contacts[i].name,
                            addressBook->contacts[i].phone,
                            addressBook->contacts[i].email);    // Display contact
                    } else if(i==addressBook->contactCount-1 && c1==0) {       // Email not found
                        printf("\033[0;31m!!\033[0m Email.id not found\n");
                        goto come;
                    }
                }                
            break;

            case 4:     // Exit Search Menu
                printf("<<<< Exiting Searching Menu\n");
                choice=4;
            break;
        }

        first: choice=4;    // Label used to exit loops when not found
    } while (choice!=4);
} while (choice!=4);

    return;

}


void createContact(AddressBook *addressBook)
{
    char tempname[70];    // Temporary variable to store Name input
    char tempmail[50];    // Temporary variable to store Email input
    char tempphone[11];   // Temporary variable to store Phone input
    int ret=0, d=0;       // ret: validation result, d: count of successful inputs

    printf("\033[1;33mContact Creation : \033[0m\n");

    ///////////////////-----Name creation-----///////////////////
    do {
        printf("\033[0;30m>> Enter the Name \033[0m\n");
        scanf(" %[^\n]", tempname);                       // Read full name including spaces
        ret = validatename(tempname, addressBook);       // Call function to validate name

        if(ret==1) {                                     // If name is valid
            d++;                                         // Increment successful input counter
        } else {                                        // If name is invalid
            int ch;
            do {
                // Menu to either exit creation or re-enter name
                printf("\033[1;33m-------- \033[0m 1.Exit create Menu \n\033[1;33m-------- \033[0m 2.Re-enter the Name \n");
                ch=0;
                if (scanf("%d", &ch) != 1) {           // Handle invalid scanf input
                    while (getchar() != '\n');        // Clear input buffer
                    ch = 0;
                }
                if(ch==1){                              // User chooses to exit creation
                    printf("\033[1;31mX X Contact creation failed X X\033[0m\n");
                    return;
                } else if(ch==2){                       // User chooses to re-enter name
                    ret=0;                              
                } else if(ch==0){                        // Invalid menu choice
                    printf("\033[1;31m!! \033[0m Enter a valid choice\n");
                }
            } while(ch != 1 && ch != 2 && ch != 3);
        }
    } while(ret!=1);                                    // Repeat until valid name is entered

    ///////////////////-----Phone creation-----///////////////////
    do {
        printf("\033[0;30m>> Enter the phone Number\033[0m\n");
        ret=0;
        scanf("%s", tempphone);                         // Read phone number
        ret = validatephone(tempphone, addressBook);    // Validate phone number

        if(ret==1) {                                    // If phone number is valid
            d++;                                        // Increment successful input counter
        } else {                                        // If phone number invalid
            int ch;
            do {
                // Menu to either exit creation or re-enter phone
                printf("\033[1;33m-------- \033[0m 1.Exit create Menu \n\033[1;33m-------- \033[0m 2.Re-enter the Phone.no \n");
                ch=0;
                if (scanf("%d", &ch) != 1) {           // Handle invalid scanf input
                    while (getchar() != '\n');        // Clear input buffer
                    ch = 0;                            
                }
                if(ch==1){                              // Exit creation
                    printf("\033[1;31mX X Contact creation failed X X\033[0m\n");
                    return;
                } else if(ch==2){                       // Re-enter phone
                    ret=0;
                } else if(ch==0){                       // Invalid menu choice
                    printf("\033[1;31m!! \033[0m Enter a valid choice\n");
                }
            } while(ch != 1 && ch != 2 && ch != 3);
        }
    } while(ret!=1);                                    // Repeat until valid phone is entered

    ///////////////////-----Email creation-----///////////////////
    do {
        printf("\033[0;30m>> Enter the Mail.id \033[0m\n");
        scanf(" %[^\n]", tempmail);                     // Read email
        ret = validateemail(tempmail, addressBook);     // Validate email

        if(ret==1) {                                    // If email is valid
            d++;                                        // Increment successful input counter
        } else {                                        // If email invalid
            int ch;
            do {
                // Menu to either exit creation or re-enter email
                printf("\033[1;33m-------- \033[0m 1.Exit create Menu \n\033[1;33m-------- \033[0m 2.Re-enter the Email.id \n");
                ch=0;
                if (scanf("%d", &ch) != 1) {           // Handle invalid scanf input
                    while (getchar() != '\n');        // Clear input buffer
                    ch = 0;
                }
                if(ch==1){                              // Exit creation
                    printf("\033[1;31mX X Contact creation failed X X\033[0m\n");
                    return;
                } else if(ch==2){                       // Re-enter email
                    ret=0;
                } else if(ch==0){                       // Invalid menu choice
                    printf("\033[1;31m!! \033[0m Enter a valid choice\n");
                }
            } while(ch != 1 && ch != 2 && ch != 3);
        }
    } while(ret!=1);                                    // Repeat until valid email is entered

    ///////////////////-----Save contact if all valid-----///////////////////
    if(d==3) {                                          // If all three inputs are valid
        strcpy(addressBook->contacts[addressBook->contactCount].name, tempname);  
        strcpy(addressBook->contacts[addressBook->contactCount].phone, tempphone);
        strcpy(addressBook->contacts[addressBook->contactCount].email, tempmail);
        addressBook->contactCount++;                   // Increment contact count
        printf("\033[1;32m>> Contact created successfully\033[0m\n");
    } else {                                           // If any input failed
        printf("\033[1;31mX X Contact creation failed X X\033[0m\n");
    }
}


void editContact(AddressBook *addressBook)
{
    int choice;  // declaring variable to store user choice
    int ret=0;   // return/validation flag
    label:      // label for goto statement (used for looping back)
        do{
            printf("\n");
            printf("╔═════════════════════════════════════════════════════════╗\n");
            printf("║\033[0;33m >>>> Contact Editing.     \033[0m                              ║\n");   // Menu title
            printf("╠═════════════════════════════════════════════════════════╣\n");
            printf("║ 1. Edit by Name                                         ║\n");   // Option 1
            printf("║ 2. Edit by Phone                                        ║\n");   // Option 2
            printf("║ 3. Edit by Email                                        ║\n");   // Option 3
            printf("║ 4. Exit                                                 ║\n");   // Option 4
            printf("║ \033[0;30m>> Enter Your Choice : \033[0m                                 ║\n");   // Input prompt
            printf("╚═════════════════════════════════════════════════════════╝\n");
            choice=0;
            if (scanf("%d", &choice) != 1) {    // scanf failed (user typed letters or symbols)
                while (getchar() != '\n');      // clear input buffer
                choice = 0;                     // set invalid choice
            }
            if(choice!=1 && choice!=2 && choice!=3 && choice!=4)   // if user entered wrong choice
                printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");
        }while (choice!=1 && choice!=2 && choice!=3 && choice!=4);   // repeat until valid choice

                do
                {
                            switch (choice)   // perform action based on user choice
                            {     
                                case 1:   // -------- OPTION 1: Edit by Name --------
                                    char name[20];    // variable to store name entered by user
                                    int x=0,mark=0;   // x counts matches, mark stores index of found contact
                                    printf(">> Enter the Name of the contact to be Edited\n");
                                    scanf(" %[^\n]",name);   // read full name including spaces

                                                for(int i=0;i<addressBook->contactCount;i++)   // loop through contacts
                                                {
                                                    if(strcmp(addressBook->contacts[i].name,name)==0)   // compare entered name with stored contact name
                                                    {
                                                        x++;   // increment match count
                                                        printf("Name : %s | Phone.no : %s | Email.id : %s\n",
                                                            addressBook->contacts[i].name,
                                                            addressBook->contacts[i].phone,
                                                            addressBook->contacts[i].email);   // print matching contact details
                                                        mark=i;   // store index of matched contact
                                                    }
                                                }

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                                    if(x==1)   // if only one name is found
                                        {
                                            do
                                            {
                                                int choice;
                                                do{
                                                    printf("┌─────────────────────────────────────────────┐\n");   // Menu top border
                                                    printf("│ \033[0;33m>>>> What do you want to Edit   \033[0m            │\n");   // Menu title
                                                    printf("├─────────────────────────────────────────────┤\n");   // Divider
                                                    printf("│ 1. Name                                     │\n");   // Option 1: Edit name
                                                    printf("│ 2. Phone.no                                 │\n");   // Option 2: Edit phone
                                                    printf("│ 3. Email.id                                 │\n");   // Option 3: Edit email
                                                    printf("│ 4. Exit                                     │\n");   // Option 4: Exit
                                                    printf("└─────────────────────────────────────────────┘\n");   // Menu bottom border

                                                    choice=0;
                                                    if (scanf("%d", &choice) != 1) {   // Input validation for menu choice
                                                        while (getchar() != '\n');     // Clear invalid input
                                                        choice = 0;                    // Reset choice
                                                    }
                                                    if(choice!=1 && choice!=2 && choice!=3 && choice!=4)   // Invalid choice handling
                                                        printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");
                                                } while(choice!=1 && choice!=2 && choice!=3 && choice!=4);   // Repeat until valid choice

                                                if(choice==1)   // -------- OPTION 1: Edit Name --------
                                                {
                                                    char name[20];
                                                    int ret=0;
                                                    do
                                                    {
                                                        printf("\033[0;30m>> Enter the New Name \033[0m\n");   // Prompt for new name
                                                        scanf(" %[^\n]",name);   // Read name with spaces

                                                        ret=validatename(name,addressBook);   // Validate new name

                                                        if(ret==1) {   // If name is valid
                                                            strcpy(addressBook->contacts[mark].name,name);   // Copy new name into contact
                                                            printf("\033[1;32m>> Name Edited successfully\033[0m\n");
                                                        }

                                                        if(ret!=1) {   // If name invalid
                                                            int ch;
                                                            do{
                                                                printf("┌─────────────────────────────────────────────┐\n");   // Sub-menu for invalid name
                                                                printf("│ 1. Exit edit menu                           │\n");
                                                                printf("│ 2. Back                                     │\n");
                                                                printf("│ 3. Re-enter the name                        │\n");
                                                                printf("└─────────────────────────────────────────────┘\n");
                                                                ch=0;
                                                                if (scanf("%d", &ch) != 1) { while (getchar() != '\n'); ch = 0; }   // Input validation
                                                                if(ch==1){goto label;}   // Exit edit menu
                                                                else if(ch==2){ret=1;}   // Go back
                                                                else if(ch==3){ret=0;}   // Re-enter
                                                                else{printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");}   // Invalid input
                                                            }while (ch != 1 && ch != 2 && ch != 3);
                                                        }
                                                    } while(ret!=1);   // Repeat until valid name or exit
                                                }

                                                else if(choice==2)   // -------- OPTION 2: Edit Phone --------
                                                {
                                                    char phone[11];
                                                    int ret=0;
                                                    do
                                                    {
                                                        printf("\033[0;30m>> Enter the New Phone.no \033[0m\n");   // Prompt for phone number
                                                        scanf("%s",phone);

                                                        ret=(validatephone(phone,addressBook));   // Validate phone
                                                        if(ret==1) {   // If phone valid
                                                            strcpy(addressBook->contacts[mark].phone,phone);
                                                            printf("\033[1;32m>> Phone.no Edited successfully\033[0m\n");
                                                        }      
                                                        if(ret!=1) {   // If phone invalid
                                                            int ch;
                                                            do{
                                                                printf("┌─────────────────────────────────────────────┐\n");   // Sub-menu for invalid phone
                                                                printf("│ 1. Exit edit menu                           │\n");
                                                                printf("│ 2. Back                                     │\n");
                                                                printf("│ 3. Re-enter the name                        │\n");
                                                                printf("└─────────────────────────────────────────────┘\n");
                                                                ch=0;
                                                                if (scanf("%d", &ch) != 1) { while (getchar() != '\n'); ch = 0; }
                                                                if(ch==1){goto label;}   // Exit
                                                                else if(ch==2){ret=1;}   // Back
                                                                else if(ch==3){ret=0;}   // Retry
                                                                else{printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");}
                                                            }while (ch != 1 && ch != 2 && ch != 3);
                                                        }
                                                    }while (ret==0);   // Repeat until valid phone
                                                }

                                                else if(choice==3)   // -------- OPTION 3: Edit Email --------
                                                {
                                                    char email[30];
                                                    int ret=0;
                                                    do
                                                    {
                                                        printf("\033[0;30m>> Enter the New Emil.id \033[0m\n");   // Prompt for new email
                                                        scanf(" %[^\n]",email);

                                                        ret=(validateemail(email,addressBook));   // Validate email
                                                        if(ret==1) {   // If email valid
                                                            strcpy(addressBook->contacts[mark].email,email);
                                                            printf("\033[1;32m>> Email.id Edited successfully\033[0m\n");
                                                        }       
                                                        if(ret!=1) {   // If email invalid
                                                            int ch;
                                                            do{
                                                                printf("┌─────────────────────────────────────────────┐\n");   // Sub-menu for invalid email
                                                                printf("│ 1. Exit edit menu                           │\n");
                                                                printf("│ 2. Back                                     │\n");
                                                                printf("│ 3. Re-enter the name                        │\n");
                                                                printf("└─────────────────────────────────────────────┘\n");
                                                                ch=0;
                                                                if (scanf("%d", &ch) != 1) { while (getchar() != '\n'); ch = 0; }
                                                                if(ch==1){goto label;}   // Exit
                                                                else if(ch==2){ret=1;}   // Back
                                                                else if(ch==3){ret=0;}   // Retry
                                                                else{printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");}
                                                            }while (ch != 1 && ch != 2 && ch != 3);
                                                        }
                                                    } while (ret==0);   // Repeat until valid email
                                                }

                                                else if(choice==4)   // -------- OPTION 4: Exit --------
                                                {
                                                    printf("<<<< Exiting Edit Menu\n");   // Exit message
                                                    choice=4;
                                                    goto labb;   // Jump back to main control flow
                                                }

                                                else { printf("\033[0;30m>> Enter a valid  choice :\033[0m\n"); }   // Safety

                                            }while (choice!=4);   // Repeat main menu until exit
                                        }
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                                        else if(x==0)   // If no name is found
                                        {
                                            printf("\033[0;31m!!\033[0m Name not found\n");
                                            goto label;   // Return to main program
                                        }

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                                          else if(x>1)   // if more than one name is found
                                                    {
                                                        printf(">>>> %d No.of names found\n",x);   // print how many matches are found
                                                        do
                                                        {   
                                                            int choice;
                                                            do 
                                                            {
                                                             printf("┌─────────────────────────────────────────────┐\n"
                                                                    "│ 1. Edit by phone                            │\n"   // option 1
                                                                    "│ 2. Edit by email                            │\n"   // option 2
                                                                    "│ 3. Exit                                     │\n"   // option 3
                                                                    "│ \033[0;30m>> Enter Your Choice :         \033[0m             │\n"
                                                                    "└─────────────────────────────────────────────┘\n");

                                                                choice=0;
                                                                if (scanf("%d", &choice) != 1) {   // input validation
                                                                    while (getchar() != '\n');     // clear invalid input
                                                                    choice = 0;                    // reset to invalid
                                                                }
                                                                if(choice!=1 && choice!=2 && choice!=3 && choice!=4)   // invalid choice
                                                                    printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");
                                                            } while(choice!=1 && choice!=2 && choice!=3 && choice!=4);   // repeat until valid

                                                            char phone[11];
                                                            if(choice==1)   // if user wants to edit by phone
                                                            {
                                                                printf(">> Enter the Phone.no of the contact to be Edited\n");
                                                                scanf("%s",phone);
                                                                for(int i=0;i<addressBook->contactCount;i++)   // loop through contacts
                                                                {
                                                                    if(strcmp(addressBook->contacts[i].phone,phone)==0)   // compare phone number
                                                                    {
                                                                        printf("%s %s %s\n",addressBook->contacts[i].name,
                                                                                            addressBook->contacts[i].phone,
                                                                                            addressBook->contacts[i].email);   // show contact found
                                                                        do
                                                                        { 
                                                                            int choice;
                                                                            do{
                                                                                // editing menu
                                                                                printf("┌─────────────────────────────────────────────┐\n");
                                                                                printf("│ \033[0;33m>>>> What do you want to Edit   \033[0m            │\n");
                                                                                printf("├─────────────────────────────────────────────┤\n");
                                                                                printf("│ 1. Name                                     │\n");
                                                                                printf("│ 2. Phone.no                                 │\n");
                                                                                printf("│ 3. Email.id                                 │\n");
                                                                                printf("│ 4. Exit                                     │\n");
                                                                                printf("└─────────────────────────────────────────────┘\n");
                                                                                choice=0;
                                                                                if (scanf("%d", &choice) != 1) { while (getchar() != '\n'); choice = 0; }   // validation
                                                                                if(choice!=1 && choice!=2 && choice!=3 && choice!=4)
                                                                                    printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");
                                                                            } while(choice!=1 && choice!=2 && choice!=3 && choice!=4);

                                                                            if(choice==1)   // edit name
                                                                            {
                                                                                char name[20];
                                                                                do
                                                                                {
                                                                                    printf("\033[0;30m>> Enter the New Name \033[0m\n");
                                                                                    scanf(" %[^\n]",name);
                                                                                    ret=validatename(name,addressBook);   // validate name
                                                                                    if(ret==1) {
                                                                                        strcpy(addressBook->contacts[i].name,name);
                                                                                        printf("\033[1;32m>> Name Edited successfully\033[0m\n");
                                                                                        saveContactsToFile(addressBook);   // save changes
                                                                                    }
                                                                                    if(ret==0) {   // invalid name
                                                                                        int ch;
                                                                                        do{
                                                                                            printf("┌─────────────────────────────────────────────┐\n");
                                                                                            printf("│ 1. Exit edit menu                           │\n");
                                                                                            printf("│ 2. Back                                     │\n");
                                                                                            printf("│ 3. Re-enter the name                        │\n");
                                                                                            printf("└─────────────────────────────────────────────┘\n");
                                                                                            ch=0;
                                                                                            if (scanf("%d", &ch) != 1) { while (getchar() != '\n'); ch = 0; }
                                                                                            if(ch==1){goto label;}   // exit
                                                                                            else if(ch==2){ret=1;}   // back
                                                                                            else if(ch==3){ret=0;}   // retry
                                                                                            else{printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");}
                                                                                        }while (ch != 1 && ch != 2 && ch != 3);
                                                                                    }
                                                                                } while(ret!=1);
                                                                            }

                                                                            else if(choice==2)   // edit phone
                                                                            {
                                                                                char phone[11];
                                                                                do
                                                                                {
                                                                                    printf("\033[0;30m>> Enter the New Phone.no \033[0m\n");
                                                                                    scanf("%s",phone);
                                                                                    int len=strlen(phone);
                                                                                    ret=validatephone(phone,addressBook);   // validate phone
                                                                                    if(ret==1) {
                                                                                        strcpy(addressBook->contacts[i].phone,phone);
                                                                                        printf("\033[1;32m>> Phone.no Edited successfully\033[0m\n");
                                                                                        saveContactsToFile(addressBook);
                                                                                    }
                                                                                    if(ret==0) {   // invalid phone
                                                                                        int ch;
                                                                                        do{
                                                                                            printf("┌─────────────────────────────────────────────┐\n");
                                                                                            printf("│ 1. Exit edit menu                           │\n");
                                                                                            printf("│ 2. Back                                     │\n");
                                                                                            printf("│ 3. Re-enter the Phone.no                    │\n");
                                                                                            printf("└─────────────────────────────────────────────┘\n");
                                                                                            ch=0;
                                                                                            if (scanf("%d", &ch) != 1) { while (getchar() != '\n'); ch = 0; }
                                                                                            if(ch==1){goto label;}
                                                                                            else if(ch==2){ret=1;}
                                                                                            else if(ch==3){ret=0;}
                                                                                            else{printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");}
                                                                                        } while (ch != 1 && ch != 2 && ch != 3);
                                                                                    }
                                                                                } while (ret!=1);
                                                                            }

                                                                            else if(choice==3)   // edit email
                                                                            {
                                                                                char email[30];
                                                                                do
                                                                                {
                                                                                    printf("\033[0;30m>> Enter the New Email.id \033[0m\n");
                                                                                    scanf(" %[^\n]",email);
                                                                                    int ret=(validateemail(email,addressBook));   // validate email
                                                                                    if(ret==1) {
                                                                                        strcpy(addressBook->contacts[i].email,email);
                                                                                        printf("\033[1;32m>> Email.id Edited successfully\033[0m\n");
                                                                                        saveContactsToFile(addressBook);
                                                                                    }
                                                                                    if(ret!=1) {   // invalid email
                                                                                        int ch;
                                                                                        do{
                                                                                            printf("┌─────────────────────────────────────────────┐\n");
                                                                                            printf("│ 1. Exit edit menu                           │\n");
                                                                                            printf("│ 2. Back                                     │\n");
                                                                                            printf("│ 3. Re-enter the Email.id                    │\n");
                                                                                            printf("└─────────────────────────────────────────────┘\n");
                                                                                            ch=0;
                                                                                            if (scanf("%d", &ch) != 1) { while (getchar() != '\n'); ch = 0; }
                                                                                            if(ch==1){goto label;}
                                                                                            else if(ch==2){ret=1;}
                                                                                            else if(ch==3){ret=0;}
                                                                                            else{printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");}
                                                                                        }while (ch != 1 && ch != 2 && ch != 3);
                                                                                    }
                                                                                } while (ret!=1);
                                                                            }

                                                                            else if(choice==4)   // exit edit menu
                                                                            {
                                                                                printf("<<<< Exiting Edit Menu\n");
                                                                                choice=4;
                                                                                goto label;
                                                                            }

                                                                            else { printf("\033[0;30m>> Enter a valid  choice :\033[0m\n"); }   // safety

                                                                        } while (choice!=4);   // repeat edit menu until exit
                                                                    }

                                                                    else if(i==addressBook->contactCount-1)   // if phone not found
                                                                    {
                                                                        printf("\033[0;31m!!\033Phone.no not found\n");
                                                                        goto label;   // go back to main menu
                                                                    }
                                                                }
                                                            }

                                        
                                            else if(choice==2) {   // if user wants to edit by email
                                                char email[30];
                                                printf(">> Enter the Email.id of the contact to be Edited\n");
                                                scanf(" %[^\n]",email);   // take email input
                                                for(int i=0;i<addressBook->contactCount;i++) {   // loop through contacts
                                                    if(strcmp(addressBook->contacts[i].email,email)==0) {   // compare with existing emails
                                                        printf("%s %s %s\n",addressBook->contacts[i].name,
                                                                        addressBook->contacts[i].phone,
                                                                        addressBook->contacts[i].email);   // display matched contact
                                                        do {
                                                            int choice;
                                                            do {
                                                                printf("┌─────────────────────────────────────────────┐\n");
                                                                printf("│ \033[0;33m>>>> What do you want to Edit   \033[0m            │\n");
                                                                printf("├─────────────────────────────────────────────┤\n");
                                                                printf("│ 1. Name                                     │\n");   // option 1
                                                                printf("│ 2. Phone.no                                 │\n");   // option 2
                                                                printf("│ 3. Email.id                                 │\n");   // option 3
                                                                printf("│ 4. Exit                                     │\n");   // option 4
                                                                printf("└─────────────────────────────────────────────┘\n");
                                                                choice=0;
                                                                if (scanf("%d", &choice) != 1) { while (getchar() != '\n'); choice = 0; }   // validation
                                                                if(choice!=1 && choice!=2 && choice!=3 && choice!=4)
                                                                    printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");
                                                            } while(choice!=1 && choice!=2 && choice!=3 && choice!=4);

                                                            if(choice==1) {   // edit name
                                                                char name[20];
                                                                do {
                                                                    printf("\033[0;30m>> Enter the New Name \033[0m\n");
                                                                    scanf(" %[^\n]",name);
                                                                    ret=validatename(name,addressBook);   // validate name
                                                                    printf("ret=%d\n",ret);
                                                                    if(ret==1) {
                                                                        strcpy(addressBook->contacts[i].name,name);   // update name
                                                                        printf("\033[0;32mName Edited successfully\033[0m\n");
                                                                        saveContactsToFile(addressBook);
                                                                    }
                                                                    if(ret==0) {   // invalid name
                                                                        int ch;
                                                                        do {
                                                                            printf("┌─────────────────────────────────────────────┐\n");
                                                                            printf("│ 1. Exit edit menu                           │\n");
                                                                            printf("│ 2. Back                                     │\n");
                                                                            printf("│ 3. Re-enter the name                        │\n");
                                                                            printf("└─────────────────────────────────────────────┘\n");
                                                                            ch=0;
                                                                            if (scanf("%d", &ch) != 1) { while (getchar() != '\n'); ch = 0; }
                                                                            if(ch==1){goto label;}   // exit
                                                                            else if(ch==2){ret=1;}   // back
                                                                            else if(ch==3){ret=0;}   // retry
                                                                            else{printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");}
                                                                        }while (ch != 1 && ch != 2 && ch != 3);
                                                                    }
                                                                } while(ret!=1);
                                                            }

                                                            else if(choice==2) {   // edit phone number
                                                                char phone[11];
                                                                do {
                                                                    printf("\033[0;30m>> Enter the New Phone.no\033[0m\n");
                                                                    scanf("%s",phone);
                                                                    int len=strlen(phone);
                                                                    ret=validatephone(phone,addressBook);   // validate phone
                                                                    if(ret==1) {
                                                                        strcpy(addressBook->contacts[i].phone,phone);   // update phone
                                                                        printf("\033[0;32mPhone.no Edited successfully\033[0m\n");
                                                                        saveContactsToFile(addressBook);
                                                                    }
                                                                    if(ret==0) {   // invalid phone
                                                                        int ch;
                                                                        do {
                                                                            printf("┌─────────────────────────────────────────────┐\n");
                                                                            printf("│ 1. Exit edit menu                           │\n");
                                                                            printf("│ 2. Back                                     │\n");
                                                                            printf("│ 3. Re-enter the Phone.no                    │\n");
                                                                            printf("└─────────────────────────────────────────────┘\n");
                                                                            ch=0;
                                                                            if (scanf("%d", &ch) != 1) { while (getchar() != '\n'); ch = 0; }
                                                                            if(ch==1){goto label;}
                                                                            else if(ch==2){ret=1;}
                                                                            else if(ch==3){ret=0;}
                                                                            else{printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");}
                                                                        } while (ch != 1 && ch != 2 && ch != 3);
                                                                    }
                                                                } while (ret!=1);
                                                            }

                                                            else if(choice==3) {   // edit email
                                                                char email[30];
                                                                do {
                                                                    printf("\033[0;30m>> Enter the New Email.id \033[0m\n");
                                                                    scanf(" %[^\n]",email);
                                                                    int ret=(validateemail(email,addressBook));   // validate email
                                                                    if(ret==1) {
                                                                        strcpy(addressBook->contacts[i].email,email);   // update email
                                                                        printf("\033[0;32mEmail.id Edited successfully\033[0m\n");
                                                                        saveContactsToFile(addressBook);
                                                                    }
                                                                    if(ret!=1) {   // invalid email
                                                                        int ch;
                                                                        do {
                                                                            printf("┌─────────────────────────────────────────────┐\n");
                                                                            printf("│ 1. Exit edit menu                           │\n");
                                                                            printf("│ 2. Back                                     │\n");
                                                                            printf("│ 3. Re-enter the Email.id                    │\n");
                                                                            printf("└─────────────────────────────────────────────┘\n");
                                                                            ch=0;
                                                                            if (scanf("%d", &ch) != 1) { while (getchar() != '\n'); ch = 0; }
                                                                            if(ch==1){goto label;}
                                                                            else if(ch==2){ret=1;}
                                                                            else if(ch==3){ret=0;}
                                                                            else{printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");}
                                                                        }while (ch != 1 && ch != 2 && ch != 3);
                                                                    }
                                                                } while (ret!=1);
                                                            }

                                                            else if(choice==4) {   // exit edit menu
                                                                printf("<<<< Exiting Edit Menu\n");
                                                                choice=4;
                                                                goto labb;
                                                            }

                                                            else { printf("\033[0;30m>> Enter a valid  choice :\033[0m\n"); }   // safety

                                                        } while (choice!=4);
                                                    }

                                                    else if(i==addressBook->contactCount-1) {   // if email not found
                                                        printf("\033[0;31m!!\033Email.id not found\n");
                                                    }
                                                }
                                            }

                                            else if(choice==3) {   // if user wants to exit
                                                printf("<<<< Exiting Edit Menu\n");
                                                goto labb;
                                            }

                                            else {   // invalid choice
                                                printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");
                                            }
                                            } while (choice!=3); } // labb : break;
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////                       
                            case 2:   // case 2: Edit by Phone (user chose to edit using phone number)
                                char phone[11];   // buffer to store phone number (10 digits + null)
                                printf(">> Enter the Phone.no of the contact to be Edited\n");   // prompt for phone to search
                                scanf("%s",phone);   // read phone (no spaces expected)
                                for(int i=0;i<addressBook->contactCount;i++)   // iterate through all contacts
                                {
                                    if(strcmp(addressBook->contacts[i].phone,phone)==0)   // if this contact's phone matches input
                                    {
                                        printf("Name : %s | Phone.no : %s | Email.id : %s\n",
                                            addressBook->contacts[i].name,
                                            addressBook->contacts[i].phone,
                                            addressBook->contacts[i].email);   // display the matched contact details
                                        do   // start edit-submenu loop for this matched contact
                                        {
                                            int choice;   // local menu choice variable for edit submenu
                                            do{
                                                printf("┌─────────────────────────────────────────────┐\n");   // submenu top border
                                                printf("│ \033[0;33m>>>> What do you want to Edit   \033[0m            │\n");   // submenu title
                                                printf("├─────────────────────────────────────────────┤\n");   // divider
                                                printf("│ 1. Name                                     │\n");   // option: edit name
                                                printf("│ 2. Phone.no                                 │\n");   // option: edit phone
                                                printf("│ 3. Email.id                                 │\n");   // option: edit email
                                                printf("│ 4. Exit                                     │\n");   // option: exit submenu
                                                printf("└─────────────────────────────────────────────┘\n");   // submenu bottom border

                                                choice=0;   // reset choice
                                                if (scanf("%d", &choice) != 1) {   // validate numeric input
                                                    while (getchar() != '\n');  // clear bad input from stdin
                                                    choice = 0; // mark as invalid choice
                                                }
                                                if(choice!=1 && choice!=2 && choice!=3 && choice!=4)   // if invalid option
                                                    printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");   // prompt to enter a valid choice
                                            } while(choice!=1 && choice!=2 && choice!=3 && choice!=4);   // repeat until valid choice

                                            if(choice==1)   // if user chose to edit Name
                                            {
                                                char name[20];   // buffer to hold new name
                                                do   // loop until name validation passes or user exits
                                                {
                                                    printf("\033[0;30m>> Enter the New Name \033[0m\n");   // prompt for new name
                                                    scanf(" %[^\n]",name);   // read full line including spaces
                                                    ret=validatename(name,addressBook);   // validate the new name
                                                    if(ret==1)   // if validation success
                                                    {
                                                        strcpy(addressBook->contacts[i].name,name);   // update contact name
                                                        printf("\033[0;32mName Edited successfully\033[0m\n");   // success message
                                                        saveContactsToFile(addressBook);   // save changes to file
                                                    }
                                                    if(ret==0)   // if validation failed
                                                    {
                                                        int ch;   // variable for handling invalid-name choices
                                                        do{
                                                            printf("┌─────────────────────────────────────────────┐\n");   // sub-submenu top border
                                                            printf("│ 1. Exit edit menu                           │\n");   // option: exit edit
                                                            printf("│ 2. Back                                     │\n");   // option: go back (accept and return)
                                                            printf("│ 3. Re-enter the name                        │\n");   // option: retry entering name
                                                            printf("└─────────────────────────────────────────────┘\n");   // sub-submenu bottom border
                                                            ch=0;   // reset ch
                                                            if (scanf("%d", &ch) != 1) {   // validate numeric input
                                                                while (getchar() != '\n');  // clear buffer
                                                                ch = 0; // invalid
                                                            }
                                                            if(ch==1){goto label;}   // go back to main label (exit edit flow)
                                                            else if(ch==2){ret=1;}   // choose back (treat as accepted to break this loop)
                                                            else if(ch==3){ret=0;}   // retry entering name
                                                            else{printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");}   // invalid input message
                                                        }while (ch != 1 && ch != 2 && ch != 3);   // repeat until valid option
                                                    }
                                                } while(ret!=1);   // repeat until name validated successfully
                                            }
                                            else if(choice==2)   // if user chose to edit Phone number
                                            {
                                                char phone[11];   // buffer for new phone number
                                                do   // loop until phone validation passes or user exits
                                                {
                                                    printf("\033[0;30m>> Enter the New Phone.no\033[0m\n");   // prompt for new phone
                                                    scanf("%s",phone);   // read new phone
                                                    int len=strlen(phone);   // compute length (kept for checks / validation) 
                                                    ret=validatephone(phone,addressBook);   // validate new phone
                                                    if(ret==1)   // if phone validation success
                                                    {
                                                        strcpy(addressBook->contacts[i].phone,phone);   // update phone in contact
                                                        printf("\033[0;32mPhone.no Edited successfully\033[0m\n");   // success message
                                                        saveContactsToFile(addressBook);   // save changes to file
                                                    }
                                                    if(ret==0)   // if validation failed
                                                    {
                                                        int ch;   // variable for invalid-phone choices
                                                        do{
                                                            printf("┌─────────────────────────────────────────────┐\n");   // sub-submenu top border
                                                            printf("│ 1. Exit edit menu                           │\n");   // exit option
                                                            printf("│ 2. Back                                     │\n");   // back option
                                                            printf("│ 3. Re-enter the Phone.no                    │\n");   // retry option
                                                            printf("└─────────────────────────────────────────────┘\n");   // sub-submenu bottom border
                                                            ch=0;   // reset ch
                                                            if (scanf("%d", &ch) != 1) {   // validate numeric input
                                                                while (getchar() != '\n');  // clear buffer
                                                                ch = 0; // invalid
                                                            }
                                                            if(ch==1){goto label;}   // exit to main label
                                                            else if(ch==2){ret=1;}   // back (treat as success to exit loop)
                                                            else if(ch==3){ret=0;}   // retry entering phone
                                                            else{printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");}   // invalid input message
                                                        }while (ch != 1 && ch != 2 && ch != 3);   // repeat until valid option
                                                    }
                                                } while (ret!=1);   // repeat until phone validated successfully
                                            }
                                            else if(choice==3)   // if user chose to edit Email
                                            {
                                                char email[30];   // buffer for new email
                                                do   // loop until email validation passes or user exits
                                                {
                                                    printf("\033[0;30m>> Enter the New Email.id \033[0m\n");   // prompt for email
                                                    scanf(" %[^\n]",email);   // read full email line
                                                    ret=(validateemail(email,addressBook));   // validate new email
                                                    if(ret==1)   // if email validation success
                                                    {
                                                        strcpy(addressBook->contacts[i].email,email);   // update email in contact
                                                        printf("\033[0;32mEmail.id Edited successfully\033[0m\n");   // success message
                                                        saveContactsToFile(addressBook);   // save changes to file
                                                    }
                                                    if(ret!=1)   // if validation failed
                                                    {
                                                        int ch;   // variable for invalid-email choices
                                                        do{
                                                            printf("┌─────────────────────────────────────────────┐\n");   // sub-submenu top border
                                                            printf("│ 1. Exit edit menu                           │\n");   // exit option
                                                            printf("│ 2. Back                                     │\n");   // back option
                                                            printf("│ 3. Re-enter the Email.id                    │\n");   // retry option
                                                            printf("└─────────────────────────────────────────────┘\n");   // sub-submenu bottom border
                                                            ch=0;   // reset ch
                                                            if (scanf("%d", &ch) != 1) {   // validate numeric input
                                                                while (getchar() != '\n');  // clear buffer
                                                                ch = 0; // invalid
                                                            }
                                                            if(ch==1){goto label;}   // exit to main label
                                                            else if(ch==2){ret=1;}   // back (treat as success)
                                                            else if(ch==3){ret=0;}   // retry entering email
                                                            else{printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");}   // invalid input message
                                                        }while (ch != 1 && ch != 2 && ch != 3);   // repeat until valid option
                                                    }
                                                } while (ret!=1);   // repeat until email validated successfully
                                            }
                                            else if(choice==4)   // if user chose to exit edit submenu
                                            {
                                                printf("<<<< Exiting Edit Menu\n");   // exit message
                                                choice=4;   // set choice to exit value
                                                goto labb;   // jump to labb label (return to higher-level flow)
                                            } 
                                            else   // safety fallback (shouldn't normally be reached due to validation)
                                            {
                                                printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");   // invalid choice message
                                            }
                                        } while (choice!=4);   // repeat edit submenu until user exits
                                    }
                                    else if(i==addressBook->contactCount-1)   // if we reached last contact and no match found
                                    {
                                        printf("\033[0;31m!!\033Phone.no not found\n");   // not-found message
                                        goto label;   // go back to main label
                                    }
                                }
                                break;   // break out of switch (end of case 2)

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                                case 3:   // case 3: Edit by Email (user chose to edit using email id)
                                int f=0;   // flag to check if email was found
                                char email[30];   // buffer for input email
                                printf(">> Enter the Email.id of the contact to be Edited\n");   // prompt for email
                                scanf(" %[^\n]",email);   // read email with spaces if any
                                for(int i=0;i<addressBook->contactCount;i++)   // iterate through all contacts
                                {
                                    if(strcmp(addressBook->contacts[i].email,email)==0)   // check if entered email matches a contact
                                    {
                                        f++;   // mark that we found a match
                                        printf("%s %s %s\n",addressBook->contacts[i].name,
                                            addressBook->contacts[i].phone,
                                            addressBook->contacts[i].email);   // display matched contact
                                        do   // enter edit-submenu loop
                                        {
                                            int choice;   // variable for submenu option
                                            do{
                                                printf("┌─────────────────────────────────────────────┐\n│");   // submenu top border
                                                printf("│ \033[0;33m>>>> What do you want to Edit   \033[0m            │\n");   // submenu title
                                                printf("├─────────────────────────────────────────────┤\n");   // divider
                                                printf("│ 1. Name                                     │\n");   // option: edit name
                                                printf("│ 2. Phone.no                                 │\n");   // option: edit phone
                                                printf("│ 3. Email.id                                 │\n");   // option: edit email
                                                printf("│ 4. Exit                                     │\n");   // option: exit submenu
                                                printf("└─────────────────────────────────────────────┘\n");   // submenu bottom border

                                                choice=0;   // reset choice
                                                if (scanf("%d", &choice) != 1) {   // validate numeric input
                                                    while (getchar() != '\n');  // clear invalid input
                                                    choice = 0; // invalid choice
                                                }
                                                if(choice!=1 && choice!=2 && choice!=3 && choice!=4)   // invalid choice
                                                    printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");   // error message
                                            } while(choice!=1 && choice!=2 && choice!=3 && choice!=4);   // repeat until valid choice

                                            if(choice==1)   // user wants to edit Name
                                            {
                                                char name[20];   // buffer for new name
                                                do   // loop until valid name
                                                {
                                                    printf("\033[0;30m>> Enter the New Name\033[0m\n");   // prompt
                                                    scanf(" %[^\n]",name);   // read new name
                                                    ret=validatename(name,addressBook);   // validate name
                                                    if(ret==1)   // if valid
                                                    {
                                                        strcpy(addressBook->contacts[i].name,name);   // update contact
                                                        printf("\033[0;32mName Edited successfully\033[0m\n");   // success message
                                                        saveContactsToFile(addressBook);   // save changes
                                                    }
                                                    if(ret!=1)   // if invalid
                                                    {
                                                        int ch;   // user choice for invalid handling
                                                        do{
                                                            printf("┌─────────────────────────────────────────────┐\n");   // sub-submenu
                                                            printf("│ 1. Exit edit menu                           │\n");
                                                            printf("│ 2. Back                                     │\n");
                                                            printf("│ 3. Re-enter the Name                        │\n");
                                                            printf("└─────────────────────────────────────────────┘\n");
                                                            ch=0;
                                                            if (scanf("%d", &ch) != 1) {   // validate numeric input
                                                                while (getchar() != '\n');  // clear input buffer
                                                                ch = 0; // invalid
                                                            }
                                                            if(ch==1){goto label;}   // exit to main menu
                                                            else if(ch==2){ret=1;}   // back (accept failure as success)
                                                            else if(ch==3){ret=0;}   // retry entering name
                                                            else{printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");}   // error
                                                        }while (ch != 1 && ch != 2 && ch != 3);   // repeat until valid
                                                    }
                                                } while(ret!=1);   // loop until success
                                            }

                                            else if(choice==2)   // user wants to edit Phone number
                                            {
                                                char phone[11];   // buffer for new phone
                                                do   // loop until valid phone
                                                {
                                                    printf("\033[0;30m>> Enter the New Phone.no\033[0m\n");   // prompt
                                                    scanf("%s",phone);   // read phone
                                                    int len=strlen(phone);   // store length (for validation if needed)
                                                    ret=validatephone(phone,addressBook);   // validate phone
                                                    if(ret==1)   // if valid
                                                    {
                                                        strcpy(addressBook->contacts[i].phone,phone);   // update
                                                        printf("\033[0;32mPhone.no Edited successfully\033[0m\n");   // success
                                                        saveContactsToFile(addressBook);   // save file
                                                    }
                                                    if(ret!=1)   // if invalid
                                                    {
                                                        int ch;   // user choice for invalid handling
                                                        do{
                                                            printf("┌─────────────────────────────────────────────┐\n");
                                                            printf("│ 1. Exit edit menu                           │\n");
                                                            printf("│ 2. Back                                     │\n");
                                                            printf("│ 3. Re-enter the Phone.no                    │\n");
                                                            printf("└─────────────────────────────────────────────┘\n");
                                                            ch=0;
                                                            if (scanf("%d", &ch) != 1) {   // validate
                                                                while (getchar() != '\n');  // clear
                                                                ch = 0; // invalid
                                                            }
                                                            if(ch==1){goto label;}   // exit to main
                                                            else if(ch==2){ret=1;}   // back
                                                            else if(ch==3){ret=0;}   // retry
                                                            else{printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");}   // error
                                                        }while (ch != 1 && ch != 2 && ch != 3);
                                                    }
                                                } while (ret!=1);   // repeat until valid
                                            }

                                            else if(choice==3)   // user wants to edit Email
                                            {
                                                char email[30];   // buffer for new email
                                                do   // loop until valid
                                                {
                                                    printf("\033[0;30m>> Enter the New Email.id \033[0m\n");   // prompt
                                                    scanf(" %[^\n]",email);   // read email
                                                    ret=(validateemail(email,addressBook));   // validate
                                                    if(ret==1)   // if valid
                                                    {
                                                        strcpy(addressBook->contacts[i].email,email);   // update
                                                        printf("\033[0;32mEmail.id Edited successfully\033[0m\n");   // success
                                                        saveContactsToFile(addressBook);   // save
                                                    }       
                                                    if(ret!=1)   // if invalid
                                                    {
                                                        int ch;
                                                        do{
                                                            printf("┌─────────────────────────────────────────────┐\n");
                                                            printf("│ 1. Exit edit menu                           │\n");
                                                            printf("│ 2. Back                                     │\n");
                                                            printf("│ 3. Re-enter the Email.id                    │\n");
                                                            printf("└─────────────────────────────────────────────┘\n");
                                                            ch=0;
                                                            if (scanf("%d", &ch) != 1) {   // validate
                                                                while (getchar() != '\n');  // clear
                                                                ch = 0; // invalid
                                                            }
                                                            if(ch==1){goto label;}   // exit
                                                            else if(ch==2){ret=1;}   // back
                                                            else if(ch==3){ret=0;}   // retry
                                                            else{printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");}   // error
                                                        }while (ch != 1 && ch != 2 && ch != 3);
                                                    }
                                                } while (ret!=1);   // repeat until valid
                                            }

                                            else if(choice==4)   // user chose to exit submenu
                                            {
                                                printf("<<<< Exiting Edit Menu\n");   // exit message
                                                choice =0;   // reset choice
                                                goto label;   // go back to main
                                            }
                                            else   // fallback for invalid choice
                                            {
                                                printf("\033[0;30m>> Enter a valid  choice :\033[0m\n");   // error message
                                            }
                                        } while (choice!=4);   // keep showing submenu until exit
                                    }
                                    else if(i==addressBook->contactCount-1 && f==0)   // if end reached and no match
                                    {
                                        printf("\033[0;31m!!\033Email.id not found\n");   // not found message
                                        goto label;   // back to main
                                    }
                                }
                                break;   // end of case 3
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                            case 4:   // case 4: Exit
                                printf("<<<< Exiting Edit Menu\n");   // exit message
                                labb :   // label used for jumping from inside menus
                                choice=4;   // set choice to exit
                                break;   // exit switch
                            }
                
}while (choice!=4);   // repeat main menu until exit
}  


void deleteContact(AddressBook *addressBook)
{
    int ret = 0;   // return flag for validations
    int choice;    // menu choice
    do {
        do {
            printf("\n");   // print empty line
            printf("╔═════════════════════════════════════════════════════════╗\n");   // box top border
            printf("║\033[1;33m >>>> Contact Deletion.\033[0m                                  ║\n");   // menu heading
            printf("╠═════════════════════════════════════════════════════════╣\n");   // separator line
            printf("║ 1. Delete by Name                                       ║\n");   // option 1
            printf("║ 2. Delete by Phone                                      ║\n");   // option 2
            printf("║ 3. Delete by Email                                      ║\n");   // option 3
            printf("║ 4. Exit                                                 ║\n");   // option 4
            printf("║\033[0;30m >> Enter Your Choice :\033[0m                                  ║\n");   // input prompt
            printf("╚═════════════════════════════════════════════════════════╝\n");   // bottom border
            choice = 0;   // reset choice
            if (scanf("%d", &choice) != 1) {   // validate integer input
                while (getchar() != '\n');  // clear invalid input
                choice = 0; // set invalid choice
            }
            if (choice != 1 && choice != 2 && choice != 3 && choice != 4)
                printf("\033[0;30m>> Enter a valid choice :\033[0m\n");   // invalid choice prompt
        } while (choice != 1 && choice != 2 && choice != 3 && choice != 4);

        switch (choice) {
            case 1: {   // Delete by Name
                char name[20];   // input name
                int x = 0, mark = 0;   // count matches, store index
                do {
                    printf(">> Enter the Name of the contact to be Deleted\n");
                    scanf(" %[^\n]", name);   // take name input
                    ret = validatename(name, addressBook);   // validate entered name
                } while (ret != 1);

                for (int i = 0; i < addressBook->contactCount; i++) {
                    if (strcmp(addressBook->contacts[i].name, name) == 0) {   // compare entered name with existing names
                        x++;   // increment match count
                        printf("%s %s %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);   // print contact details
                        mark = i;   // store index of found contact
                    }
                }

                if (x == 1) {   // if only one contact matches
                    do {
                        do {
                            printf("~~ Are you sure you want to delete this contact ??\n1.Yes\n2.No\n");   // confirmation
                            choice = 0;
                            if (scanf("%d", &choice) != 1) {   // validate input
                                while (getchar() != '\n');
                                choice = 0;
                            }
                            if (choice != 1 && choice != 2)
                                printf("\033[0;30m>> Enter a valid choice :\033[0m\n");
                        } while (choice != 1 && choice != 2);

                        if (choice == 1) {   // confirmed deletion
                            for (int i = mark; i < addressBook->contactCount - 1; i++) {   // shift contacts left
                                strcpy(addressBook->contacts[i].name, addressBook->contacts[i + 1].name);
                                strcpy(addressBook->contacts[i].phone, addressBook->contacts[i + 1].phone);
                                strcpy(addressBook->contacts[i].email, addressBook->contacts[i + 1].email);
                            }
                            addressBook->contactCount--;   // reduce count
                            printf("\033[0;32mContact deleted successfully\033[0m\n");
                            choice = 2;   // exit loop
                        } else if (choice == 2) {   // not deleting
                            printf("\033[0;31m!!\033[0m Contact not deleted\n");
                            choice = 2;
                        }
                    } while (choice != 2);
                    // choice = 4;   // return to menu
                } else if (x == 0) {   // no contact found
                    printf("\033[0;31m!!\033[0m Name not found\n");
                    // choice = 4;
                } else if (x > 1) {   // multiple contacts with same name
                    printf(">>>> %d contacts found with this name\n", x);
                    do {
                        do {
                            printf("~~ Do you want to delete using:\n1. Phone\n2. Email\n3. Exit\n");   // ask how to disambiguate
                            choice = 0;
                            if (scanf("%d", &choice) != 1) {   // validate input
                                while (getchar() != '\n');
                                choice = 0;
                            }
                            if (choice != 1 && choice != 2 && choice != 3)
                                printf("\033[0;30m>> Enter a valid choice :\033[0m\n");
                        } while (choice != 1 && choice != 2 && choice != 3);

                        if (choice == 1) 
                        {   // delete by phone
                            char phone[11];
                            printf(">> Enter the Phone.no of the contact to be Deleted\n");
                            scanf("%s", phone);
                            for (int i = 0; i < addressBook->contactCount; i++)
                             {
                                if (strcmp(addressBook->contacts[i].phone, phone) == 0) {   // match found
                                    printf("%s %s %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                                    do {
                                        do {
                                            printf("~~ Are you sure you want to delete this contact ??\n1.Yes\n2.No\n");   // confirmation
                                            choice = 0;
                                            if (scanf("%d", &choice) != 1) {   // validate input
                                                while (getchar() != '\n');
                                                choice = 0;
                                            }
                                            if (choice != 1 && choice != 2)
                                                printf("\033[0;30m>> Enter a valid choice :\033[0m\n");
                                        } while (choice != 1 && choice != 2);

                                        if (choice == 1) {   // confirmed
                                            for (int j = i; j < addressBook->contactCount - 1; j++) {   // shift left
                                                strcpy(addressBook->contacts[j].name, addressBook->contacts[j + 1].name);
                                                strcpy(addressBook->contacts[j].phone, addressBook->contacts[j + 1].phone);
                                                strcpy(addressBook->contacts[j].email, addressBook->contacts[j + 1].email);
                                            }
                                            addressBook->contactCount--;
                                            printf("\033[0;32mContact deleted successfully\033[0m\n");
                                            choice = 2;
                                        } else if (choice == 2) {   // not deleting
                                            printf("\033[0;31m!!\033[0m Contact not deleted\n");
                                            choice = 2;
                                        }
                                    } while (choice != 2);
                                } else if (i == addressBook->contactCount - 1) {
                                    printf("\033[0;31m!!\033[0m Phone.no not found\n");   // if not found
                                }
                            }
                            choice = 3;   // exit inner loop
                        } 

                        else if (choice == 2) {   // delete by email if duplicates
                            char email[30];
                            printf(">> Enter the Email.id of the contact to be Deleted\n");
                            scanf(" %[^\n]", email);
                            for (int i = 0; i < addressBook->contactCount; i++) {
                                if (strcmp(addressBook->contacts[i].email, email) == 0) {   // match email
                                    printf("%s %s %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                                    do {
                                        do {
                                            printf("~~ Are you sure you want to delete this contact ??\n1.Yes\n2.No\n");   // confirmation
                                            choice = 0;
                                            if (scanf("%d", &choice) != 1) {   // validate input
                                                while (getchar() != '\n');
                                                choice = 0;
                                            }
                                            if (choice != 1 && choice != 2)
                                                printf("\033[0;30m>> Enter a valid choice :\033[0m\n");
                                        } while (choice != 1 && choice != 2);

                                        if (choice == 1) {   // confirmed
                                            for (int j = i; j < addressBook->contactCount - 1; j++) {   // shift left
                                                strcpy(addressBook->contacts[j].name, addressBook->contacts[j + 1].name);
                                                strcpy(addressBook->contacts[j].phone, addressBook->contacts[j + 1].phone);
                                                strcpy(addressBook->contacts[j].email, addressBook->contacts[j + 1].email);
                                            }
                                            addressBook->contactCount--;
                                            printf("\033[0;32mContact deleted successfully\033[0m\n");
                                            choice = 2;
                                        } else if (choice == 2) {   // not deleting
                                            printf("\033[0;31m!!\033[0m Contact not deleted\n");
                                            choice = 2;
                                        }
                                    } while (choice != 2);
                                } else if (i == addressBook->contactCount - 1) {
                                    printf("\033[0;31m!!\033[0m Email.id not found\n");   // no email match
                                }
                            }
                            // choice = 3;   // exit sub menu
                        } else if (choice == 3) {
                            printf("<<<< Exiting Deletion Menu\n");   // exit option
                            choice = 3;
                        }
                    } while (choice != 3);
                }
                // choice = 4;   // back to main menu
                break;
            }

            case 2: {   // Delete by Phone
                char phone[11];
                int mark1 = 0;
                printf(">> Enter the Phone.no of the contact to be Deleted\n");
                scanf("%s", phone);
                for (int i = 0; i < addressBook->contactCount; i++) {
                    mark1 = 1;   // flag set
                    if (strcmp(addressBook->contacts[i].phone, phone) == 0) {   // phone matched
                        printf("%s %s %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                        do {
                            do {
                                printf("~~ Are you sure you want to delete this contact ??\n1.Yes\n2.No\n");   // confirm
                                choice = 0;
                                if (scanf("%d", &choice) != 1) {   // validate
                                    while (getchar() != '\n');
                                    choice = 0;
                                }
                                if (choice != 1 && choice != 2)
                                    printf("\033[0;30m>> Enter a valid choice :\033[0m\n");
                            } while (choice != 1 && choice != 2);

                            if (choice == 1) {   // confirmed
                                for (int j = i; j < addressBook->contactCount - 1; j++) {   // shift left
                                    strcpy(addressBook->contacts[j].name, addressBook->contacts[j + 1].name);
                                    strcpy(addressBook->contacts[j].phone, addressBook->contacts[j + 1].phone);
                                    strcpy(addressBook->contacts[j].email, addressBook->contacts[j + 1].email);
                                }
                                addressBook->contactCount--;
                                printf("\033[0;32mContact deleted successfully\033[0m\n");
                                choice = 2;
                            } else if (choice == 2) {   // not deleting
                                printf("\033[0;31m!!\033[0m Contact not deleted\n");
                                choice = 2;
                            }
                        } while (choice != 2);
                    } else if (i == addressBook->contactCount - 1) {
                        printf("\033[0;31m!!\033[0m Phone.no not found\n");
                    }
                }
                if (mark1 == 0)
                    printf("\033[0;31m!!\033[0m Phone.no not found\n");
                // choice = 4;
                break;
            }

            case 3: {   // Delete by Email
                char email[30];
                int mark2 = 0;
                printf(">> Enter the Email.id of the contact to be Deleted\n");
                scanf(" %[^\n]", email);
                for (int i = 0; i < addressBook->contactCount; i++) {
                    mark2 = 1;
                    if (strcmp(addressBook->contacts[i].email, email) == 0) {   // email matched
                        do {
                            do {
                                printf("~~ Are you sure you want to delete this contact ??\n1.Yes\n2.No\n");   // confirm
                                choice = 0;
                                if (scanf("%d", &choice) != 1) {   // validate
                                    while (getchar() != '\n');
                                    choice = 0;
                                }
                                if (choice != 1 && choice != 2)
                                    printf("\033[0;30m>> Enter a valid choice :\033[0m\n");
                            } while (choice != 1 && choice != 2);

                            if (choice == 1) {   // confirmed
                                for (int j = i; j < addressBook->contactCount - 1; j++) {   // shift left
                                    strcpy(addressBook->contacts[j].name, addressBook->contacts[j + 1].name);
                                    strcpy(addressBook->contacts[j].phone, addressBook->contacts[j + 1].phone);
                                    strcpy(addressBook->contacts[j].email, addressBook->contacts[j + 1].email);
                                }
                                addressBook->contactCount--;
                                printf("\033[0;32mContact deleted successfully\033[0m\n");
                                choice = 2;
                            } else if (choice == 2) {   // not deleting
                                printf("\033[0;31m!!\033[0m Contact not deleted\n");
                                choice = 2;
                            }
                        } while (choice != 2);
                    } else if (i == addressBook->contactCount - 1) {
                        printf("\033[0;31m!!\033[0m Email.id not found\n");
                    }
                }
                if (mark2 == 0)
                    printf("\033[0;31m!!\033[0m Email.id not found\n");
                // choice = 4;
                break;
            }

            case 4:   // Exit
                printf("<<<< Exiting Deletion Menu\n");
                choice = 4;
                break;
        }
    } while (choice != 4);   // loop until exit
}



   