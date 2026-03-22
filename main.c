/*
Documentation:
Name:Vedic G
Date:2/09/25 - 21/09/25
Description:
It stores and manages contacts with details like name, phone number, and email.
It allows users to create, search, edit, list, and delete contacts.
The Address Book project is a simple yet practical application designed to store, manage, and retrieve contact
information efficiently. It allows users to add details such as name, phone number, email address, and other relevant information,
and provides functionalities like searching, editing, and deleting contacts.
The project demonstrates fundamental concepts of data storage, file handling, and structured programming,
making it a useful tool for understanding how real-world applications manage user data.
Easy storage and organization of contacts in one place
Quick searching and retrieval of contact details
Allows editing, updating, and deleting of contact information
Saves time and effort compared to manual record-keeping
Enhances data management skills
Provides a foundation for advanced applications like database systems
Simple and user-friendly interface for smooth usage
*/
#include <stdio.h>
#include "file.h"
#include "contact.h"
#include "validation.h"
#include "populate.h"

int main()
{
    int choice;
    int sortChoice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do
    {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Save contacts\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            createContact(&addressBook);
            break;
        case 2:
            searchContact(&addressBook);
            break;
        case 3:
            editContact(&addressBook);
            break;
        case 4:
            deleteContact(&addressBook);
            break;
        case 5:
            listContacts(&addressBook, sortChoice);
            break;
        case 6:
            printf("Saving and Exiting...\n");
            saveContactsToFile(&addressBook);
            break;
        default:
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7);

    return 0;
}
