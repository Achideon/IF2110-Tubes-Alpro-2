#include "post.h"
#include "../utils/string.h"
#include "user.h"
#include "comment.h"

void CreatePost(
    Post *p,
    char *post_id,
    char *sub_id,
    char *author_id,
    char *title,
    char *content)
{
    copyString(p->id, post_id);
    copyString(p->sub_id, sub_id);
    copyString(p->author_id, author_id);
    copyString(p->title, title);
    copyString(p->content, content);

    p->created_at = time(NULL);
    p->upvotes = 0;
    p->downvotes = 0;
    p->comments = NULL;
}

void addUpvotePost(Post *p)
{
    p->upvotes++;
}

void addDownvotePost(Post *p)
{
    p->downvotes++;
}

void removeUpvotePost(Post *p)
{
    p->upvotes--;
}

void removeDownvotePost(Post *p)
{
    p->downvotes--;
}

int getPostIDNumber(char *post_id){
    return (post_id[1] - 48) * 100 + (post_id[2] - 48) * 10 + (post_id[3] - 48);
}

void PrintPostDetail(Post p, ListUser *L) {
    printf("Post ID : %s\n", p.id);
    printf("Sub     : %s\n", p.sub_id);
    printf("Author  : %s\n", p.author_id);
    printf("Tanggal : %s", ctime(&p.created_at));
    printf("Judul : %s\n", p.title);
    printf("Isi   : %s\n", p.content);
    printf("Upvote: %d | Downvote: %d\n\n", p.upvotes, p.downvotes);
    printf("Komentar:\n");
    PrintCommentTree(p.comments, 0, L);
    printf("═══════════════════════════════════════\n");
}
