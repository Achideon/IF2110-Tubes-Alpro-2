#ifndef POSTLIST_H
#define POSTLIST_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "post.h"
#include "boolean.h"

typedef struct PostNode *PostAddress;
typedef struct PostNode {
    Post info;
    PostAddress next;
} PostNode;

#define PL_INFO(P)   (P)->info
#define PL_NEXT(P)   (P)->next

/* Membuat list kosong */
void CreatePostList(PostAddress *L);

/* Alokasi node baru */
PostAddress NewPostNode(Post val);

/* Cek list kosong */
boolean IsPostListEmpty(PostAddress L);

/* Insert last */
PostAddress InsertLastPost(PostAddress *L, Post val);

/* Search post by ID */
PostAddress SearchPostByID(PostAddress L, char *post_id);

/* Delete a post by ID */
boolean DeletePostByID(PostAddress *L, char *post_id);

#endif
