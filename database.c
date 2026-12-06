/* Database module: stores the authorized visitor IDs
and admin password, then checks user input. */

#include<string.h>
#include "database.h"

/* List of visitor IDs allowed to use the gate. */
const char *ids[11]={"441","442","443","444","445",
                     "446","447","448","449","450","451"};

/* Admin password used by the password validation function. */
const char password[]="0511";
										 
/* Compare the entered ID with each authorized ID; 
return 1 for a match, otherwise 0. */
int Check_ID(char *id)
{
int i;
for(i=0;i<11;i++)
{
if(strcmp(id,ids[i])==0)
return 1;
}
return 0;
}

/* Compare the entered password with the stored admin password. */
int Check_Password(char *pass)
{
if(strcmp(pass,password)==0)
{
return 1;
}
return 0;
}
