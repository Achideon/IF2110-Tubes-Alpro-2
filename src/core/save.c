#include <stdio.h>
#include <time.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <string.h>
#include "save.h"
#include "../utils/helper.h"
#include "../adt/mesinkata.h"
#include "../main.h"
#include "../adt/comment.h"
#include "../adt/post.h" 

extern PostAddress posts; 

void saveUser(char* dir_path){
    if (users == NULL) return;
    char full_path[NMax * 2];
    snprintf(full_path, sizeof(full_path), "./data/%s/user.csv", dir_path);
    FILE *f = fopen(full_path, "w");
    if (!f) {
        printf("Gagal membuka file %s untuk menulis.\n", full_path);
        return;
    }
    fprintf(f, "user_id,username,password,karma,created_at\n");
    UserAddress p = users;
    char time_buffer[25];
    struct tm *tm_info;
    while (p != NULL) {
        tm_info = localtime(&UL_INFO(p).created_at);
        if (tm_info != NULL)
            strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", tm_info);
        else
            snprintf(time_buffer, sizeof(time_buffer), "1970-01-01 00:00:00");

        fprintf(f, "%s,%s,%s,%d,%s\n",
                UL_INFO(p).userID,
                UL_INFO(p).username,
                UL_INFO(p).password,
                UL_INFO(p).karma,
                time_buffer);
        p = UL_NEXT(p);
    }
    fclose(f);
}

void savePost(char* dir_path){
    if (posts == NULL) return;
    char full_path[NMax * 2];
    snprintf(full_path, sizeof(full_path), "./data/%s/post.csv", dir_path);
    FILE *f = fopen(full_path, "w");
    if (!f) {
        printf("Gagal membuka file %s untuk menulis.\n", full_path);
        return;
    }
    fprintf(f, "post_id,subgroddit_id,author_id,title,content,created_at,upvotes,downvotes\n");
    PostAddress p = posts;
    char timeBuffer[25];
    struct tm *tmInfo;
    while (p != NULL) {
        tmInfo = localtime(&PL_INFO(p).created_at);
        if (tmInfo != NULL)
            strftime(timeBuffer, sizeof(timeBuffer), "%Y-%m-%d %H:%M:%S", tmInfo);
        else    
            snprintf(timeBuffer, sizeof(timeBuffer), "1970-01-01 00:00:00");
        
        fprintf(f, "%s,%s,%s,%s,%s,%s,%d,%d\n",
                PL_INFO(p).id,
                PL_INFO(p).sub_id,
                PL_INFO(p).author_id,
                PL_INFO(p).title,
                PL_INFO(p).content,
                timeBuffer,
                PL_INFO(p).upvotes,
                PL_INFO(p).downvotes);
        p = PL_NEXT(p);
    }
    fclose(f);
}

void saveSubgroddit(char* dir_path){
    if (subgroddits == NULL || subgroddits->head == NULL) return;
    char full_path[NMax * 2];
    snprintf(full_path, sizeof(full_path), "./data/%s/subgroddit.csv", dir_path);
    FILE *f = fopen(full_path, "w");
    if (!f) {
        printf("Gagal membuka file %s untuk menulis.\n", full_path);
        return;
    }
    fprintf(f, "subgroddit_id,name\n");
    SubGrodditAddress p = subgroddits->head;
    while (p != NULL) {
        fprintf(f, "%s,%s\n", SL_INFO(p).id, SL_INFO(p).name);
        p = SL_NEXT(p);
    }
    fclose(f);
}

void saveVoting(char* dir_path){
    if (votes == NULL || votes->head == NULL) return;
    char file_path[NMax * 2];
    snprintf(file_path, sizeof(file_path), "./data/%s/voting.csv", dir_path);
    FILE *f = fopen(file_path, "w");
    if (!f) {
        printf("Gagal membuka file %s untuk menulis.\n", file_path);
        return;
    }
    fprintf(f, "user_id,target_type,target_id,vote_type\n");
    AddressVote p = votes->head;
    while (p != NULL) {
        fprintf(f, "%s,%s,%s,%s\n",
                p->info->user_id,
                (p->info->target_type == POST) ? "POST" : "COMMENT",
                p->info->target_id,
                (p->info->vote_type == UPVOTE) ? "UPVOTE" : "DOWNVOTE");
        p = p->next;
    }
    fclose(f);
}

void saveSocial(char* dir_path){
    if (socialList == NULL) return;
    char full_path[NMax * 2];
    snprintf(full_path, sizeof(full_path), "./data/%s/social.csv", dir_path);
    FILE *f = fopen(full_path, "w");
    if (!f) {
        printf("Gagal membuka file %s untuk menulis.\n", full_path);
        return;
    }
    fprintf(f, "user_id,following_id\n");
    SocialAddress p = socialList;
    while (p != NULL){
        FollowAddress follower = p->info.following;
        while (follower != NULL){
            fprintf(f, "%s,%s\n", p->info.user_id, follower->user_id);
            follower = follower->next;
        }
        p = p->next;
    }
    fclose(f);
}

void saveCommentRecursive(FILE *f, CommentTree root, char *postID, int parentID) {
    if (root == NULL) {
        return;
    }

    char authorStr[MAX_USERNAME_LENGTH];
    char contentStr[1024]; 
    
    int i;
    for(i=0; i<root->author.Length; i++) authorStr[i] = root->author.TabWord[i];
    authorStr[i] = '\0';

    for(i=0; i<root->content.Length; i++) contentStr[i] = root->content.TabWord[i];
    contentStr[i] = '\0';

    fprintf(f, "%d,%s,%s,%d,\"%s\",%d,%d\n", 
            root->id, 
            postID, 
            authorStr, 
            parentID, 
            contentStr, 
            root->upvotes, 
            root->downvotes);

    // 2. Rekursi ke Child
    saveCommentRecursive(f, root->firstChild, postID, root->id);

    // 3. Rekursi ke Sibling 
    saveCommentRecursive(f, root->nextSibling, postID, parentID);
}

void saveComment(char* dir_path) {
    char full_path[NMax * 2];
    snprintf(full_path, sizeof(full_path), "./data/%s/comment.csv", dir_path);

    FILE *f = fopen(full_path, "w");
    if (f == NULL) {
        printf("Gagal membuka file %s untuk penyimpanan komentar.\n", full_path);
        return;
    }

    fprintf(f, "comment_id,post_id,author_id,parent_comment_id,content,upvotes,downvotes\n");


    PostAddress P = posts;
    while (P != NULL) {
        char *postID = P->info.id; 
        saveCommentRecursive(f, P->info.comments, postID, -1);

        P = P->next;
    }

    fclose(f);
}

void saveData(){
    printf("Masukkan nama folder penyimpanan: ");
    char dir_path[NMax];
    STARTWORD();
    WordToString(currentWord, dir_path);

    char full_path[NMax * 2];
    snprintf(full_path, sizeof(full_path), "./data/%s", dir_path);
    if (!isDirectoryExist(full_path)) {
        mkdir(full_path, 0755);
        printf("Folder '%s' tidak ditemukan. Folder baru telah dibuat.\n", dir_path);
    }else{
        printf("Folder '%s' ditemukan. Data akan disimpan di folder tersebut.\n", dir_path);
    }
    saveUser(dir_path);
    savePost(dir_path);
    saveSubgroddit(dir_path);
    saveVoting(dir_path);
    saveSocial(dir_path);
    saveComment(dir_path);
    return;
}