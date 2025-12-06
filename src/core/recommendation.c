#include "recommendation.h"

// Helper queue pop for BFS

// Search user in recNode by ID
boolean isUserInRecList(RecNode *head, char *user_id){
    RecNode *temp = head;
    while (temp != NULL){
        if (isStringSame(temp->user_id, user_id)){
            return true;
        }
        temp = temp->next;
    }
    return false;
}
// Menggunakan depth limited BFS untuk menambahkan user ke dalam queue
boolean enqueueRecNode(RecNode **head, char *user_id, int depth){
    RecNode *newNode = (RecNode *) malloc(sizeof(RecNode));
    if (newNode == NULL) return false;

    copyString(newNode->user_id, user_id);
    newNode->depth = depth;
    newNode->mutual_connections = 0;
    newNode->next = NULL;

    if (*head == NULL){
        *head = newNode;
    }else{
        RecNode *temp = *head;
        while (temp->next != NULL) temp = temp->next;
        temp->next = newNode;
    }
    return true;
}

boolean dequeueRecNode(RecNode **head, char *user_id, int *depth){
    if (head == NULL || *head == NULL){
        return false;
    }

    RecNode *first = *head;
    copyString(user_id, first->user_id);
    if (depth != NULL){
        *depth = first->depth;
    }
    *head = first->next;
    free(first);
    return true;
}

// menggnakan sorted insert untuk memasukkan node rekomendasi berdasarkan mutual connections
void insertRecNodeSorted(RecNode **head, char *user_id, int mutual_connections){
    RecNode *newNode = (RecNode *) malloc(sizeof(RecNode));
    if (newNode == NULL) return;

    copyString(newNode->user_id, user_id);
    newNode->mutual_connections = mutual_connections;
    newNode->depth = 0;
    newNode->next = NULL;

    if (*head == NULL || (*head)->mutual_connections < mutual_connections){
        newNode->next = *head;
        *head = newNode;
    }else{
        RecNode *current = *head;
        while (current->next != NULL && current->next->mutual_connections >= mutual_connections){
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
    }
}

// Fitur untuk Following Recommendation (BONUS)
// Merekomendasikan teman berdasarkan followers of followers
RecNode* friendRecommendation(char *user_id){
    if (isUserLoggedIn() == false){
        printf("Gagal merekomendasikan teman. Silakan login terlebih dahulu.\n");
        return NULL;
    }

    int depthLimit = 3;
    RecNode *recommendations = NULL;
    Social *userSocial = searchSocialByUserID(socialList, user_id);
    if (userSocial == NULL){
        return recommendations;
    }

    SocialList visited = NULL;
    createSocialList(&visited);

    RecNode *queue = NULL;
    
    insertLastSocialUser(&visited, user_id);
    enqueueRecNode(&queue, user_id, 0);
    
    char current_id[8];
    int current_depth;
    while (dequeueRecNode(&queue, current_id, &current_depth)){
        Social *current = searchSocialByUserID(socialList, current_id);

        // Jika user tidak ditemukan, lanjut ke iterasi berikutnya
        if (current == NULL){
            continue;
        }
        
        FollowAddress neighbor = current->following;
        while (neighbor != NULL){
            int neighborDepth = current_depth + 1;

            // Tambah ke queue jika belum dikunjungi dan dalam batas depth <= depthLimit (3)
            // dan user belum pernah dikunjungi
            // dan user adalah teman dari current_id
            if (neighborDepth <= depthLimit && searchSocialByUserID(visited, neighbor->user_id) == NULL && isFriend(current_id, neighbor->user_id)){
                insertLastSocialUser(&visited, neighbor->user_id);
                enqueueRecNode(&queue, neighbor->user_id, neighborDepth);
            }

            /*  Menambahkan ke rekomendasi jika:
                user adalah frineds of friends (depth 2 atau 3)
                user belum diikuti
                user belum ada di list rekomendasi
            */
            if (neighborDepth >= 2 && neighborDepth <= depthLimit &&
                !isStringSame(neighbor->user_id, user_id) &&
                !isFollowing(userSocial, neighbor->user_id) &&
                !isUserInRecList(recommendations, neighbor->user_id) && isFriend(current_id, neighbor->user_id)){

                insertRecNodeSorted(&recommendations, neighbor->user_id, countMutualConnections(user_id, neighbor->user_id));
            }
            
            neighbor = neighbor->next;
        }
    }
    
    return recommendations;
}

// Hitung Mutual Connection untuk rekomendasi teman
int countMutualConnections(char *user_id, char *target_id){
    Social *userSocial = searchSocialByUserID(socialList, user_id);
    Social *targetSocial = searchSocialByUserID(socialList, target_id);
    if (userSocial == NULL || targetSocial == NULL){
        return 0;
    }
    
    int mutualCount = 0;
    FollowAddress userFollowing = userSocial->following;

    // dari userFollowing cek apakah following adalah temannya target_id dan teman user_id
    while (userFollowing != NULL){
        if (isFriend(user_id, userFollowing->user_id) && isFriend(target_id, userFollowing->user_id)){
            mutualCount++;
        }
        userFollowing = userFollowing->next;
    }
    return mutualCount;
}

// Fungsi untuk apakah user sudah terkoneksi (saling mengikuti)
boolean isFriend(char *user_id, char *target_id){
    Social *userSocial = searchSocialByUserID(socialList, user_id);
    Social *targetSocial = searchSocialByUserID(socialList, target_id);
    if (userSocial == NULL || targetSocial == NULL){
        return false;
    }

    if (isFollowing(userSocial, target_id) && isFollowing(targetSocial, user_id)){
        return true;
    }

    return false;
}

// Output rekomendasi teman dengan mutual connection
void printFriendRecommendations(char *user_id){
    if (isUserLoggedIn() == false){
        printf("Gagal menampilkan rekomendasi teman. Silakan login terlebih dahulu.\n");
        return;
    }
    RecNode *recommendations = friendRecommendation(user_id);
    if (recommendations == NULL){
        printf("Tidak ada rekomendasi teman saat ini.\n");
        return;
    }
    
    printf("Rekomendasi Teman untuk Anda:\n");
    RecNode *temp = recommendations;
    while (temp != NULL){
        int mutualConnections = countMutualConnections(user_id, temp->user_id);
        User recommendedUser = getUserByID(temp->user_id);
        printf("- %s (%d Mutual Connections)\n", recommendedUser.username, mutualConnections);
        temp = temp->next;
    }
}


