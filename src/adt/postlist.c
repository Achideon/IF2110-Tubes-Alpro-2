#include "postlist.h"
#include "../utils/string.h"

void CreatePostList(PostAddress *L) {
    *L = NULL;
}

PostAddress NewPostNode(Post val) {
    PostAddress P = (PostAddress) malloc(sizeof(PostNode));
    if (P != NULL) {
        PL_INFO(P) = val;
        PL_NEXT(P) = NULL;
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
            while (PL_NEXT(curr) != NULL) {
                curr = PL_NEXT(curr);
            }
            PL_NEXT(curr) = P;
        }
    }
    return P;
}

PostAddress SearchPostByID(PostAddress L, char *post_id) {
    PostAddress curr = L;
    while (curr != NULL) {
        if (isStringSame(curr->info.id, post_id) == 0) {
            return curr;
        }
        curr = PL_NEXT(curr);
    }
    return NULL;
}

boolean DeletePostByID(PostAddress *L, char *post_id) {
    if (IsPostListEmpty(*L)) return false;

    PostAddress curr = *L;
    PostAddress prev = NULL;

    /* kasus delete first */
    if (isStringSame(curr->info.id, post_id) == 0) {
        *L = PL_NEXT(curr);
        free(curr);
        return true;
    }
    
    while (curr != NULL && isStringSame(curr->info.id, post_id) != 0) {
        prev = curr;
        curr = PL_NEXT(curr);
    }

    if (curr == NULL) return false; 
    PL_NEXT(prev) = PL_NEXT(curr);
    free(curr);
    return true;
}

