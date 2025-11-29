#ifndef fitur2_H
#define fitur2_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "../adt/user.h"

extern char loginID[8];

void registerUser(ListUser *l);

void login(ListUser l);

void logout(ListUser l);

#endif