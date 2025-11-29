#include <stdio.h>
#include <time.h>
#include <sys/stat.h>
#include <sys/types.h>

#include "save.h"
#include "../utils/helper.h"
#include "../adt/mesinkata.h"
#include "../main.h"


void saveUser(char* dir_path){
    if (users == NULL) return;
    char full_path[NMax * 2];
    snprintf(full_path, sizeof(full_path), "./%s/user.csv", dir_path);
    FILE *f = fopen(full_path, "w");
    if (!f) {
        printf("Gagal membuka file %s untuk menulis.\n", full_path);
        return;
    }
    fprintf(f, "id,username,password,karma,created_at\n");
    UserAddress p = users;
    char time_buffer[25];
    struct tm *tm_info;
    while (p != NULL) {
        tm_info = localtime(&INFO(p).created_at);
        if (tm_info != NULL)
            strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", tm_info);
        else
            strncpy(time_buffer, "1970-01-01 00:00:00", sizeof(time_buffer));

        fprintf(f, "\"%s\",\"%s\",\"%s\",%d,\"%s\"\n",
                INFO(p).userID,
                INFO(p).username,
                INFO(p).password,
                INFO(p).karma,
                time_buffer);
        p = NEXT(p);
    }
    fclose(f);
}

void savePost(char* dir_path){
    if (posts == NULL) return;
    char full_path[NMax * 2];
    snprintf(full_path, sizeof(full_path), "./%s/post.csv", dir_path);
    FILE *f = fopen(full_path, "w");
    if (!f) {
        printf("Gagal membuka file %s untuk menulis.\n", full_path);
        return;
    }
    fprintf(f, "id,sub_id,author_id,title,content,created_at,upvotes,downvotes\n");
    PostAddress p = posts;
    char time_buffer[25];
    struct tm *tm_info;
    while (p != NULL) {
        tm_info = localtime(&INFO(p).created_at);
        if (tm_info != NULL)
            strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", tm_info);
        else
            strncpy(time_buffer, "1970-01-01 00:00:00", sizeof(time_buffer));

        fprintf(f, "\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",%d,%d\n",
                INFO(p).id,
                INFO(p).sub_id,
                INFO(p).author_id,
                INFO(p).title,
                INFO(p).content,
                time_buffer,
                INFO(p).upvotes,
                INFO(p).downvotes);
        p = NEXT(p);
    }
    fclose(f);
}

void saveSubgroddit(char* dir_path){
    if (subgroddits == NULL || subgroddits->head == NULL) return;
    char full_path[NMax * 2];
    snprintf(full_path, sizeof(full_path), "./%s/subgroddit.csv", dir_path);
    FILE *f = fopen(full_path, "w");
    if (!f) {
        printf("Gagal membuka file %s untuk menulis.\n", full_path);
        return;
    }
    fprintf(f, "id,name\n");
    SubGrodditAddress p = subgroddits->head;
    while (p != NULL) {
        fprintf(f, "\"%s\",\"%s\"\n", INFO(p).id, INFO(p).name);
        p = NEXT(p);
    }
    fclose(f);
}

void saveVoting(char* dir_path){
    if (votes == NULL || votes->head == NULL) return;
    char file_path[NMax * 2];
    snprintf(file_path, sizeof(file_path), "./%s/voting.csv", dir_path);
    FILE *f = fopen(file_path, "w");
    if (!f) {
        printf("Gagal membuka file %s untuk menulis.\n", file_path);
        return;
    }
    fprintf(f, "user_id,target_type,target_id,vote_type\n");
    AddressVote p = votes->head;
    while (p != NULL) {
        fprintf(f, "\"%s\",\"%s\",\"%s\",\"%s\"\n",
                p->info->user_id,
                (p->info->target_type == POST) ? "POST" : "COMMENT",
                p->info->target_id,
                (p->info->vote_type == UPVOTE) ? "UPVOTE" : "DOWNVOTE");
        p = p->next;
    }
    fclose(f);
}

void saveData(){
    printf("Masukkan nama folder penyimpanan: ");
    char dir_path[NMax];
    STARTWORD();
    WordToString(currentWord, dir_path);

    if (!isDirectoryExist(dir_path)) {
        mkdir(dir_path, 0755);
        printf("Folder '%s' tidak ditemukan. Folder baru telah dibuat.\n", dir_path);
    }
    saveUser(dir_path);
    savePost(dir_path);
    saveSubgroddit(dir_path);
    saveVoting(dir_path);
    return;
}