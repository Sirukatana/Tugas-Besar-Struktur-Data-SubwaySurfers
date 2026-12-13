#ifndef STD_H
#define STD_H

#include <iostream>
#include <string>

using namespace std;

// ==========================================================
// 1. NONLINIER: TREE - SKIN KARAKTER & SKIN BOARD
//    (Kedalaman 0 s.d. 2, dengan firstChild & secondChild)
// ==========================================================
struct SkinNode {
    string namaSkin;
    bool isUnlocked;
    int reqCoins;
    int reqKeys;
    SkinNode* parent;
    SkinNode* firstChild;
    SkinNode* secondChild;
};

// ==========================================================
// 2. MULTI-LINKED LIST (MLL) & DOUBLY LINKED LIST (DLL)
//    - List Parent (DLL) : Karakter / Board
//    - Pointer Child     : Root menuju Tree Skin
// ==========================================================
struct ItemNode {
    string nama;
    bool isUnlocked;
    int reqCoins;
    int reqKeys;
    SkinNode* rootSkin; // Pointer ke root Tree Skin
    ItemNode* prev;
    ItemNode* next;
};

struct ItemList {
    ItemNode* head;
    ItemNode* tail;
};

// ==========================================================
// 3. PRIORITY QUEUE (BERDASARKAN KONDISI SELESAI) - MISI HARIAN
//    Semua misi sederajat; misi yang terpenuhi lebih dulu akan di-dequeue
// ==========================================================
struct MissionNode {
    string deskripsi;
    string jenisMisi;   // "Score", "Coin", atau "Key"
    int targetProgress;
    int currentProgress;
    bool isCompleted;
    string tipeReward;  // "Coin" atau "Key"
    int jumlahReward;
    MissionNode* next;
};

struct MissionQueue {
    MissionNode* head;
};

// ==========================================================
// 4. STACK (ARRAY) - WORD HUNT (HANYA OPERASI PUSH)
// ==========================================================
const int MAX_HURUF = 15;
struct WordStack {
    char huruf[MAX_HURUF];
    int top;
    string targetKata;
    string tipeReward;
    int jumlahReward;
};

// ==========================================================
// 5. SINGLY LINKED LIST (SLL) - PROFIL PEMAIN (user1 & user2)
// ==========================================================
struct ProfilInfo {
    string username;
    string nationality;
    int highScore;
    int totalCharacters;
    int totalBoards;
    int keys;
    int coins;
    string activeCharacter;
    string activeCharSkin;
    string activeBoard;
    string activeBoardSkin;
    ItemList listChar;
    ItemList listBoard;
    MissionQueue missionQ;
    WordStack wordHunt;
};

struct ProfilNode {
    ProfilInfo info;
    ProfilNode* next;
};

struct ProfilList {
    ProfilNode* head;
};

// ==========================================================
// DEKLARASI OPERASI PRIMITIF ADT
// ==========================================================

// --- 1. Primitif SLL Profil (profil_sll.cpp) ---
void initProfilList(ProfilList &PL);
ProfilNode* createProfilNode(string username, string nationality);
void insertLastProfil(ProfilList &PL, ProfilNode* baru);
ProfilNode* searchProfil(ProfilList PL, string username);

// --- 2. Primitif Tree Skin (skin_tree.cpp) ---
SkinNode* createSkinNode(string nama, bool unlocked, int coins, int keys);
void addChildSkin(SkinNode* parent, SkinNode* child);
void printSkinTree(SkinNode* root, int depth = 0);
SkinNode* searchSkin(SkinNode* root, string namaSkin);

// --- 3. Primitif DLL / MLL Item (item_mll.cpp) ---
void initItemList(ItemList &L);
ItemNode* createItemNode(string nama, bool unlocked, int coins, int keys, SkinNode* rootSkin);
void insertLastItem(ItemList &L, ItemNode* baru);

// --- 4. Primitif Priority Queue Mission & Stack Word Hunt (mission_wordhunt.cpp) ---
void initMissionQueue(MissionQueue &Q);
void enqueueMission(MissionQueue &Q, string desc, string jenis, int target, string rType, int rQty);
void dequeueMission(MissionQueue &Q);
void dequeueCompletedMission(MissionQueue &Q, MissionNode* completedNode);

void initWordStack(WordStack &S, string target, string rType, int rQty);
bool isStackFull(WordStack S);
void pushHuruf(WordStack &S, char c);

// ==========================================================
// DEKLARASI SUBPROGRAM FITUR UTAMA (fitur_utama.cpp)
// ==========================================================
void initDefaultAccountData(ProfilNode* p);
void setupDataAwal(ProfilList &PL);
void unlockSkinFeature(ItemNode* item, ProfilNode* p, bool isCharacter);
void kelolaItemMLL(ItemList &L, ProfilNode* p, bool isCharacter);
void menuMe(ProfilNode* p);
void menuMission(ProfilNode* p);
void simulasiLari(ProfilNode* p);
void printProfilAktif(ProfilNode* p);

#endif
