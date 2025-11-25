#ifndef fitur2_H
#define fitur2_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "../adt/user.h"

void registerUser(ListUser *l, char *currentID);

void login(ListUser l, char *currentID);

void logout(ListUser l, char *currentID);

#endif