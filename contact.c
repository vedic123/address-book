#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "validation.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook, int sortCriteria)
{
    // Sort contacts based on the chosen criteria
    if (addressBook->contactCount == 0) // if contact count is 0 then print the below statement
    {
        printf("No contacts to display,please create contact");
    }
    for (int i = 0; i < addressBook->contactCount; i++) // prints all the parameters
    {
        printf(" %d. %s %s %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
}

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    // populateAddressBook(addressBook);

    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS);              // Exit the program
}

void createContact(AddressBook *addressBook)
{
    /* Define the logic to create a Contacts */
    Contact c;
    int valid;
    int cont, index;
    printf("Enter the number of contacts to create: ");
    scanf("%d", &cont);            // read the number of contacts to create
    for (int i = 0; i < cont; i++) // run the loop for cont number of times
    {
        do
        {
            printf("Enter the name: ");
            scanf(" %[^\n]", c.name);      // read name from the user
            valid = validate_name(c.name); // validate the name using function defined by the user
            if (!valid)                    // if not valid print the invalid message
            {
                printf("Invalid name, Please try again\n");
            }
        } while (!valid); // runs the loop again and again untill valid

        do
        {
            printf("Enter the phone number: ");
            scanf(" %[^\n]", c.phone);                         // reads the phone number entered by the user
            valid = validate_phno(c.phone);                    // function call occurs to validate phone number entered by the user
            if (valid && !isPhoneUnique(addressBook, c.phone)) // check for uniqueness and checks if number is valid
            {
                valid = 0;
                printf("Phone number already exists, Please try again\n");
                goto label;
            }
            if (!valid)
            {
                printf("Invalid phone number, Please try again\n");
            }
        label:
        } while (!valid); // runs loop again and again untill false

        do
        {
            printf("Enter the email id: ");
            scanf(" %[^\n]", c.email);                         // read the email from the user
            valid = validate_email(c.email);                   // validte the email wheather it is in proper format
            if (valid && !isEmailUnique(addressBook, c.email)) // checks for the uniqueness of the mail
            {
                valid = 0;
                printf("Email id already exists, Please try again\n");
                goto label1;
            }
            if (!valid)
            {
                printf("Invalid email id, Please try again\n");
            }
        label1:
        } while (!valid); // runs loop again and again untill false
        addressBook->contacts[addressBook->contactCount++] = c; // contacts are being stored one by one
    }
}

void searchContact(AddressBook *addressBook)
{
    /* Define the logic for searchcontact */
    int choice, i, found, valid, count = 0;
    char name[50];
    char phone[20];
    char email[50];
    do
    {
        printf("Search Menu:\n"); // search menu is printed
        printf("1. Name\n");
        printf("2. Phone Number\n");
        printf("3. Email\n");
        printf("4. Exit\n");
        printf("Enter the choice you want to search:\n");
        scanf("%d", &choice); // read the choice entered by the user
        found = 0;
        switch (choice) // switch case
        {
        case 1:
            printf("Enter the name to search:");
            scanf(" %[^\n]", name);
            int temp = validate_name(name); // name validation is done first
            do
            {
                if (!temp) // if not valid then prompt invalid name
                {
                    printf("Invalid name please try again\n");
                    break;
                }
                count = 0;
                for (i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(addressBook->contacts[i].name, name) == 0) // comparing the name entered by user with the name in address book
                    {
                        count++;
                        printf("%d. Name : %s Phone : %s Email : %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                        found = 1;
                    }
                }
                if (count > 1) // if there are one or more than one contacts in the address book then use phone number to search
                {
                    printf("There are %d number of same names validate using phone number\n", count);
                    printf("Enter the phone number to search:");
                    scanf(" %[^\n]", phone);
                    valid = validate_phno(phone); // validate phone number entered by the user
                    if (!valid)                   // if a valid phone number is not entered prompt the below message
                    {
                        printf("Invalid phone number please try again\n");
                        break;
                    }
                    for (i = 0; i < addressBook->contactCount; i++) // run the loop for addressBook->contactCount number of times
                    {
                        if (strcmp(phone, addressBook->contacts[i].phone) == 0) // compare the number with other numbers in the address book
                        {
                            printf("%d. Name : %s Phone : %s Email : %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                            found = 1;
                        }
                    }
                    if (!found) // phone number entered not found then print the below message
                    {
                        printf("Entered phone number is not found please try again\n");
                    }
                }
            } while (!(temp || valid)); // run loop untill contact is being searched
            if (!found)
            {
                printf("Entered name is not found please try again\n");
            }
            break;

        case 2:
            printf("Enter the phone number to search:");
            scanf(" %[^\n]", phone);
            valid = validate_phno(phone); // validate phone number
            do
            {
                if (!valid) // not valid prints invalid messsage
                {
                    printf("Invalid phone number please try again\n");
                    break;
                }
                for (i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(phone, addressBook->contacts[i].phone) == 0) // comparing phone number entered by user with all address book phone number which already exists
                    {
                        printf("%d. Name : %s Phone : %s Email : %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                        found = 1;
                    }
                }
            } while (!valid); // till number is valid run the loop
            if (!found) // if number is not found using the strcmp then print not found
            {
                printf("Entered phone number is not found please try again\n");
            }
            break;

        case 3:
            printf("Enter the email to search:");
            scanf(" %[^\n]", email);
            valid = validate_email(email); // validate email id
            do
            {
                if (!valid) // entered phone number is not found
                {
                    printf("Invalid email please try again\n");
                    break;
                }
                for (i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(email, addressBook->contacts[i].email) == 0) // compare email entered by user with the once already created
                    {
                        printf("%d. Name : %s Phone : %s Email : %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                        found = 1;
                    }
                }
            } while (!valid); // run loop untill valid email
            if (!found)
            {
                printf("Entered email is not found please try again\n");
            }
            break;

        case 4:
            printf("Exiting search menu\n"); // come out of the search contact option
            break;

        default:
            printf("Invalid choice! Please try again.\n"); // if choice is >4 and <1 this print statement gets executed
        }
    } while (choice != 4);
}

void editContact(AddressBook *addressBook)
{
    /* Define the logic for editcontact */
    int choice, i, found;
    char name[50];
    char phone[20];
    char address[50];
    do
    {
        printf("Edit Menu\n"); // the edit menu displayed
        printf("1. Name\n");
        printf("2. Phone Number\n");
        printf("3. Email\n");
        printf("4. Exit\n");
        printf("Enter the choice: ");
        scanf("%d", &choice); // read the choice entered by the user
        switch (choice)
        {
        case 1:
            printf("Enter the index number:");
            scanf("%d", &i); // scans the index number
            i = i - 1;
            if (i >= 0 && i <= addressBook->contactCount) // checks if the index number is in range
            {
                printf("Contact Details: \n");
                printf("%s %s %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                do
                {
                    printf("Enter the new name:");
                    scanf(" %[^\n]", addressBook->contacts[i].name);  // scan the new name entered by the user and written in place of the old name
                    if (validate_name(addressBook->contacts[i].name)) // validate if the new name is valid according to our requirments
                    {
                        printf("Name updated succesfully\n");
                        printf("%s %s %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                        break; // if name is being updated it comes out of the while loop
                    }
                    else // if not valid name
                    {
                        printf("Enter a valid name\n");
                    }
                } while (1);
            }
            else // if index number is not in range
            {
                printf("Enter a valid index number\n");
            }
            break;

        case 2:
            printf("Enter the index number:");
            scanf("%d", &i); // scans the index number
            i = i - 1;
            if (i >= 0 && i <= addressBook->contactCount) // checks if the index number is in range
            {
                printf("Contact Details: \n");
                printf("%s %s %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                do
                {
                    printf("Enter the new phone number:");
                    scanf(" %[^\n]", addressBook->contacts[i].phone); // scan the new number entered by the user and written in place of the old number

                    if (validate_phno(addressBook->contacts[i].phone) && iseditphoneunique(addressBook, addressBook->contacts[i].phone, i)) // validate if the new number is valid according to our requirments
                    {
                        printf("Phone Number updated succesfully\n");
                        printf("%s %s %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                        break; // if number is being updated it comes out of the while loop
                    }
                    else // if not valid number
                    {
                        printf("Enter a valid phone number\n");
                    }
                } while (1);
            }
            else // if index number is not in range
            {
                printf("Enter a valid index number\n");
            }
            break;

        case 3:
            printf("Enter the index number:");
            scanf("%d", &i); // scans the index number
            i = i - 1;
            if (i >= 0 && i <= addressBook->contactCount) // checks if the index number is in range
            {
                printf("Contact Details: \n");
                printf("%s %s %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                do
                {
                    printf("Enter the new email:");
                    scanf(" %[^\n]", addressBook->contacts[i].email);                                                                        // scan the new email entered by the user and written in place of the old email
                    if (validate_email(addressBook->contacts[i].email) && iseditemailunique(addressBook, addressBook->contacts[i].email, i)) // validate if the new email is valid according to our requirments
                    {
                        printf("email updated succesfully\n");
                        printf("%s %s %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                        break; // if email is being updated it comes out of the while loop
                    }
                    else // if not valid email
                    {
                        printf("Enter a valid email\n");
                    }
                } while (1);
            }
            else // if index number is not in range
            {
                printf("Enter a valid index number\n");
            }
            break;
        case 4:
            printf("Exiting the menu\n"); // exit the menu
            break;

        default:
            printf("Enter a valid choice\n"); // if i<0 and i>cc
        }
    } while (choice != 4);
}

void deleteContact(AddressBook *addressBook)
{
    /* Define the logic for deletecontact */
    int choice, i, found, valid, index, temp;
    char name[50];
    char phone[20];
    char email[50];

    do
    {
        printf("Delete Menu:\n"); // delete menu id is displayed
        printf("1. Name\n");
        printf("2. Phone Number\n");
        printf("3. Email\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice); // read the choice entered by the user

        found = 0;
        temp = 0;
        switch (choice)
        {
        case 1:
            printf("Enter the name to search for deletion: ");
            scanf(" %[^\n]", name);
            valid = validate_name(name); // validate name entered by the user
            if (!valid)                  // checks for validation
            {
                printf("Enter a valid name\n");
                break;
            }
            printf("Matching contacts:\n");
            for (int i = 0; i < addressBook->contactCount; i++)
            {
                if (strcmp(addressBook->contacts[i].name, name) == 0) // compares the name with all contacts name in the address book
                {
                    printf("%d: %s %s %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                    found = 1; // if contact is found in list of contacts
                }
            }
            if (found) // delete the contact if found
            {
                printf("Enter the index number to delete: ");
                scanf("%d", &index); // read the index number to delete from the user
                index--;             // since index starts from 0

                if (index >= 0 && index < addressBook->contactCount) // checks if index is in range
                {
                    for (int j = index; j < addressBook->contactCount - 1; j++)
                    {
                        addressBook->contacts[j] = addressBook->contacts[j + 1]; 
                    }
                    addressBook->contactCount--; // reducing count by one
                    printf("Contact deleted successfully.\n");
                }
                else // entered index number is not valid
                {
                    printf("Invalid index.\n");
                }
            }
            else // no contact is found with that name
            {
                printf("No contact found with that name.\n");
            }
            break;

        case 2:
            printf("Enter the phone number to search for deletion: ");
            scanf(" %[^\n]", phone);
            valid = validate_phno(phone); // validate phone number entered by the user
            if (!valid)                   // checks for validation
            {
                printf("Enter a valid phone number\n");
                break;
            }
            printf("Matching contact:\n");
            for (int i = 0; i < addressBook->contactCount; i++)
            {
                if (strcmp(addressBook->contacts[i].phone, phone) == 0) // compares the phone number with all contacts phone number in the address book
                {
                    printf(" %d: %s %s %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                    found = 1; // if contact is found in list of contacts
                }
            }
            if (found) // delete the contact if found
            {
                printf("Enter the index number to delete: ");
                scanf("%d", &index); // read the index number to delete from the user
                index--;             // since index starts from 0

                if (index >= 0 && index < addressBook->contactCount) // checks if index is in range
                {
                    for (int j = index; j < addressBook->contactCount - 1; j++)
                    {
                        addressBook->contacts[j] = addressBook->contacts[j + 1]; // shifting the contact one step back
                    }
                    addressBook->contactCount--; // reducing count by one
                    printf("Contact deleted successfully.\n");
                }
                else // entered index number is not valid
                {
                    printf("Invalid index.\n");
                }
            }
            else // no contact is found with that phone number
            {
                printf("No contact found with that phone number.\n");
            }
            break;

        case 3:
            printf("Enter the email to search for deletion: ");
            scanf(" %[^\n]", email);
            valid = validate_email(email); // validate email id entered by the user
            if (!valid)                    // checks for validation
            {
                printf("Enter a valid email\n");
                break;
            }
            printf("Matching contact:\n");
            for (int i = 0; i < addressBook->contactCount; i++)
            {
                if (strcmp(addressBook->contacts[i].email, email) == 0) // compares the email with all contacts email in the address book
                {
                    printf("%d: %s %s %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                    found = 1; // if contact is found in list of contacts
                }
            }
            if (found) // delete the contact if found
            {
                printf("Enter the index number to delete: ");
                scanf("%d", &index); // read the index number to delete from the user
                index--;             // since index starts from 0

                if (index >= 0 && index < addressBook->contactCount) // checks if index is in range
                {
                    for (int j = index; j < addressBook->contactCount - 1; j++)
                    {
                        addressBook->contacts[j] = addressBook->contacts[j + 1]; // shifting the contact one step back
                    }
                    addressBook->contactCount--; // reducing count by one
                    printf("Contact deleted successfully.\n");
                }
                else // entered index number is not valid
                {
                    printf("Invalid index.\n");
                }
            }
            else // no contact is found with that email
            {
                printf("No contact found with that email.\n");
            }
            break;

        case 4:
            printf("Exiting delete menu.\n"); // exit the delete menu
            break;

        default:
            printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 4);
}