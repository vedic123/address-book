#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include "validation.h"
int validate_name(char name[]) // validate name
{
    int len = strlen(name);
    if (len == 0)
    {
        return 0;
    }
    for (int i = 0; i < len; i++) // condition to check the length of the name and check the charecter is alphanumeric
    {
        if (!((name[i] >= 'a' && name[i] <= 'z') || (name[i] >= 'A' && name[i] <= 'Z') || name[i] == ' ' || name[i] == '.')) // name should include space and dot charecter
        {
            return 0; // should be upper lower case or space or dot in your name
        }
    }
    return 1; // valid name
}
int validate_phno(char num[]) // validate phone number
{
    int len = strlen(num);
    if (len != 10)
    {
        return 0;
    }
    for (int i = 0; i < len; i++) // check if phone number consist of digits in range 0to 9 and verify its 10 charecters
    {
        if (num[i] < '0' || num[i] > '9')
        {
            return 0; // should only be digits
        }
    }
    return 1; // valid phone number
}
int validate_email(char mail[]) // validate email
{
    char temp[100];
    strncpy(temp, mail, sizeof(temp) - 1);
    temp[sizeof(temp) - 1] = '\0';
    int count = 0;
    for (int i = 0; temp[i] != '\0'; i++)
    {
        if (temp[i] == '@')
        {
            count++; // increment count whenever encountered with @
        }
    }
    if (count != 1)
    {
        return 0; // must contain exactly one @
    }
    char *username = strtok(temp, "@");
    char *domain = strtok(NULL, "@");
    char *extra = strtok(NULL, "@");
    if (username == NULL || domain == NULL)
    {
        return 0;
    }

    if (username[0] == '.' || username[0] == '_' || username[0] == '-') // check the username
    {
        return 0; // cannot start with the charecters
    }
    for (int i = 0; username[i] != '\0'; i++)
    {
        char c = username[i];
        if (!(islower(c) || isdigit(c) || c == '.' || c == '_'))
        {
            return 0; // should be lower case alphabet digit or dot or space
        }
    }
    char *dotcom = strstr(domain, ".com"); // check domain must end with .com
    if (dotcom == NULL || strcmp(dotcom, ".com") != 0)
    {
        return 0; // must end with .com
    }
    int len;
    for (int i = 0; domain[i] && &domain[i] < dotcom; i++) // check domain name part before .com
    {
        if (!islower(domain[i]))
        {
            return 0; // only lowercase letters allowed in domain
        }
        len++;
    }
    if (len < 1) // if charecter of the domain is not atleast equal to one
    {
        return 0;
    }
    return 1; // valid
}
int isPhoneUnique(AddressBook *addressBook, const char *phone) // checks if the phone number is unique
{
    for (int i = 0; i < addressBook->contactCount; i++) // checks for contact count number of times
    {
        if (strcmp(addressBook->contacts[i].phone, phone) == 0) // compare phone number user entered and entire contacts list
        {
            return 0;
        }
    }
    return 1;
}

int isEmailUnique(AddressBook *addressBook, const char *email) // checks if the email entered is unique
{
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].email, email) == 0) // compare email entered by user and email in contact list
        {
            return 0;
        }
    }
    return 1;
}

int iseditemailunique(AddressBook *addressBook, const char *email, int index1)
{
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (i == index1)
        {
            continue; // skip the current contact being edited
        }
        if (strcmp(addressBook->contacts[i].email, email) == 0)
        {
            return 0; // email is not unique
        }
    }
    return 1; // email is unique
}

int iseditphoneunique(AddressBook *addressBook, const char *phone, int index)
{
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (i == index)
        {
            continue; // skip the current contact being edited
        }
        if (strcmp(addressBook->contacts[i].phone, phone) == 0)
        {
            return 0; // phone number is not unique
        }
    }
    return 1; // phone number unique
}