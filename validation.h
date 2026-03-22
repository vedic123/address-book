#ifndef VALIDATION_H
#define VALIDATION_H

int validate_name(char name[]);
int validate_phno(char num[]);
int validate_email(char mail[]);
int isPhoneUnique(AddressBook* addressBook, const char* phone);
int isEmailUnique(AddressBook* addressBook, const char* email);
int iseditphoneunique(AddressBook* addressBook, const char* phone, int index);
int iseditemailunique(AddressBook* addressBook, const char* email, int index1);

#endif