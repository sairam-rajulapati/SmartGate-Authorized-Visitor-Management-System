#include <string.h>       // Provides strcmp() for string comparison
#include "database.h"     // Include database function declarations

// Array containing the list of authorized visitor IDs
const char *ids[11] = {
    "441", "442", "443", "444", "445",
    "446", "447", "448", "449", "450", "451"
};

// Stores the administrator password
const char password[] = "0511";

// Function to check whether the entered visitor ID is valid
int Check_ID(char *id)
{
    int i;

    // Compare the entered ID with all stored visitor IDs
    for(i = 0; i < 11; i++)
    {
        // strcmp() returns 0 when both strings are equal
        if(strcmp(id, ids[i]) == 0)
            return 1;     // Return 1 if the ID is valid
    }

    return 0;             // Return 0 if the ID is not found
}

// Function to verify the administrator password
int Check_Password(char *pass)
{
    // Compare the entered password with the stored password
    if(strcmp(pass, password) == 0)
    {
        return 1;         // Return 1 if the password is correct
    }

    return 0;             // Return 0 if the password is incorrect
}

