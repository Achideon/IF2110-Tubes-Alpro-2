#include "fitur_voting.h"
#include "../core/post.h"

VoteNode *validatePostVote(
    Post **out_post,
    char *post_id)
{

    ADVWORD();
    copyString(post_id, currentWordToString());

    int len = stringLength(post_id);
    if (len > 0 && post_id[len - 1] == ';')
        post_id[len - 1] = '\0';

    if (loginID[0] == '\0')
    {
        printf("Anda belum login! Silakan login untuk mengakses fitur ini.\n");
        return NULL;
    }

    if (post_id[0] == '\0')
    {
        printf("Harap masukkan Post ID.\n");
        return NULL;
    }

    PostAddress post_node = SearchPostByID(posts, post_id);
    if (post_node == NULL)
    {
        printf("Post dengan ID %s tidak ditemukan!\n", post_id);
        return NULL;
    }

    Post *p = &PL_INFO(post_node);

    if (isStringSame(p->author_id, loginID))
    {
        printf("Anda tidak dapat memberikan vote pada post Anda sendiri!\n");
        return NULL;
    }

    VoteNode *existing = findVote(*votes, loginID, POST, post_id);

    *out_post = p;

    return existing;
}

/* ----------------------------------------------------------
   VOTING POST
   ---------------------------------------------------------- */

void upvotePost()
{
    char post_id[20];
    Post *current_post;

    VoteNode *existing_vote = validatePostVote(&current_post, post_id);
    if (existing_vote == NULL && current_post == NULL)
        return;

    if (existing_vote != NULL)
    {
        if (existing_vote->vote_type == UPVOTE)
        {
            printf("Anda sudah memberikan upvote pada post [%s].\n", post_id);
            return;
        }
        else if (existing_vote->vote_type == DOWNVOTE)
        {
            updateVoteType(existing_vote, UPVOTE);

            removeDownvotePost(current_post);
            addUpvotePost(current_post);

            addUserKarma(current_post->author_id, 2);

            printf("Vote Anda pada post [%s] berhasil diubah menjadi upvote.\n", post_id);
            return;
        }
    }
    else
    {
        VoteNode *new_vote_node = newVote(loginID, POST, post_id, UPVOTE);

        if (new_vote_node == NULL)
        {
            printf("Gagal membuat vote baru.\n");
            return;
        }

        insertLastVote(votes, new_vote_node);

        addUpvotePost(current_post);

        addUserKarma(current_post->author_id, 1);

        printf("Anda berhasil memberikan upvote pada post [%s].\n", post_id);
        return;
    }
}

void downvotePost()
{
    char post_id[20];
    Post *current_post;

    VoteNode *existing_vote = validatePostVote(&current_post, post_id);
    if (existing_vote == NULL && current_post == NULL)
        return;

    if (existing_vote != NULL)
    {
        if (existing_vote->vote_type == DOWNVOTE)
        {
            printf("Anda sudah memberikan downvote pada post [%s].\n", post_id);
            return;
        }
        else if (existing_vote->vote_type == UPVOTE)
        {
            updateVoteType(existing_vote, DOWNVOTE);

            removeUpvotePost(current_post);
            addDownvotePost(current_post);

            addUserKarma(loginID, -2);

            printf("Vote Anda pada post [%s] berhasil diubah menjadi downvote.\n", post_id);
            return;
        }
    }
    else
    {
        VoteNode *new_vote_node = newVote(loginID, POST, post_id, UPVOTE);

        if (new_vote_node == NULL)
        {
            printf("Gagal membuat vote baru.\n");
            return;
        }

        insertLastVote(votes, new_vote_node);

        addDownvotePost(current_post);

        addUserKarma(loginID, -1);

        printf("Anda berhasil memberikan downvote pada post [%s].\n", post_id);
        return;
    }
}

void undoVotePost()
{
    char post_id[20];
    Post *current_post;

    VoteNode *existing_vote = validatePostVote(&current_post, post_id);
    if (existing_vote == NULL && current_post == NULL)
        return;

    if (existing_vote == NULL)
    {
        printf("Anda belum memberikan vote pada post [%s]\n", post_id);
        return;
    }

    VoteType vote_type = existing_vote->vote_type;

    deleteVoteByParameters(votes, loginID, POST, post_id);

    if (vote_type == UPVOTE)
    {
        addUserKarma(current_post->author_id, -1);
        removeUpvotePost(current_post);
    }
    else
    {
        addUserKarma(current_post->author_id, 1);
        removeDownvotePost(current_post);
    }

    printf("Vote Anda pada post [%s] berhasil dibatalkan.\n", post_id);
    return;
}

/* ----------------------------------------------------------
   VOTING COMMENT
   ---------------------------------------------------------- */

VoteNode *validateCommentVote(
    Post **out_post,
    AddressComment *out_comment,
    char *post_id,
    char *comment_id)
{
    ADVWORD();
    copyString(post_id, currentWordToString());
    int len = stringLength(post_id);
    if (len > 0 && post_id[len - 1] == ';')
        post_id[len - 1] = '\0';

    ADVWORD();
    copyString(comment_id, currentWordToString());
    int len2 = stringLength(comment_id);
    if (len2 > 0 && comment_id[len2 - 1] == ';')
        comment_id[len2 - 1] = '\0';

    if (loginID[0] == '\0')
    {
        printf("Anda belum login! Silakan login untuk mengakses fitur ini.\n");
        return NULL;
    }

    PostAddress post_node = SearchPostByID(posts, post_id);
    if (post_node == NULL)
    {
        printf("Post dengan ID %s tidak ditemukan!\n", post_id);
        return NULL;
    }

    Post *p = &PL_INFO(post_node);

    int cid = atoi(comment_id);
    AddressComment comment_node = SearchComment(p->comments, cid);

    if (comment_node == NULL)
    {
        printf("Komentar #%s tidak ditemukan pada post [%s]!\n",
               comment_id, post_id);
        return NULL;
    }

    char authorID[20];
    WordToString(comment_node->author, authorID);

    if (isStringSame(authorID, loginID))
    {
        printf("Anda tidak dapat memberikan vote pada komentar Anda sendiri!\n");
        return NULL;
    }

    VoteNode *existing = findVote(*votes, loginID, COMMENT, comment_id);

    *out_post = p;
    *out_comment = comment_node;

    return existing;
}

void upvoteComment()
{
    char post_id[20];
    char comment_id[20];
    Post *current_post;
    AddressComment current_comment;

    VoteNode *existing_vote =
        validateCommentVote(&current_post, &current_comment, post_id, comment_id);

    if (existing_vote == NULL && current_comment == NULL)
        return;

    if (existing_vote != NULL)
    {
        if (existing_vote->vote_type == UPVOTE)
        {
            printf("Anda sudah memberikan upvote pada komentar #%s di post [%s].\n",
                   comment_id, post_id);
            return;
        }
        else if (existing_vote->vote_type == DOWNVOTE)
        {
            updateVoteType(existing_vote, UPVOTE);

            removeDownvoteComment(current_comment);
            addUpvoteComment(current_comment);

            char authorID[20];
            WordToString(current_comment->author, authorID);
            addUserKarma(authorID, 2);

            printf("Vote Anda pada komentar #%s di post [%s] berhasil diubah menjadi upvote.\n", comment_id, post_id);
            return;
        }
    }
    else
    {
        VoteNode *new_vote = newVote(loginID, COMMENT, comment_id, UPVOTE);
        insertLastVote(votes, new_vote);

        addUpvoteComment(current_comment);

        char authorID[20];
        WordToString(current_comment->author, authorID);
        addUserKarma(authorID, 1);

        printf("Anda berhasil memberikan upvote pada komentar #%s di post [%s].\n", comment_id, post_id);
    }
}

void downvoteComment()
{
    char post_id[20];
    char comment_id[20];
    Post *current_post;
    AddressComment current_comment;

    VoteNode *existing_vote =
        validateCommentVote(&current_post, &current_comment, post_id, comment_id);

    if (existing_vote == NULL && current_comment == NULL)
        return;

    if (existing_vote != NULL)
    {
        if (existing_vote->vote_type == DOWNVOTE)
        {
            printf("Anda sudah memberikan downvote pada komentar #%s di post [%s].\n", comment_id, post_id);
            return;
        }
        else if (existing_vote->vote_type == UPVOTE)
        {
            updateVoteType(existing_vote, DOWNVOTE);

            removeUpvoteComment(current_comment);
            addDownvoteComment(current_comment);

            char authorID[20];
            WordToString(current_comment->author, authorID);
            addUserKarma(authorID, -2);

            printf("Anda berhasil memberikan downvote pada komentar #%s di post [%s].\n", comment_id, post_id);
            return;
        }
    }
    else
    {
        VoteNode *new_vote = newVote(loginID, COMMENT, comment_id, UPVOTE);
        insertLastVote(votes, new_vote);

        addDownvoteComment(current_comment);

        char authorID[20];
        WordToString(current_comment->author, authorID);
        addUserKarma(authorID, -1);

        printf("Vote Anda pada komentar #%s di post [%s] berhasil diubah menjadi upvote.\n", comment_id, post_id);
    }
}

void undoVoteComment()
{
    char post_id[20];
    char comment_id[20];
    Post *current_post;
    AddressComment current_comment;

    VoteNode *existing_vote =
        validateCommentVote(&current_post, &current_comment, post_id, comment_id);

    if (existing_vote == NULL && current_comment == NULL)
        return;

    if (existing_vote == NULL)
    {
        printf("Anda belum memberikan vote pada komentar #%s di post [%s].\n", comment_id, post_id);
    }

    VoteType vote_type = existing_vote->vote_type;

    deleteVoteByParameters(votes, loginID, COMMENT, comment_id);

    if (vote_type == UPVOTE)
    {
        addUserKarma(current_post->author_id, -1);
        removeUpvoteComment(current_comment);
    }
    else
    {
        addUserKarma(current_post->author_id, 1);
        removeDownvoteComment(current_comment);
    }

    printf("Vote Anda pada komentar #%s di post [%s] berhasil dibatalkan.\n", comment_id, post_id);
    return;
}
