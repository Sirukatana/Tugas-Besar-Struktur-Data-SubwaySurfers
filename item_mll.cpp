#include "STD.h"

// ==========================================================
// IMPLEMENTASI PRIMITIF DLL / MLL ITEM (KARAKTER & BOARD)
// ==========================================================
void initItemList(ItemList &L) {
    L.head = nullptr;
    L.tail = nullptr;
}

ItemNode* createItemNode(string nama, bool unlocked, int coins, int keys, SkinNode* rootSkin) {
    ItemNode* baru = new ItemNode;
    baru->nama = nama;
    baru->isUnlocked = unlocked;
    baru->reqCoins = coins;
    baru->reqKeys = keys;
    baru->rootSkin = rootSkin;
    baru->prev = nullptr;
    baru->next = nullptr;
    return baru;
}

void insertLastItem(ItemList &L, ItemNode* baru) {
    if (L.head == nullptr) {
        L.head = baru;
        L.tail = baru;
    } else {
        L.tail->next = baru;
        baru->prev = L.tail;
        L.tail = baru;
    }
}
