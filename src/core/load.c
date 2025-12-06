#define _XOPEN_SOURCE

#include <stdio.h>
#include <string.h> 
#include <time.h> 
#include <sys/stat.h>
#include "load.h"
#include "../main.h"
#include "../adt/mesinkata.h"
#include "../adt/user.h"
#include "../adt/postlist.h"
#include "../adt/post.h"
#include "../adt/subgrodditList.h"
#include "../adt/voting.h"
#include "../utils/string.h"
#include "../utils/helper.h"
#include "../adt/social.h"
#include "../adt/comment.h"

int loadData(){
    if (isUserLoggedIn()){
        printf("Gagal melakukan load data. Silakan logout terlebih dahulu.\n");
        return 0;
    }
    printf("Masukkan nama folder penyimpanan: ");
    STARTWORD();

    char file_name[NMax];
    char dir_path[NMax];
    char user_path[NMax * 2];
    char post_path[NMax * 2];
    char sub_path[NMax * 2];
    char vote_path[NMax * 2];
    char social_path[NMax * 2];
    char comment_path[NMax * 2];

    WordToString(currentWord, file_name);
    // snprintf(dir_path, NMax+6, "../data/%s", file_name); // buat debugging
    snprintf(dir_path, NMax+6, "data/%s", file_name); // buat run di root

    if (!isDirectoryExist(dir_path)) {
        printf("\n");
        printf("Folder '%s' tidak ditemukan atau bukan direktori yang valid!\n", dir_path);
        printf("Proses loading dibatalkan.\n");
        return 0; 
    }

    if (users != NULL || posts != NULL || subgroddits != NULL || votes != NULL || socialList != NULL) {
        ListUser *tempUser = users;
        while (tempUser != NULL) {
            ListUser *nextUser = UL_NEXT(tempUser);
            free(tempUser);
            tempUser = nextUser;
        }
        users = NULL;

        PostAddress tempPost = posts;
        while (tempPost != NULL) {
            PostAddress nextPost = PL_NEXT(tempPost);
            DeallocateNode(tempPost->info.comments);
            free(tempPost);
            tempPost = nextPost;
        }
        posts = NULL;

        SubGrodditList *tempSubgroddit = subgroddits;
        while (tempSubgroddit != NULL) {
            SubGrodditAddress nextSubgroddit = SL_NEXT(tempSubgroddit->head);
            while (nextSubgroddit != NULL) {
                SubGrodditAddress toFree = nextSubgroddit->next;
                free(nextSubgroddit);
                nextSubgroddit = toFree;
            }
            free(tempSubgroddit);
            tempSubgroddit = NULL; 
        }
        subgroddits = NULL;

        VoteList *tempVotes = votes;
        while (tempVotes != NULL) {
            AddressVote nextVote = tempVotes->head;
            while (nextVote != NULL)
            {
                AddressVote toFree = nextVote->next;
                free(nextVote->info);
                free(nextVote);
                nextVote = toFree;
            }
            
            free(tempVotes);    
            tempVotes = NULL; 
        }
        votes = NULL;

        SocialList tempSocial = socialList;
        while (tempSocial != NULL) {
            SocialList nextSocial = tempSocial->next;
            free(tempSocial);
            tempSocial = nextSocial;
        }
        socialList = NULL;
    }

    sprintf(user_path, "./%s/user.csv", dir_path);
    sprintf(post_path, "./%s/post.csv", dir_path);
    sprintf(sub_path, "./%s/subgroddit.csv", dir_path);
    sprintf(vote_path, "./%s/voting.csv", dir_path);
    sprintf(social_path, "./%s/social.csv", dir_path);
    sprintf(comment_path, "./%s/comment.csv", dir_path);
    
    loadUser(user_path);
    loadPost(post_path);
    loadSubgroddit(sub_path);
    loadVoting(vote_path);
    loadSocial(social_path);
    loadComment(comment_path); 
    printf("Proses loading berhasil!\n");
    return 1;
}

void loadUser(char* full_path){
    boolean valid_karma;
    User newUser;
    
    char timestampStr[NMax * 2]; 
    struct tm tm_info;

    STARTWORDFILE(full_path);
    

    for (int i = 0; i < 5; i++) {
        if (!EndWordFile) {
            ADVWORDFILE(); 
        }
    }

   
    while (!EndWordFile) {
        WordToString(currentWord, newUser.userID);
        ADVWORDFILE();

        WordToString(currentWord, newUser.username);
        ADVWORDFILE();

        WordToString(currentWord, newUser.password);
        ADVWORDFILE();

        newUser.karma = WordToInt(currentWord, &valid_karma);
        ADVWORDFILE(); 

        tm_info.tm_sec = 0;
        tm_info.tm_min = 0;
        tm_info.tm_hour = 0;
        tm_info.tm_mday = 0;
        tm_info.tm_mon = 0;
        tm_info.tm_year = 0;
        tm_info.tm_wday = 0;
        tm_info.tm_yday = 0;
        tm_info.tm_isdst = 0;

        WordToString(currentWord, timestampStr);
        if (strptime(timestampStr, "%Y-%m-%d %H:%M:%S", &tm_info) == NULL) {
            newUser.created_at = (time_t)0;
        } else {
            newUser.created_at = mktime(&tm_info);
        }

        ADVWORDFILE();
        insertLastUser(&users, newUser); 
    }

    // printUserList(users); //debugging
}

void loadPost(char* full_path){
    boolean valid_int;
    Post newPost; 

    char timestampStr[NMax * 2]; 
    struct tm tm_info;
    char id[8];               // "POST001"
    char sub_id[8];           // "SUB001"
    char author_id[8];        // "USER001"
    char title[MAX_TITLE_LEN];
    char content[MAX_CONTENT_LEN];
    time_t created_at;
    int upvotes;
    int downvotes;
    
    STARTWORDFILE(full_path);
    
    if (EndWordFile) {
        printf("Peringatan: File post.csv (%s) tidak dapat dibaca atau kosong. Skip loading post.\n", full_path);
        return;
    }

    for (int i = 0; i < 8; i++) {
        if (!EndWordFile) {
            ADVWORDFILE(); 
        }
    }

    int postCount = 0;
    while (!EndWordFile) {

        WordToString(currentWord, newPost.id);
        ADVWORDFILE();
        
        WordToString(currentWord, newPost.sub_id);
        ADVWORDFILE();
        
        WordToString(currentWord, newPost.author_id);
        ADVWORDFILE();
        
        WordToString(currentWord, newPost.title);
        ADVWORDFILE();
        
        WordToString(currentWord, newPost.content);
        ADVWORDFILE();
        
        WordToString(currentWord, timestampStr);

        newPost.comments = NULL; // benerin ini nanti pake load comment

        tm_info.tm_sec = 0;
        tm_info.tm_min = 0;
        tm_info.tm_hour = 0;
        tm_info.tm_mday = 0;
        tm_info.tm_mon = 0;
        tm_info.tm_year = 0;
        tm_info.tm_wday = 0;
        tm_info.tm_yday = 0;
        tm_info.tm_isdst = 0;

        if (strptime(timestampStr, "%Y-%m-%d %H:%M:%S", &tm_info) == NULL) {
            created_at = 0;
        } else {
            created_at = mktime(&tm_info);
        }
        newPost.created_at = created_at;
        ADVWORDFILE(); 
                
        newPost.upvotes = WordToInt(currentWord, &valid_int);
        ADVWORDFILE(); 
        
        newPost.downvotes = WordToInt(currentWord, &valid_int);
        ADVWORDFILE();
        InsertLastPost((PostAddress *)&posts, newPost); 
        postCount++;
    }

    // printf("DEBUG: Berhasil memuat %d post dari %s\n", postCount, full_path);

    // for (int i = 0; i < postCount; i++)
    // {
    //     PrintPostDetail(posts->info);
    //     posts = posts->next;
    // }
    
}

void loadSubgroddit(char* full_path){
    SubGroddit newSubgroddit; 
    
    if (subgroddits == NULL) {
        subgroddits = (SubGrodditList *) malloc(sizeof(SubGrodditList));
        if (subgroddits == NULL) {
            printf("Error: Gagal alokasi memori untuk SubGrodditList.\n");
            return;
        }
        createSubGrodditList(subgroddits); 
    }
    
    char id[MAX_SUBGRODDIT_ID_LEN]; 
    char name[MAX_SUBGRODDIT_NAME_LEN];
    
    STARTWORDFILE(full_path);
    
    if (EndWordFile) {
        printf("Peringatan: File subgroddit.csv (%s) tidak dapat dibaca atau kosong. Skip loading subgroddit.\n", full_path);
        return;
    }

    for (int i = 0; i < 2; i++) { 
        if (!EndWordFile) {
            ADVWORDFILE(); 
        }
    }

    int subCount = 0;
    while (!EndWordFile) {
        WordToString(currentWord, id);
        ADVWORDFILE();

        WordToString(currentWord, name);
        ADVWORDFILE();

        CreateSubGroddit(&newSubgroddit, id, name); 

        if (InsertLastSubGroddit(&(subgroddits->head), newSubgroddit) != NULL) {
            subgroddits->length++;
            subCount++;
        }
    }

    // printf("DEBUG: Berhasil memuat %d subgroddit dari %s\n", subgroddits->length, full_path);
    
    // SubGrodditAddress p = subgroddits->head;
    // for (int i = 0; i < subCount; i++)
    // {
    //     if (p != NULL) {
    //         printf("ID      : %s\n", SL_INFO(p).id);
    //         printf("Nama    : %s\n\n", SL_INFO(p).name);
    //         p = SL_NEXT(p);
    //     }
    // } 
}

void loadVoting(char* full_path){
    if (votes == NULL)
    {
        votes = (VoteList *)malloc(sizeof(VoteList));
        if (votes == NULL)
        {
            printf("Error: Gagal alokasi memori untuk VoteList.\n");
            return;
        }
        createVoteList(votes);
    }

    char user_id[8];
    char target_type_str[10]; 
    char target_id[8];
    char vote_type_str[10];

    STARTWORDFILE(full_path);

    if (EndWordFile)
    {
        printf("Peringatan: File voting tidak dapat dibaca atau kosong. Skip loading voting.\n");
        return;
    }

    for (int i = 0; i < 4; i++)
    {
        if (!EndWordFile)
        {
            ADVWORDFILE();
        }
    }

    int voteCount = 0;
    while (!EndWordFile)
    {
        WordToString(currentWord, user_id);
        ADVWORDFILE();

        WordToString(currentWord, target_type_str);
        ADVWORDFILE();

        WordToString(currentWord, target_id);
        ADVWORDFILE();

        WordToString(currentWord, vote_type_str);
        ADVWORDFILE(); 

        TargetType ttype;
        if (isStringSame(target_type_str, "POST"))
        {
            ttype = POST;
        }
        else if (isStringSame(target_type_str, "COMMENT"))
        {
            ttype = COMMENT;
        }
        else
        {
            printf("Peringatan: TargetType tidak valid (%s). Menggunakan default POST.\n", target_type_str);
            ttype = POST; 
        }

        VoteType vtype;
        if (isStringSame(vote_type_str, "UPVOTE"))
        {
            vtype = UPVOTE;
        }
        else if (isStringSame(vote_type_str, "DOWNVOTE"))
        {
            vtype = DOWNVOTE;
        }
        else
        {
            printf("Peringatan: VoteType tidak valid (%s). Menggunakan default UPVOTE.\n", vote_type_str);
            vtype = UPVOTE;
        }

        VoteNode *newV = newVote(user_id, ttype, target_id, vtype);

        if (newV != NULL)
        {
            insertLastVote(votes, newV); 
            voteCount++;
        }
        else
        {
            printf("Error: Gagal membuat VoteNode baru (alokasi memori).\n");
        }
    }
    // printf("endwordfile : %d\n", EndWordFile);
    // // printf("DEBUG: Berhasil memuat %d vote dari %s.\n", voteCount, full_path);
    
    
    // if (votes == NULL || isVoteListEmpty(*votes)) {
    //     // printf("DEBUG_VOTE_PRINT: VoteList kosong atau gagal dimuat.\n");
    //     return;
    // }
    
    // AddressVote temp = votes->head; 
    // int print_idx = 1;
    
    // printf("\n--- DEBUG: Hasil Pemuatan Voting ---\n");
    // while (temp != NULL)
    // {
    //     VoteNode *v = temp->info;

    //     const char *target_type_str_dbg = (v->target_type == POST) ? "POST" : "COMMENT";
    //     const char *vote_type_str_dbg = (v->vote_type == UPVOTE) ? "UPVOTE" : "DOWNVOTE";
        
    //     printf("Record [%d]   :\n", print_idx);
    //     printf("User ID       : %s\n", v->user_id);
    //     printf("Target Type   : %s\n", target_type_str_dbg);
    //     printf("Target ID     : %s\n", v->target_id);
    //     printf("Vote Type     : %s\n", vote_type_str_dbg); 
        
    //     temp = temp->next; 
    //     print_idx++;
    // }
    // printf("--- Akhir Hasil Pemuatan Voting ---\n");
    // END DEBUGGING SECTION
}

void loadSocial(char* full_path){
    char user_id[8];
    char following_id[8];
    int socialCount = 0;
    STARTWORDFILE(full_path);

    if (EndWordFile)
    {
        printf("Peringatan: File social tidak dapat dibaca atau kosong. Skip loading social.\n");
        return;
    }

    for (int i = 0; i < 2; i++)
    {
        if (!EndWordFile)
        {
            ADVWORDFILE();
        }
    }

    while (!EndWordFile)
    {
        WordToString(currentWord, user_id);
        ADVWORDFILE();

        WordToString(currentWord, following_id);
        ADVWORDFILE();

        Social *s = searchSocialByUserID(socialList, user_id);
        if(s == NULL){
            insertLastSocialUser(&socialList, user_id);
            s = searchSocialByUserID(socialList, user_id);
        }
        Social *t = searchSocialByUserID(socialList, following_id);
        if(t == NULL){
            insertLastSocialUser(&socialList, following_id);
            t = searchSocialByUserID(socialList, following_id);
        }

        if (s != NULL && t != NULL)
        {
            addFollower(t, user_id);
            addFollowing(s, following_id);
        }
        else
        {
            printf("Peringatan: Relasi sosial tidak valid (%s -> %s).\n", user_id, following_id);
        }
        socialCount++;
    }

    // printf("DEBUG: Berhasil memuat %d social dari %s.\n", socialCount, full_path);

    // SocialAddress temp = socialList;
    // while (temp != NULL)
    // {
    //     printSocialDetail(temp->info);
    //     temp = temp->next;
    // }
}

void loadComment(char* full_path){
    char comment_id_str[8];
    int comment_id;
    char post_id[8];
    int parent_id;
    Word author_id;
    Word content;
    Word timestamp;
    int upvotes;
    int downvotes;

    STARTWORDFILE(full_path);

    if (EndWordFile) {
        printf("Peringatan: File comment.csv (%s) tidak dapat dibaca atau kosong. Skip loading comment.\n", full_path);
        return;
    }

    for (int i = 0; i < 7; i++) {
        if (!EndWordFile) {
            ADVWORDFILE(); 
        }
    }

    while (!EndWordFile)
    {
        boolean rowValid = true;
        boolean validNumber = true;
        // char debug[100];
        comment_id = WordToInt(currentWord, &validNumber);
        if (!validNumber) rowValid = false;
        ADVWORDFILE();
        
        validNumber = true;
        WordToString(currentWord, post_id);
        ADVWORDFILE();

        author_id = currentWord;
        ADVWORDFILE();

        validNumber = true;
        parent_id = WordToInt(currentWord, &validNumber);
        if (!validNumber) rowValid = false;
        ADVWORDFILE();
        
        content = currentWord;
        ADVWORDFILE();

        // WordToString(currentWord, debug);
        // printf("DEBUG: currentWord = %s\n", debug);

        validNumber = true;
        upvotes = WordToInt(currentWord, &validNumber);
        if (!validNumber) rowValid = false;
        ADVWORDFILE();

        validNumber = true;
        downvotes = WordToInt(currentWord, &validNumber);
        if (!validNumber) rowValid = false;
        ADVWORDFILE();

        if (!rowValid) {
            printf("Peringatan: Data komentar tidak valid, baris dilewati.\n");
            continue;
        }

        PostAddress postAddr = SearchPostByID(posts, post_id);

        if (postAddr != NULL) {
            AddressComment newComment = CreateComment(comment_id, author_id, content, content);
            if (newComment == NULL) {
                printf("Peringatan: Gagal membuat komentar ID %d.\n", comment_id);
                continue;
            }
            nextCommentID++;
            newComment->upvotes = upvotes;
            newComment->downvotes = downvotes;
            InsertComment(&postAddr->info.comments,parent_id, newComment);
        } else {
            printf("Peringatan: Post dengan ID %s tidak ditemukan untuk komentar ID %d.\n", post_id, comment_id);
        }
    }
    
}
// int main(){
//     loadData();
//     return 0;
// }