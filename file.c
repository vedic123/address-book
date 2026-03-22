#include <stdio.h>
#include "file.h"
#include "contact.h"
void saveContactsToFile(AddressBook *addressBook) // save contacts
{
    FILE *fptr;                       // file pointer is created
    fptr = fopen("contact.csv", "w"); // opening the file in write mode
    if (fptr == NULL)                 // if the file does not contain anything
    {
        printf("The file is empty\n");
        return;
    }
    fprintf(fptr, "%d\n", addressBook->contactCount);   // file pointer is pointing to the first line and prints the cc using fprintf
    for (int i = 0; i < addressBook->contactCount; i++) // prints all the contacts in the file in .csv file
    {
        fprintf(fptr, "%d,%s,%s,%s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
    fclose(fptr); // close the file pointer
    printf("contact saved sucessfully");
}

void loadContactsFromFile(AddressBook *addressBook) // load contacts
{
    {
        FILE *fptr;                       // creates a file pointer
        fptr = fopen("contact.csv", "r"); // open the file in the read mode
        if (fptr == NULL)                 // file does not contain anything
        {
            printf("The file is empty\n");
            return;
        }
        fscanf(fptr, "%d\n", &addressBook->contactCount); // file pointer is pointing to the first line and scan the cc using fscanf
        int j;
        for (int i = 0; i < addressBook->contactCount; i++) // reads all the contacts in the .csv file
        {
            fscanf(fptr, "%d,%[^,],%[^,],%[^\n]\n", &j, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        }
        fclose(fptr); // close the file pointer
    }
}