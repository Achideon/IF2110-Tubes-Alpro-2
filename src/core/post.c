/* File: src/core/post.c */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "post.h"

/* Include ADT */
#include "../adt/boolean.h"
#include "../adt/mesinkata.h"
#include "../adt/post.h"
#include "../adt/postlist.h"
#include "../adt/subgroddit.h"
#include "../adt/subgrodditList.h"
#include "../adt/user.h"
#include "../adt/comment.h"
#include "../utils/string.h" 

/* GLOBAL VARS */
extern ListUser *users;             
extern PostNode *posts;           
extern SubGrodditList *subgroddits; 
extern char loginID[8];             

/* Mesin Kata Globals */
extern Word currentWord; 
extern boolean EndWord; 
extern char currentChar; 

/* COMMENT GLOBALS & HELPERS */
static int nextCommentID = 1;


/* =========================================================================
 * HELPER FUNCTIONS
 * ========================================================================= */

/* Mengubah Word ke String */
static char* currentWordToString() { 
    static char result[1024]; 
    int i = 0;
    for (i = 0; i < currentWord.Length; i++) {
        result[i] = currentWord.TabWord[i];
    }
    result[i] = '\0';
    return result;
}

static void StringToWordLocal(const char *s, Word *w) {
    int i = 0;
    w->Length = 0;
    
    while (s[i] != '\0' && i < 50) { 
        w->TabWord[i] = s[i];
        i++;
    }
    w->Length = i;
    if (i < 50) {
        w->TabWord[i] = '\0';
    }
}

static int getNextCommentID() {
    return nextCommentID++;
}

static Word generateTimestampWord() {
    time_t now = time(NULL);
    char *ts_str = ctime(&now);
    Word w;
    StringToWordLocal(ts_str, &w);
    return w;
}

static void readInputLine(char *buffer, int maxLen) {
    char *firstWord = currentWordToString();
    copyString(buffer, firstWord);
    
    int idx = stringLength(buffer);

    if (currentChar != '\n' && currentChar != '\r' && currentChar != ';') {
        if (idx < maxLen - 1) {
            buffer[idx] = ' ';
            idx++;
        }
    }

    while (currentChar != '\n' && currentChar != '\r' && currentChar != ';') {
         if (idx < maxLen - 1) {
             buffer[idx] = currentChar;
             idx++;
         }
         ADV(); 
    }
    buffer[idx] = '\0';

    if (currentChar == ';') {
        ADV(); 
    }
}

/* Helper Search & ID Generation */
boolean getSubGrodditID(SubGrodditList L, char *name, char *outputID) {
    SubGrodditAddress P = L.head;
    while (P != NULL) {
        if (isStringSame(SL_INFO(P).name, name)) { 
            copyString(outputID, SL_INFO(P).id);
            return true;
        }
        P = SL_NEXT(P);
    }
    return false;
}

boolean getSubGrodditName(SubGrodditList L, char *id, char *outputName) {
    SubGrodditAddress P = L.head;
    while (P != NULL) {
        if (isStringSame(SL_INFO(P).id, id)) {
            copyString(outputName, SL_INFO(P).name);
            return true;
        }
        P = SL_NEXT(P);
    }
    copyString(outputName, "[Unknown]");
    return false;
}

boolean getUsername(ListUser *L, char *userID, char *username) {
    UserAddress P = (UserAddress)L; 
    while (P != NULL) {
        if (isStringSame(UL_INFO(P).userID, userID)) {
            copyString(username, UL_INFO(P).username);
            return true;
        }
        P = UL_NEXT(P);
    }
    copyString(username, "[User Not Found]");
    return false;
}

boolean isPostExist(PostAddress L, char *post_id) {
    return SearchPostByID(L, post_id) != NULL;
}

boolean getPost(PostAddress L, char *post_id, Post *outputPost) {
    PostAddress P = SearchPostByID(L, post_id);
    if (P != NULL) {
        *outputPost = PL_INFO(P); 
        return true;
    }
    return false;
}

void generatePostId(PostAddress L, char *output) {
    int max_index = 0;
    PostAddress P = L;
    while (P != NULL) {
        int id_num = (PL_INFO(P).id[1] - '0') * 100 + 
                     (PL_INFO(P).id[2] - '0') * 10 + 
                     (PL_INFO(P).id[3] - '0');
        if (id_num > max_index) max_index = id_num;
        P = PL_NEXT(P);
    }
    int next = max_index + 1;

    output[0] = 'P';
    output[1] = (char)('0' + (next/100)%10);
    output[2] = (char)('0' + (next/10)%10);
    output[3] = (char)('0' + next%10);
    output[4] = '\0';
}

/* =========================================================================
 * COMMANDS
 * ========================================================================= */

void commandPost() {
    if (loginID[0] == '\0') {
        printf("Anda harus login terlebih dahulu.\n");
        return;
    }

    /* 1. Input Subgroddit */
    char subgroddit_name[256];
    printf("Masukkan nama Subgroddit:\n>> ");
    
    STARTWORD(); 
    readInputLine(subgroddit_name, 256);

    char subgroddit_id[10];
    boolean found = false;
    if (subgroddits != NULL) {
        found = getSubGrodditID(*subgroddits, subgroddit_name, subgroddit_id);
    }

    if (!found) {
        printf("Subgroddit %s belum ditemukan!\nGunakan perintah CREATE_SUBGRODDIT terlebih dahulu untuk membuatnya.\n", subgroddit_name);
        return;
    }

    /* 2. Input Judul */
    char post_title[256];
    printf("Masukkan judul post:\n>> ");
    STARTWORD(); 
    readInputLine(post_title, 256); 

    if (stringLength(post_title) == 0) {
        printf("Judul tidak boleh kosong.\n");
        return;
    }

    /* 3. Input Konten */
    char post_content[1024];
    printf("Masukkan konten post:\n>> ");
    STARTWORD(); 
    readInputLine(post_content, 1024);

    if (stringLength(post_content) == 0) {
        printf("Konten tidak boleh kosong.\n");
        return;
    }

    /* 4. Simpan */
    char new_post_id[10];
    generatePostId(posts, new_post_id);
    
    Post new_post;
    CreatePost(&new_post, new_post_id, subgroddit_id, loginID, post_title, post_content);
    InsertLastPost((PostAddress *)&posts, new_post);
    
    printf("\nPost berhasil dibuat dengan ID: %s di Subgroddit %s!\n", new_post_id, subgroddit_name);
}

void commandViewPost() {
    ADVWORD();
    char post_id[20];
    copyString(post_id, currentWordToString());
    int len = stringLength(post_id);
    if (len > 0 && post_id[len-1] == ';') {
        post_id[len-1] = '\0';
    }

    if (post_id[0] == '\0') {
        printf("Harap masukkan Post ID.\n");
        return;
    }
    
    if (!isPostExist(posts, post_id)) {
        printf("Post dengan ID %s tidak ditemukan.\n", post_id);
        return;
    }

    Post p;
    getPost(posts, post_id, &p);
    
    char subName[256];
    if (subgroddits != NULL) getSubGrodditName(*subgroddits, p.sub_id, subName);
    else copyString(subName, "Unknown");
    
    char author[256];
    getUsername(users, p.author_id, author);
    
    char timeStr[25]; 
    struct tm *tm_info = localtime(&p.created_at);
    strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M:%S", tm_info);
    
    printf("═══════════════════════════════════════\n");
    printf("[%s] %s\n", subName, p.title);
    printf("oleh: %s (%s)\n", author, timeStr);
    printf("═══════════════════════════════════════\n");
    printf("%s\n\n", p.content);
    printf("↑ %d ↓ %d\n", p.upvotes, p.downvotes);
    
    printf("Komentar:\n");
    PrintCommentTree(p.comments, 0, users); 
    printf("═══════════════════════════════════════\n");
}

void commandDeletePost() {
    if (loginID[0] == '\0') {
        printf("Anda harus login terlebih dahulu.\n");
        return;
    }

    ADVWORD();
    char post_id[20];
    copyString(post_id, currentWordToString());

    int len = stringLength(post_id);
    if (len > 0 && post_id[len-1] == ';') post_id[len-1] = '\0';

    if (post_id[0] == '\0') {
        printf("Harap masukkan Post ID.\n");
        return;
    }

    if (!isPostExist(posts, post_id)) {
        printf("Post [%s] tidak ditemukan.\nAnda tidak bisa menghapus fakta bahwa dia tidak dengan mu </3!!\n", post_id);
        return;
    }

    Post p;
    getPost(posts, post_id, &p);

    if (!isStringSame(p.author_id, loginID)) {
        printf("Anda bukan pembuat post [%s]!\nHanya pembuat post yang dapat menghapus postingan ini.\n", post_id);
        return;
    }

    printf("Apakah Anda yakin ingin menghapus post [%s]\n\"%s\"? (Y/N) ", post_id, p.title);
    STARTWORD(); 
    char confirm[5];
    copyString(confirm, currentWordToString());
    
    if (stringLength(confirm) > 0 && confirm[stringLength(confirm)-1] == ';') 
        confirm[stringLength(confirm)-1] = '\0';

    if (!isStringSame(confirm, "Y") && !isStringSame(confirm, "y")) {
        printf("Dibatalkan (Post tidak dihapus).\n");
        return;
    }

    if (DeletePostByID(&posts, post_id)) { 
            printf("Post [%s] dan seluruh komentar terkait berhasil dihapus.\n", post_id);
        }
    }

void commandComment() {
    /* 1. Validasi Login */
    if (loginID[0] == '\0') {
        printf("Anda harus login terlebih dahulu.\n");
        return;
    }

    /* 2. Baca Post ID (Ambil dari token pertama setelah COMMENT) */
    ADVWORD(); 
    char post_id[20];
    WordToString(currentWord, post_id); 
    
    if (post_id[0] == '\0') {
        printf("Gagal: Harap masukkan ID Post. Format: COMMENT <POST_ID> <PARENT_ID>\n");
        return;
    }

    /* 3. Cari Post */
    PostAddress postNode = SearchPostByID(posts, post_id);
    if (postNode == NULL) {
        printf("Post dengan ID %s tidak ditemukan.\n", post_id);
        return;
    }
    Post *currentPost = &PL_INFO(postNode); 

    /* 4. Baca Parent ID (Ambil dari token kedua) */
    ADVWORD(); // Membaca token Parent ID
    char parent_str[10];
    WordToString(currentWord, parent_str);
    int parent_id = atoi(parent_str); 
    
    if (parent_str[0] == '\0') {
        printf("Gagal: Harap masukkan ID Komentar Parent. Format: COMMENT <POST_ID> <PARENT_ID>\n");
        return;
    }

    /* 5. Validasi Parent ID */
    if (parent_id != ROOT_ID) {
        if (SearchComment(currentPost->comments, parent_id) == NULL) {
            printf("Gagal: Komentar dengan ID %d tidak ditemukan di post ini.\n", parent_id);
            return;
        }
    }
    
    /* 6. Baca Konten Komentar (Multi-kata - INTERAKTIF) */
    printf("Masukkan isi komentar:\n>> ");
    char content_str[1024];
    
    STARTWORD(); // Memastikan Mesin Kata membaca input dari baris baru
    readInputLine(content_str, 1024);
    
    // Pengecekan validasi isi konten
    if (content_str[0] == '\0') { 
        printf("Gagal: Isi Komentar Kosong.\n");
        return;
    }
    
    Word contentWord;
    StringToWordLocal(content_str, &contentWord); 

    /* 7. Buat Komentar Baru */
    int new_id = getNextCommentID();
    
    Word authorWord;
    StringToWordLocal(loginID, &authorWord); 
    
    Word timestampWord = generateTimestampWord();
    
    AddressComment newComment = CreateComment(
        new_id,
        authorWord,
        contentWord,
        timestampWord
    );

    if (newComment == NULL) {
        printf("Gagal membuat komentar. Memori penuh.\n");
        return;
    }

    /* 8. Masukkan Komentar ke CommentTree */
    InsertComment(&currentPost->comments, parent_id, newComment);

    printf("Berhasil membuat komentar baru dengan ID %d pada post [%s]!", new_id, post_id);
    if (parent_id != ROOT_ID) {
        printf(" Membalas komentar #%d.\n", parent_id);
    } else {
        printf("\n");
    }
}

void commandDeleteComment() {
    /* 1. Validasi Login */
    if (loginID[0] == '\0') {
        printf("Anda harus login terlebih dahulu.\n");
        return;
    }

    /* 2. Baca Post ID */
    ADVWORD(); 
    char post_id[20];
    WordToString(currentWord, post_id); 
    
    if (post_id[0] == '\0') {
        printf("Harap masukkan ID Post dan ID Komentar. Format: DELETE_COMMENT <POST_ID> <COMMENT_ID>\n");
        return;
    }

    /* 3. Baca Comment ID */
    ADVWORD(); 
    char comment_id_str[10];
    WordToString(currentWord, comment_id_str);
    int comment_id = atoi(comment_id_str); 
    
    if (comment_id_str[0] == '\0' || comment_id <= 0) {
        printf("Gagal: Harap masukkan ID Komentar yang valid. Format: DELETE_COMMENT <POST_ID> <COMMENT_ID>\n");
        return;
    }

    /* 4. Cari Post */
    PostAddress postNode = SearchPostByID(posts, post_id);
    if (postNode == NULL) {
        printf("Post dengan ID %s tidak ditemukan.\n", post_id);
        return;
    }
    Post *currentPost = &PL_INFO(postNode); 

    /* 5. Cari Komentar yang akan dihapus */
    AddressComment targetComment = SearchComment(currentPost->comments, comment_id);
    if (targetComment == NULL) {
        printf("Gagal: Komentar dengan ID %d tidak ditemukan di post [%s].\n", comment_id, post_id);
        return;
    }

    /* 6. Validasi Kepemilikan */
    char authorID_str[10];
    WordToString(targetComment->author, authorID_str);
    
    if (!isStringSame(authorID_str, loginID)) {
        printf("Anda bukan pemilik komentar [%s]!\nHanya pembuat komentar yang dapat menghapus postingan ini.\n", comment_id);
        return;
    }

    /* 7. Hapus Komentar (Cascading Delete) */
    DeleteComment(&(currentPost->comments), comment_id);
    
    printf("Berhasil menghapus komentar #%d pada post [%s] beserta balasannya.\n", comment_id, post_id);
}