#ifndef POST_H
#define POST_H

#include <string.h>
#include <stdio.h>
#include <time.h>

#define MAX_TITLE_LEN 256
#define MAX_CONTENT_LEN 1024

typedef struct
{
    char id[8];        // "POST001"
    char sub_id[8];    // "SUB001"
    char author_id[8]; // "USER001"
    char title[MAX_TITLE_LEN];
    char content[MAX_CONTENT_LEN];
    time_t created_at;
    int upvotes;
    int downvotes;
} Post;

void CreatePost(
    Post *p,
    char *post_id,
    char *sub_id,
    char *author_id,
    char *title,
    char *content);

/* Utility */
void addUpvotePost(Post *p);
void addDownvotePost(Post *p);
void removeUpvotePost(Post *p);
void removeDownvotePost(Post *p);
void PrintPostDetail(Post p);

#endif
