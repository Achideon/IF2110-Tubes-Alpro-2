#ifndef RECOMMENDATION_H
#define RECOMMENDATION_H

#include "../adt/social.h"

typedef struct recNode {
    char user_id[8];
    int depth;
    int mutual_connections;
    struct recNode *next;
} RecNode;

void insertRecNodeSorted(RecNode **head, char *user_id, int mutual_connections);
// Helper queue pop for BFS
boolean dequeueRecNode(RecNode **head, char *user_id, int *depth);
boolean enqueueRecNode(RecNode **head, char *user_id, int depth);
// Fitur untuk Following Recommendation (BONUS)
// Merekomendasikan teman berdasarkan followers of followers
RecNode* friendRecommendation(char *user_id);

// Hitung Mutual Connection untuk rekomendasi teman
int countMutualConnections(char *user_id, char *target_id);

// Fungsi untuk apakah user sudah terkoneksi
boolean isFriend(char *user_id, char *target_id);

// Output rekomendasi teman dengan mutual connection
void printFriendRecommendations(char *user_id);

#endif