#include "social.h"
#include "main.h"

// Membuat list sosial kosong
void createSocialList(SocialList *list)
{
    if (list != NULL)
    {
        *list = NULL;
    }
}

// Membuat node sosial baru
SocialAddress newSocialNode(char *user_id)
{
    SocialAddress newNode = (SocialAddress)malloc(sizeof(SocialNode));
    if (newNode != NULL)
    {
        copyString(newNode->info.user_id, user_id);
        newNode->info.followers = NULL;
        newNode->info.following = NULL;
        newNode->next = NULL;
    }
    return newNode;
}

// Mengecek apakah list sosial kosong
boolean isSocialListEmpty(SocialAddress list)
{
    return (list == NULL);
}

// Menambahkan user sosial baru ke dalam list sosial
void insertLastSocialUser(SocialList *list, char *user_id)
{
    if (list == NULL)
        return;

    SocialAddress newNode = newSocialNode(user_id);
    if (newNode == NULL)
        return;

    if (isSocialListEmpty(*list))
    {
        *list = newNode;
    }
    else
    {
        SocialAddress temp = *list;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
}

// Mencari user sosial berdasarkan user_id
Social *searchSocialByUserID(SocialAddress list, char *user_id)
{
    SocialAddress temp = list;
    while (temp != NULL)
    {
        if (isStringSame(temp->info.user_id, user_id))
        {
            return &(temp->info);
        }
        temp = temp->next;
    }
    return NULL;
}

// Menghitung jumlah followers berdasarkan user_id
int countUserFollowers(char *user_id)
{
    Social *s = searchSocialByUserID(socialList, user_id);
    if (s == NULL)
        return 0;

    int count = 0;
    FollowAddress temp = s->followers;

    while (temp != NULL)
    {
        count++;
        temp = temp->next;
    }

    return count;
}

// Menghitung jumlah following berdasarkan user_id
int countUserFollowing(char *user_id)
{
    Social *s = searchSocialByUserID(socialList, user_id);
    if (s == NULL)
        return 0;

    int count = 0;
    FollowAddress temp = s->following;

    while (temp != NULL)
    {
        count++;
        temp = temp->next;
    }

    return count;
}

// Menambahkan follower ke user sosial ke bagian belakang daftar followers
boolean addFollower(Social *s, char *follower_id)
{
    FollowAddress newFollower = (FollowAddress)malloc(sizeof(FollowNode));
    if (newFollower != NULL)
    {
        copyString(newFollower->user_id, follower_id);
        newFollower->next = NULL;
        if (s->followers == NULL)
        {
            s->followers = newFollower;
        }
        else
        {
            FollowAddress temp = s->followers;
            while (temp->next != NULL)
                temp = temp->next;
            temp->next = newFollower;
        }
        return true;
    }
    return false;
}

// Menambahkan following ke user sosial ke bagian belakang daftar following
boolean addFollowing(Social *s, char *following_id)
{
    FollowAddress newFollowing = (FollowAddress)malloc(sizeof(FollowNode));
    if (newFollowing != NULL)
    {
        copyString(newFollowing->user_id, following_id);
        newFollowing->next = NULL;
        if (s->following == NULL)
        {
            s->following = newFollowing;
        }
        else
        {
            FollowAddress temp = s->following;
            while (temp->next != NULL)
                temp = temp->next;
            temp->next = newFollowing;
        }
        return true;
    }
    return false;
}

// Menghapus follower dari user sosial
boolean removeFollower(Social *s, char *follower_id)
{
    FollowAddress temp = s->followers;
    FollowAddress prev = NULL;
    while (temp != NULL)
    {
        if (isStringSame(temp->user_id, follower_id))
        {
            if (prev == NULL)
            {
                s->followers = temp->next;
            }
            else
            {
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
boolean removeFollowing(Social *s, char *following_id)
{
    FollowAddress temp = s->following;
    FollowAddress prev = NULL;
    while (temp != NULL)
    {
        if (isStringSame(temp->user_id, following_id))
        {
            if (prev == NULL)
            {
                s->following = temp->next;
            }
            else
            {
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

// Fungsi untuk mengikuti user lain
void follow(Word targetUsername, char *loginID)
{
    if (isUserLoggedIn() == false)
    {
        printf("Gagal mengikuti user. Silakan login terlebih dahulu.\n");
        return;
    }

    char targetUserID[8];
    char targetUsernameStr[NMax];
    WordToString(targetUsername, targetUsernameStr);
    isValidUsername(targetUsername, targetUserID);
    User targetUser = getUserByID(targetUserID);

    if (targetUser.userID[0] == '\0')
    {
        printf("Gagal mengikuti %s. User tidak ditemukan.\n", targetUsernameStr);
        return;
    }

    Social *userSocial = searchSocialByUserID(socialList, loginID);
    Social *targetSocial = searchSocialByUserID(socialList, targetUser.userID);

    if (userSocial == NULL)
    {
        insertLastSocialUser(&socialList, loginID);
        userSocial = searchSocialByUserID(socialList, loginID);
    }

    if (targetSocial == NULL)
    {
        insertLastSocialUser(&socialList, targetUser.userID);
        targetSocial = searchSocialByUserID(socialList, targetUser.userID);
    }

    if (isFollowing(userSocial, targetUser.userID))
    {
        printf("Anda sudah mengikuti %s.\n", targetUser.username);
        return;
    }

    addFollowing(userSocial, targetUser.userID);
    addFollower(targetSocial, loginID);
    printf("Anda berhasil mengikuti %s.\n", targetUser.username);
}

// Fungsi untuk berhenti mengikuti user lain
void unfollow(Word targetUsername, char *loginID)
{
    if (isUserLoggedIn() == false)
    {
        printf("Gagal berhenti mengikuti user. Silakan login terlebih dahulu.\n");
        return;
    }

    char targetUserID[8];
    char targetUsernameStr[NMax];
    WordToString(targetUsername, targetUsernameStr);
    isValidUsername(targetUsername, targetUserID);
    User targetUser = getUserByID(targetUserID);

    if (targetUser.userID[0] == '\0')
    {
        printf("Gagal berhenti mengikuti %s. User tidak ditemukan.\n", targetUsernameStr);
        return;
    }

    Social *userSocial = searchSocialByUserID(socialList, loginID);
    Social *targetSocial = searchSocialByUserID(socialList, targetUser.userID);

    if (userSocial == NULL || targetSocial == NULL)
    {
        printf("Gagal berhenti mengikuti %s. User tidak ditemukan.\n", targetUsernameStr);
        return;
    }

    if (!isFollowing(userSocial, targetUser.userID))
    {
        printf("Anda tidak mengikuti %s.\n", targetUsernameStr);
        return;
    }

    removeFollowing(userSocial, targetUser.userID);
    removeFollower(targetSocial, loginID);
    printf("Anda berhasil berhenti mengikuti user %s.\n", targetUser.username);
}

// Mencetak detail sosial user
void printSocialDetail(Social s)
{
    printf("User ID: %s\n", s.user_id);
    printf("Followers:\n");
    printFollowers(s.followers);
    printf("Following:\n");
    printFollowing(s.following);
    printf("-------------------------\n");
}

// Mencetak daftar followers
void printFollowers(FollowAddress followers)
{
    if (followers == NULL)
    {
        printf("  (Tidak memiliki pengikut)\n");
        return;
    }
    FollowAddress temp = followers;
    int i = 1;
    while (temp != NULL)
    {
        User tempUser = getUserByID(temp->user_id);
        printf("  %d. %s\n", i, tempUser.username);
        temp = temp->next;
        i++;
    }
}

void follower(Word targetUsername)
{
    if (isUserLoggedIn() == false)
    {
        printf("Gagal menampilkan followers. Silakan login terlebih dahulu.\n");
        return;
    }

    char targetUserID[8];
    char targetUsernameStr[NMax];
    WordToString(targetUsername, targetUsernameStr);
    isValidUsername(targetUsername, targetUserID);
    User targetUser = getUserByID(targetUserID);

    if (targetUser.userID[0] == '\0')
    {
        printf("Gagal menampilkan followers. User %s tidak ditemukan.\n", targetUsernameStr);
        return;
    }

    Social *userSocial = searchSocialByUserID(socialList, targetUser.userID);
    if (userSocial == NULL)
    {
        printf("%s tidak memiliki followers.\n", targetUsernameStr);
        return;
    }

    printf("pengikut %s:\n", targetUsernameStr);
    printFollowers(userSocial->followers);
}

// Mencetak daftar following
void printFollowing(FollowAddress following)
{
    if (following == NULL)
    {
        printf("  (Tidak mengikuti siapapun)\n");
        return;
    }
    FollowAddress temp = following;
    int i = 1;
    while (temp != NULL)
    {
        User tempUser = getUserByID(temp->user_id);
        printf("  %d. %s\n", i, tempUser.username);
        temp = temp->next;
        i++;
    }
}

// Menampilkan following dari user tertentu
void following(Word targetUsername)
{
    if (isUserLoggedIn() == false)
    {
        printf("Gagal menampilkan following. Silakan login terlebih dahulu.\n");
        return;
    }
    char targetUserID[8];
    char targetUsernameStr[NMax];
    WordToString(targetUsername, targetUsernameStr);
    isValidUsername(targetUsername, targetUserID);
    User targetUser = getUserByID(targetUserID);

    if (targetUser.userID[0] == '\0')
    {
        printf("Gagal menampilkan following. User %s tidak ditemukan.\n", targetUsernameStr);
        return;
    }

    Social *userSocial = searchSocialByUserID(socialList, targetUser.userID);
    if (userSocial == NULL)
    {
        printf("User %s tidak mengikuti siapapun.\n", targetUser.username);
        return;
    }

    printf("%s mengikuti:\n", targetUser.username);
    printFollowing(userSocial->following);
}

// Helper queue pop for BFS
static boolean dequeueSocialUser(SocialList *list, char *user_id)
{
    if (list == NULL || isSocialListEmpty(*list))
    {
        return false;
    }

    SocialAddress first = *list;
    copyString(user_id, first->info.user_id);
    *list = first->next;
    free(first);
    return true;
}
// Fitur untuk Following Recommendation (BONUS)
// Merekomendasikan teman berdasarkan followers of followers
SocialList friendRecommendation(char *user_id)
{
    SocialList emptyList = NULL;
    createSocialList(&emptyList);

    if (isUserLoggedIn() == false)
    {
        printf("Gagal merekomendasikan teman. Silakan login terlebih dahulu.\n");
        return emptyList;
    }

    SocialList recommendations = NULL;
    createSocialList(&recommendations);

    Social *userSocial = searchSocialByUserID(socialList, user_id);
    if (userSocial == NULL)
    {
        return recommendations;
    }

    SocialList visited = NULL;
    SocialList queue = NULL;
    createSocialList(&visited);
    createSocialList(&queue);

    insertLastSocialUser(&visited, user_id);
    insertLastSocialUser(&queue, user_id);

    char current_id[8];
    while (dequeueSocialUser(&queue, current_id))
    {
        Social *current = searchSocialByUserID(socialList, current_id);
        if (current == NULL)
        {
            continue;
        }

        FollowAddress neighbor = current->following;
        while (neighbor != NULL)
        {
            if (searchSocialByUserID(visited, neighbor->user_id) == NULL)
            {
                insertLastSocialUser(&visited, neighbor->user_id);
                insertLastSocialUser(&queue, neighbor->user_id);
            }

            if (!isStringSame(neighbor->user_id, user_id) &&
                !isFollowing(userSocial, neighbor->user_id) &&
                searchSocialByUserID(recommendations, neighbor->user_id) == NULL)
            {
                insertLastSocialUser(&recommendations, neighbor->user_id);
            }

            neighbor = neighbor->next;
        }
    }

    return recommendations;
}

// Hitung Mutual Connection untuk rekomendasi teman
int countMutualConnections(char *user_id, char *target_id)
{
    Social *userSocial = searchSocialByUserID(socialList, user_id);
    Social *targetSocial = searchSocialByUserID(socialList, target_id);
    if (userSocial == NULL || targetSocial == NULL)
    {
        return 0;
    }

    int mutualCount = 0;
    FollowAddress userFollower = userSocial->followers;
    while (userFollower != NULL)
    {
        if (isFollower(targetSocial, userFollower->user_id))
        {
            mutualCount++;
        }
        userFollower = userFollower->next;
    }
    return mutualCount;
}

// Fungsi untuk apakah user sudah terkoneksi
boolean isConnected(char *user_id, char *target_id)
{
    Social *userSocial = searchSocialByUserID(socialList, user_id);
    if (userSocial == NULL)
    {
        return false;
    }

    FollowAddress follower = userSocial->followers;
    while (follower != NULL)
    {
        if (isStringSame(follower->user_id, target_id))
        {
            return true;
        }
        follower = follower->next;
    }
    return false;
}

// Output rekomendasi teman dengan mutual connection
void printFriendRecommendations(char *user_id)
{
    SocialList recommendations = friendRecommendation(user_id);
    if (isSocialListEmpty(recommendations))
    {
        printf("Tidak ada rekomendasi teman saat ini.\n");
        return;
    }

    printf("Rekomendasi Teman untuk Anda:\n");
    SocialAddress temp = recommendations;
    while (temp != NULL)
    {
        int mutualConnections = countMutualConnections(user_id, temp->info.user_id);
        User recommendedUser = getUserByID(temp->info.user_id);
        printf("- %s (Mutual Connections: %d)\n", recommendedUser.username, mutualConnections);
        temp = temp->next;
    }
}

boolean isFollower(Social *s, char *follower_id)
{
    FollowAddress temp = s->followers;
    while (temp != NULL)
    {
        if (isStringSame(temp->user_id, follower_id))
        {
            return true;
        }
        temp = temp->next;
    }
    return false;
}

boolean isFollowing(Social *s, char *following_id)
{
    FollowAddress temp = s->following;
    while (temp != NULL)
    {
        if (isStringSame(temp->user_id, following_id))
        {
            return true;
        }
        temp = temp->next;
    }
    return false;
}
