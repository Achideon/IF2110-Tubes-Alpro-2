#include "social.h"
#include <stdlib.h>
#include <stdio.h>
#include "../utils/string.h"
#include "../adt/user.h"
#include "../core/load.h"

// Membuat list sosial kosong
void createSocialList(SocialList *list){
    list = NULL;
}

// Membuat node sosial baru
SocialAddress newSocialNode(Social *s, char *user_id){
    SocialAddress newNode = (SocialAddress) malloc (sizeof(SocialList));
    if (newNode != NULL){
        copyString(newNode->info.user_id, user_id);
        newNode->info.followers = NULL;
        newNode->info.following = NULL;
        newNode->next = NULL;
    }
    return newNode;
}

// Mengecek apakah list sosial kosong
boolean isSocialListEmpty(SocialAddress list){
    return (list == NULL);
}

// Menambahkan user sosial baru ke dalam list sosial
void insertLastSocialUser(SocialList **list, char *user_id){
    SocialAddress newNode = newSocialNode(NULL, user_id);
    if (newNode != NULL){
        if (isSocialListEmpty(*list)){
            *list = newNode;
        }else{
            SocialAddress temp = *list;
            while (temp->next != NULL) temp = temp->next;
            temp->next = newNode;
        }
    }
}

// Mencari user sosial berdasarkan user_id
Social* searchSocialByUserID(SocialAddress list, char *user_id){
    SocialAddress temp = list;
    while (temp != NULL){
        if (isStringSame(temp->info.user_id, user_id) == 0){
            return &(temp->info);
        }
        temp = temp->next;
    }
    return NULL;
}

// Menambahkan follower ke user sosial ke bagian belakang daftar followers
boolean addFollower(Social *s, char *follower_id){
    FollowAddress newFollower = (FollowAddress) malloc (sizeof(FollowNode));
    if (newFollower != NULL){
        copyString(newFollower->user_id, follower_id);
        newFollower->next = NULL;
        if (s->followers == NULL){
            s->followers = newFollower;
        }else{
            FollowAddress temp = s->followers;
            while (temp->next != NULL) temp = temp->next;
            temp->next = newFollower;
        }
        return true;
    }
    return false;
}

// Menambahkan following ke user sosial ke bagian belakang daftar following
boolean addFollowing(Social *s, char *following_id){
    FollowAddress newFollowing = (FollowAddress) malloc (sizeof(FollowNode));
    if (newFollowing != NULL){
        copyString(newFollowing->user_id, following_id);
        newFollowing->next = NULL;
        if (s->following == NULL){
            s->following = newFollowing;
        }else{
            FollowAddress temp = s->following;
            while (temp->next != NULL) temp = temp->next;
            temp->next = newFollowing;
        }
        return true;
    }
    return false;
}

// Menghapus follower dari user sosial
boolean removeFollower(Social *s, char *follower_id){
    FollowAddress temp = s->followers;
    FollowAddress prev = NULL;
    while (temp != NULL){
        if (isStringSame(temp->user_id, follower_id) == 0){
            if (prev == NULL){
                s->followers = temp->next;
            }else{
                prev->next = temp->next;
            }
            free(temp);
            return true;
        }
        prev = temp;
        temp = temp->next;
    }
    return false;
}

// Menghapus following dari user sosial
boolean removeFollowing(Social *s, char *following_id){
    FollowAddress temp = s->following;
    FollowAddress prev = NULL;
    while (temp != NULL){
        if (isStringSame(temp->user_id, following_id) == 0){
            if (prev == NULL){
                s->following = temp->next;
            }else{
                prev->next = temp->next;
            }
            free(temp);
            return true;
        }
        prev = temp;
        temp = temp->next;
    }
    return false;
}

// Merekomendasikan teman berdasarkan followers of followers
SocialList FriendRecommendation(SocialList socialList, char *user_id){
    SocialList recommendations;
    createSocialList(&recommendations);
    Social *userSocial = searchSocialByUserID(&socialList, user_id);
    if (userSocial == NULL){
        return recommendations;
    }

    FollowAddress follower = userSocial->followers;
    while (follower != NULL){
        Social *followerSocial = searchSocialByUserID(&socialList, follower->user_id);
        if (followerSocial != NULL){
            FollowAddress fof = followerSocial->followers;
            while (fof != NULL){
                if (!isStringSame(fof->user_id, user_id) && 
                    searchSocialByUserID(&recommendations, fof->user_id) == NULL){
                    insertLastSocialUser(&recommendations, fof->user_id);
                }
                fof = fof->next;
            }
        }
        follower = follower->next;
    }
    return recommendations;
}

// Fungsi untuk mengikuti user lain
void Follow(SocialList* socialList, char *targetID, char *loginID){
    Social *userSocial = searchSocialByUserID(socialList, loginID);
    Social *targetSocial = searchSocialByUserID(socialList, targetID);
    User targetUser = getUserByID(*users, targetID);

    if (userSocial != NULL && targetSocial != NULL){
        addFollowing(userSocial, targetID); // Tambah following di user sosial current user
        addFollower(targetSocial, loginID); // Tambah follower di user sosial target user
        printf("Anda sekarang mengikuti user %s.\n", targetUser.username);
    } else {
        printf("Gagal mengikuti user %s. User tidak ditemukan.\n", targetUser.username);
    }
}

// Fungsi untuk berhenti mengikuti user lain
void Unfollow(SocialList* socialList, char *targetID, char *loginID){
    Social *userSocial = searchSocialByUserID(socialList, loginID);
    Social *targetSocial = searchSocialByUserID(socialList, targetID);
    User targetUser = getUserByID(*users, targetID);

    if (userSocial != NULL && targetSocial != NULL){
        removeFollowing(userSocial, targetID); // Hapus following di user sosial current user
        removeFollower(targetSocial, loginID); // Hapus follower di user sosial target user
        printf("Anda berhenti mengikuti user %s.\n", targetUser.username);
    } else {
        printf("Gagal berhenti mengikuti user %s. User tidak ditemukan.\n", targetUser.username);
    }
}

// Mencetak detail sosial user
void printSocialDetail(Social s){
    printf("User ID: %s\n", s.user_id);
    printf("Followers:\n");
    printFollowers(s.followers);
    printf("Following:\n");
    printFollowing(s.following);
    printf("-------------------------\n");
}

// Mencetak daftar followers
void printFollowers(FollowAddress followers){
    if (followers == NULL){
        printf("  (Tidak ada followers)\n");
        return;
    }
    FollowAddress temp = followers;
    while (temp != NULL){
        printf("  - %s\n", temp->user_id);
        temp = temp->next;
    }
}

// Mencetak daftar following
void printFollowing(FollowAddress following){
    if (following == NULL){
        printf("  (Tidak ada following)\n");
        return;
    }
    FollowAddress temp = following;
    while (temp != NULL){
        printf("  - %s\n", temp->user_id);
        temp = temp->next;
    }
}