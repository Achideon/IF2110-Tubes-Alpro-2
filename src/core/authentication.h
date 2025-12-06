#ifndef fitur2_H
#define fitur2_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "../adt/user.h"
#include "../adt/comment.h"

extern char loginID[8];
extern ListUser *users;

void registerUser();

void login();

void login();

void logout();

void profile(Word username);

int countUserComments(char *user_id, CommentTree root);

int countUserCommentsAllComments(char *user_id);

#endif