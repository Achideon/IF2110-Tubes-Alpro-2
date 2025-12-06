#ifndef SOCIAL_H
#define SOCIAL_H
#include "boolean.h"
#include "mesinkata.h"
typedef struct FollowNode *FollowAddress;

typedef struct FollowNode
{
    char user_id[8];
    FollowAddress next;
} FollowNode;

typedef struct
{
    char user_id[8];
    FollowAddress followers;
    FollowAddress following;
} Social;

typedef struct SocialNode SocialNode;
typedef SocialNode *SocialAddress;

struct SocialNode
{
    Social info;
    SocialAddress next;
};

typedef SocialAddress SocialList;

#define SOCIAL_USERID(s) (s).user_id
#define SOCIAL_FOLLOWERS(s) (s).followers
#define SOCIAL_FOLLOWING(s) (s).following
#define SOCIAL_NEXT(s) (s).next

#include "social.h"
#include <stdlib.h>
#include <stdio.h>
#include "../utils/string.h"
#include "../adt/user.h"
#include "../core/load.h"

// Membuat list sosial kosong
void createSocialList(SocialList *list);

// Membuat node sosial baru
SocialAddress newSocialNode(char *user_id);

// Mengecek apakah list sosial kosong
boolean isSocialListEmpty(SocialAddress list);

// Menambahkan user sosial baru ke dalam list sosial
void insertLastSocialUser(SocialList *list, char *user_id);

// Mencari user sosial berdasarkan user_id
Social *searchSocialByUserID(SocialAddress list, char *user_id);

// Menghitung jumlah followers berdasarkan user_id
int countUserFollowers(char *user_id);

// Menghitung jumlah following berdasarkan user_id
int countUserFollowing(char *user_id);

// Menambahkan follower ke user sosial ke bagian belakang daftar followers
boolean addFollower(Social *s, char *follower_id);

// Menambahkan following ke user sosial ke bagian belakang daftar following
boolean addFollowing(Social *s, char *following_id);

// Menghapus follower dari user sosial
boolean removeFollower(Social *s, char *follower_id);

// Menghapus following dari user sosial
boolean removeFollowing(Social *s, char *following_id);
// Fungsi untuk mengikuti user lain
void follow(Word targetUsername, char *loginID);

// Fungsi untuk berhenti mengikuti user lain
void unfollow(Word targetUsername, char *loginID);

// Mencetak detail sosial user
void printSocialDetail(Social s);
// Mencetak daftar followers
void printFollowers(FollowAddress followers);

void follower(Word targetUsername);

// Mencetak daftar following
void printFollowing(FollowAddress following);

// Menampilkan following dari user tertentu
void following(Word targetUsername);

// Helper queue pop for BFS
static boolean dequeueSocialUser(SocialList *list, char *user_id);

// Fitur untuk Following Recommendation (BONUS)
// Merekomendasikan teman berdasarkan followers of followers
SocialList friendRecommendation(char *user_id);

// Hitung Mutual Connection untuk rekomendasi teman
int countMutualConnections(char *user_id, char *target_id);

// Fungsi untuk apakah user sudah terkoneksi
boolean isConnected(char *user_id, char *target_id);

// Output rekomendasi teman dengan mutual connection
void printFriendRecommendations(char *user_id);

boolean isFollower(Social *s, char *follower_id);

boolean isFollowing(Social *s, char *following_id);

#endif