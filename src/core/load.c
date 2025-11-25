#define _XOPEN_SOURCE

#include <stdio.h>
#include <string.h> 
#include <time.h> 
#include <sys/stat.h>
#include "../adt/mesinkata.h"
#include "load.h"
#include "../adt/user.h"
#include "../adt/postlist.h"
#include "../adt/subgroddit.h"
 

int isDirectoryExist(const char *path) {
    struct stat st;
    if (stat(path, &st) == 0) {
        return S_ISDIR(st.st_mode); 
    }
    return 0; 
}

void loadData(){
    printf("Masukkan nama folder penyimpanan: ");
    STARTWORD();
    char dir_path[NMax];
    char user_path[NMax * 2];
    char post_path[NMax * 2];
    char sub_path[NMax * 2];
    char full_path[NMax * 2];

    WordToString(currentWord, dir_path);

    if (!isDirectoryExist(dir_path)) {
        printf("\n");
        printf("Folder '%s' tidak ditemukan atau bukan direktori yang valid!\n", dir_path);
        printf("Proses loading dibatalkan.\n");
        return; 
    }

    sprintf(user_path, "./%s/user.csv", dir_path);
    sprintf(post_path, "./%s/post.csv", dir_path);
    sprintf(sub_path, "./%s/subgroddit.csv", dir_path);
    
    loadUser(user_path);
    loadPost(post_path);
    // loadSubgroddit(sub_path);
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
        printf("%s", currentWord);
        WordToString(currentWord, newUser.userID);
        ADVWORDFILE();

        WordToString(currentWord, newUser.username);
        ADVWORDFILE();

        WordToString(currentWord, newUser.password);
        ADVWORDFILE();

        newUser.karma = WordToInt(currentWord, &valid_karma);
        ADVWORDFILE(); 

        WordToString(currentWord, timestampStr);
        if (strptime(timestampStr, "%Y-%m-%d %H:%M:%S", &tm_info) == NULL) {
            newUser.created_at = (time_t)0;
        } else {
            newUser.created_at = mktime(&tm_info);
        }

        ADVWORDFILE();

        insertLastUser(&users, newUser); 
    }

    printUserList(users);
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

        WordToString(currentWord, id);
        ADVWORDFILE();
        
        WordToString(currentWord, sub_id);
        ADVWORDFILE();
        
        WordToString(currentWord, author_id);
        ADVWORDFILE();
        
        WordToString(currentWord, title);
        ADVWORDFILE();
        
        WordToString(currentWord, content);
        ADVWORDFILE();
        
        WordToString(currentWord, timestampStr);
        if (strptime(timestampStr, "%Y-%m-%d %H:%M:%S", &tm_info) == NULL) {
            created_at = (time_t)0;
        } else {
            created_at = mktime(&tm_info);
        }
        ADVWORDFILE(); 
        
        CreatePost(&newPost, id, sub_id, author_id, title, content); 
        
        newPost.upvotes = WordToInt(currentWord, &valid_int);
        ADVWORDFILE(); 
        
        newPost.downvotes = WordToInt(currentWord, &valid_int);
        ADVWORDFILE(); // Maju ke kata pertama baris berikutnya (atau EOF)
        InsertLastPost((PostAddress *)&posts, newPost); 
        postCount++;
    }

    printf("DEBUG: Berhasil memuat %d post dari %s\n", postCount, full_path);

    for (int i = 0; i < postCount; i++)
    {
        PrintPostDetail(posts->info);
        posts = posts->next;
    }
    
}

void loadSubgroddit(char* full_path){
    SubGroddit newSubgroddit; 
    
    char id[8]; 
    char name[NMax];
    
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
        WordToString(currentWord, newSubgroddit.id);
        ADVWORDFILE();

        WordToString(currentWord, newSubgroddit.name);
        ADVWORDFILE();

        InsertLastSubgroddit((SubGrodditAddress *)&subgroddits, newSubgroddit); 
        subCount++;
    }
    printf("DEBUG: Berhasil memuat %d subgroddit dari %s\n", subCount, full_path);

}

// int main(){
//     loadData();
//     return 0;
// }