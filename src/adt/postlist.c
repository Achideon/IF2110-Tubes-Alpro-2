#include "postlist.h"

void CreatePostList(PostAddress *L) {
    *L = NULL;
}

PostAddress NewPostNode(Post val) {
    PostAddress P = (PostAddress) malloc(sizeof(PostNode));
    if (P != NULL) {
        INFO(P) = val;
        NEXT(P) = NULL;
    }
    return P;
}

boolean IsPostListEmpty(PostAddress L) {
    return (L == NULL);
}

PostAddress InsertLastPost(PostAddress *L, Post val) {
    PostAddress P = NewPostNode(val);
    if (P != NULL) {
        if (IsPostListEmpty(*L)) {
            *L = P;
        } else {
            PostAddress curr = *L;
            while (NEXT(curr) != NULL) {
                curr = NEXT(curr);
            }
            NEXT(curr) = P;
        }
    }
    return P;
}

PostAddress SearchPostByID(PostAddress L, char *post_id) {
    PostAddress curr = L;
    while (curr != NULL) {
        if (strcmp(curr->info.id, post_id) == 0) {
            return curr;
        }
        curr = NEXT(curr);
    }
    return NULL;
}

boolean DeletePostByID(PostAddress *L, char *post_id) {
    if (IsPostListEmpty(*L)) return false;

    PostAddress curr = *L;
    PostAddress prev = NULL;

    /* kasus delete first */
    if (strcmp(curr->info.id, post_id) == 0) {
        *L = NEXT(curr);
        free(curr);
        return true;
    }
    
    while (curr != NULL && strcmp(curr->info.id, post_id) != 0) {
        prev = curr;
        curr = NEXT(curr);
    }

    if (curr == NULL) return false; 
    NEXT(prev) = NEXT(curr);
    free(curr);
    return true;
}

