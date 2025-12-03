#include "fitur_voting.h"

/* ----------------------------------------------------------
   VOTING POST
   ---------------------------------------------------------- */

int upvotePost(const char *user_id, const char *post_id)
{
    if (!isUserLoggedIn(user_id))
    {
        printf("Anda belum login! Silakan login terlebih dahulu untuk mengakses fitur ini.\n");
        return;
    }

    PostAddress post_node = SearchPostByID(posts, (char *)post_id);
    if (post_node == NULL)
    {
        printf("Post dengan ID %s tidak ditemukan!\n", post_id);
        return;
    }

    Post current_post = PL_INFO(post_node);
    if (isStringSame(current_post.author_id, user_id) == 0)
    {
        printf("Anda tidak dapat memberikan vote pada post Anda sendiri!\n");
        return;
    }

    VoteNode *existing_vote = findVote(*votes, user_id, POST, post_id);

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

            removeDownvotePost(&current_post);
            addUpvotePost(&current_post);

            addUserKarma(current_post.author_id, 2);

            printf("Vote Anda pada post [%s] berhasil diubah menjadi upvote.\n", post_id);
            return;
        }
    }
    else // Belum pernah vote
    {
        VoteNode *new_vote_node = newVote(user_id, POST, post_id, UPVOTE);

        if (new_vote_node == NULL)
        {
            printf("Gagal membuat vote baru.\n");
            return;
        }

        insertLastVote(votes, new_vote_node);

        addUpvotePost(&current_post);

        addUserKarma(current_post.author_id, 1);

        printf("Anda berhasil memberikan upvote pada post [%s].\n", post_id);
        return;
    }
}

int downvotePost(const char *user_id, const char *post_id)
{
    if (!isUserLoggedIn(user_id))
    {
        printf("Anda belum login! Silakan login terlebih dahulu untuk mengakses fitur ini.\n");
        return;
    }

    PostAddress post_node = SearchPostByID(posts, (char *)post_id);
    if (post_node == NULL)
    {
        printf("Post dengan ID %s tidak ditemukan!\n", post_id);
        return;
    }

    Post current_post = PL_INFO(post_node);
    if (isStringSame(current_post.author_id, user_id) == 0)
    {
        printf("Anda tidak dapat memberikan vote pada post Anda sendiri!\n");
        return;
    }

    VoteNode *existing_vote = findVote(*votes, user_id, POST, post_id);

    if (existing_vote != NULL)
    {
        if (existing_vote->vote_type == UPVOTE)
        {
            printf("Anda sudah memberikan downvote pada post [%s].\n", post_id);
            return;
        }
        else if (existing_vote->vote_type == UPVOTE)
        {
            updateVoteType(existing_vote, UPVOTE);

            removeUpvotePost(&current_post);
            addDownvotePost(&current_post);

            addUserKarma(user_id, -2);

            printf("Vote Anda pada post [%s] berhasil diubah menjadi downvote.\n", post_id);
            return;
        }
    }
    else // Belum pernah vote
    {
        VoteNode *new_vote_node = newVote(user_id, POST, post_id, UPVOTE);

        if (new_vote_node == NULL)
        {
            printf("Gagal membuat vote baru.\n");
            return;
        }

        insertLastVote(votes, new_vote_node);

        addDownvotePost(&current_post);

        addUsereKarma(user_id, -1);

        printf("Anda berhasil memberikan downvote pada post [%s].\n", post_id);
        return;
    }
}

int undoVotePost(const char *user_id, const char *post_id)
{
    if (!isUserLoggedIn(user_id))
    {
        printf("Anda belum login! Silakan login terlebih dahulu untuk mengakses fitur ini.\n");
        return;
    }

    PostAddress post_node = SearchPostByID(posts, (char *)post_id);
    if (post_node == NULL)
    {
        printf("Post dengan ID %s tidak ditemukan!\n", post_id);
        return;
    }

    if (isStringSame(PL_INFO(post_node).author_id, user_id) == 0)
    {
        printf("Anda tidak dapat memberikan vote pada post Anda sendiri!\n");
        return;
    }

    VoteNode *existing_vote = findVote(*votes, user_id, POST, post_id);
    VoteType vote_type = existing_vote->vote_type;

    deleteVoteByParameters(votes, user_id, POST, post_id);

    if (vote_type == UPVOTE)
    {
        addUserKarma(PL_INFO(post_node).author_id, -1);
    }
    else
    {
        addUserKarma(PL_INFO(post_node).author_id, 1);
    }

    printf("Vote Anda pada post [%s] berhasil dibatalkan.\n", post_id);
    return;
}

void handleUpvotePost()
{
    ADVWORD();

    if (EndWord)
    {
        printf("Format: UPVOTE_POST <POST_ID>\n");
        return;
    }

    char post_id[8];
    WordToString(currentWord, post_id);

    upvotePost(loginID, post_id);
}

void handleDownvotePost()
{
    ADVWORD();

    if (EndWord)
    {
        printf("Format: DOWNVOTE_POST <POST_ID>\n");
        return;
    }

    char post_id[8];
    WordToString(currentWord, post_id);

    upvotePost(loginID, post_id);
}

void handleUndoVotePost()
{
    ADVWORD();

    if (EndWord)
    {
        printf("Format: UPVOTE_POST <POST_ID>\n");
        return;
    }

    char post_id[8];
    WordToString(currentWord, post_id);

    undoVotePost(loginID, post_id);
}

/* ----------------------------------------------------------
   VOTING COMMENT
   ---------------------------------------------------------- */

/*
int upvoteComment(const char *user_id, const char *post_id, const char *comment_id)
{
    if (!isUserLoggedIn(user_id))
    {
        printf("Anda belum login! Silakan login terlebih dahulu untuk mengakses fitur ini.\n");
        return;
    }

    PostAddress post_node = SearchPostByID(posts, (char *)post_id);
    if (post_node == NULL)
    {
        printf("Post dengan ID %s tidak ditemukan!\n", post_id);
        return;
    }

    CommentAddress comment_node = findCommentByID(post_id, atoi(comment_id));
    if (comment == NULL)
    {
        printf("Komentar #%s tidak ditemukan pada post [%s]!\n", comment_id, post_id);
        return;
    }

    Comment current_comment = CL_INFO(comment_node);
    if (isStringSame(current_comment->author_id, user_id) == 0)
    {
        printf("Anda tidak dapat memberikan vote pada komentar Anda sendiri!\n");
        return;
    }

    VoteNode *existing_vote = findVote(*votes, user_id, COMMENT, comment_id);

    if (existing_vote != NULL)
    {
        if (existing_vote->vote_type == UPVOTE)
        {
            printf("Anda sudah memberikan upvote pada komendar #%s di post [%s].\n", comment_id, post_id);
            return;
        }
        else if (existing_vote->vote_type == DOWNVOTE)
        {
            updateVoteType(existing_vote, UPVOTE);

            removeDownvoteComment(&current_comment);
            addUpvoteComment(&current_comment);

            addUserKarma(current_comment.author_id, 2);

            printf("Vote Anda pada komentar #%s di post [%s] berhasil diubah menjadi upvote.\n", comment_id, post_id);
            return;
        }
    }
    else // Belum pernah vote
    {
        VoteNode *new_vote_node = newVote(user_id, POST, post_id, UPVOTE);

        if (new_vote_node == NULL)
        {
            printf("Gagal membuat vote baru.\n");
            return;
        }

        insertLastVote(votes, new_vote_node);

        addUpvoteComment(&current_comment);

        addUserarma(current_comment.author_id, 1);

        printf("Anda berhasil memberikan upvote pada post [%s].\n", post_id);
        return;
    }
}

int downvoteComment(const char *user_id, const char *post_id, const char *comment_id)
{
    if (!isUserLoggedIn(user_id))
    {
        printf("Anda belum login! Silakan login terlebih dahulu untuk mengakses fitur ini.\n");
        return;
    }

    PostAddress post_node = SearchPostByID(posts, (char *)post_id);
    if (post_node == NULL)
    {
        printf("Post dengan ID %s tidak ditemukan!\n", post_id);
        return;
    }

    CommentAddress comment_node = findCommentByID(post_id, atoi(comment_id));
    if (comment == NULL)
    {
        printf("Komentar #%s tidak ditemukan pada post [%s]!\n", comment_id, post_id);
        return;
    }

    Comment current_comment = CL_INFO(comment_node);
    if (isStringSame(current_comment->author_id, user_id) == 0)
    {
        printf("Anda tidak dapat memberikan vote pada komentar Anda sendiri!\n");
        return;
    }

    VoteNode *existing_vote = findVote(*votes, user_id, COMMENT, comment_id);

    if (existing_vote != NULL)
    {
        if (existing_vote->vote_type == UPVOTE)
        {
            printf("Anda sudah memberikan downvote pada komentar #%s di post [%s].\n", comment_id, post_id);
            return;
        }
        else if (existing_vote->vote_type == UPVOTE)
        {
            updateVoteType(existing_vote, UPVOTE);

            removeUpvoteComment(&current_comment);
            addDownvoteComment(&current_comment);

            addUserKarma(user_id, -2);

            printf("Vote Anda pada komentar #%s post [%s] berhasil diubah menjadi downvote.\n", comment_id, post_id);
            return;
        }
    }
    else // Belum pernah vote
    {
        VoteNode *new_vote_node = newVote(user_id, POST, post_id, UPVOTE);

        if (new_vote_node == NULL)
        {
            printf("Gagal membuat vote baru.\n");
            return;
        }

        insertLastVote(votes, new_vote_node);

        addDownvoteComment(&current_comment);

        addUserKarma(-1);

        printf("Anda berhasil memberikan downvote pada komendar #%s di post [%s].\n", comment_id, post_id);
        return;
    }
}

int undoVoteComment(const char *user_id, const char *post_id, const char *comment_id)
{
    if (!isUserLoggedIn(user_id))
    {
        printf("Anda belum login! Silakan login terlebih dahulu untuk mengakses fitur ini.\n");
        return;
    }

    PostAddress post_node = SearchPostByID(posts, (char *)post_id);
    if (post_node == NULL)
    {
        printf("Post dengan ID %s tidak ditemukan!\n", post_id);
        return;
    }

    CommentAddress comment_node = findCommentByID(post_id, atoi(comment_id));
    if (comment == NULL)
    {
        printf("Komentar #%s tidak ditemukan pada post [%s]!\n", comment_id, post_id);
        return;
    }

    if (isStringSame(comment->author_id, user_id) == 0)
    {
        printf("Anda tidak dapat memberikan vote pada komentar Anda sendiri!\n");
        return;
    }

    VoteNode *existing_vote = findVote(*votes, user_id, COMMENT, comment_id);
    VoteType vote_type = existing_vote->vote_type;

    deleteVoteByParameters(votes, user_id, POST, post_id);

    if (VoteType == UPVOTE)
    {
        addUserKarma(CL_INFO(comment_node).author_id, -1);
    }
    else
    {
        addUserKarma(CL_INFO(comment_node).author_id, 1);
    }
    printf("Vote Anda pada komentar #%s di post [%s] berhasil dibatalkan.\n", comment_id, post_id);
    return;
}

void handleUpvoteComment()
{
    ADVWORD();
    if (EndWord)
    {
        printf("Format: UPVOTE_COMMENT <POST_ID> <COMMENT_ID>\n");
        return;
    }

    char post_id[8];
    WordToString(currentWord, post_id);

    ADVWORD();
    if (EndWord)
    {
        printf("Format: UPVOTE_COMMENT <POST_ID> <COMMENT_ID>\n");
        return;
    }

    char comment_id[8];
    WordToString(currentWord, comment_id);

    upvoteComment(loginID, post_id, comment_id);
}

void handleDownvoteComment()
{
    ADVWORD();
    if (EndWord)
    {
        printf("Format: UPVOTE_COMMENT <POST_ID> <COMMENT_ID>\n");
        return;
    }

    char post_id[8];
    WordToString(currentWord, post_id);

    ADVWORD();
    if (EndWord)
    {
        printf("Format: DOWNVOTE_COMMENT <POST_ID> <COMMENT_ID>\n");
        return;
    }

    char comment_id[8];
    WordToString(currentWord, comment_id);

    downvoteComment(loginID, post_id, comment_id);
}

void handleUndoVoteComment()
{
    ADVWORD();
    if (EndWord)
    {
        printf("Format: UNDO_VOTE_COMMENT <POST_ID> <COMMENT_ID>\n");
        return;
    }

    char post_id[8];
    WordToString(currentWord, post_id);

    ADVWORD();
    if (EndWord)
    {
        printf("Format: UPVOTE_COMMENT <POST_ID> <COMMENT_ID>\n");
        return;
    }

    char comment_id[8];
    WordToString(currentWord, comment_id);

    undoVoteComment(loginID, post_id, comment_id);
}
    */