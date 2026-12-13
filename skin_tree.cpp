#include "STD.h"

// ==========================================================
// IMPLEMENTASI PRIMITIF TREE SKIN (firstChild & secondChild)
// ==========================================================
SkinNode* createSkinNode(string nama, bool unlocked, int coins, int keys) {
    SkinNode* baru = new SkinNode;
    baru->namaSkin = nama;
    baru->isUnlocked = unlocked;
    baru->reqCoins = coins;
    baru->reqKeys = keys;
    baru->parent = nullptr;
    baru->firstChild = nullptr;
    baru->secondChild = nullptr;
    return baru;
}

void addChildSkin(SkinNode* parent, SkinNode* child) {
    if (parent == nullptr || child == nullptr) return;
    child->parent = parent;
    if (parent->firstChild == nullptr) {
        parent->firstChild = child;
    } else if (parent->secondChild == nullptr) {
        parent->secondChild = child;
    }
}

void printSkinTree(SkinNode* root, int depth) {
    if (root == nullptr) return;
    for (int i = 0; i < depth; i++) cout << "   ";
    cout << "|-- " << root->namaSkin
         << " [" << (root->isUnlocked ? "UNLOCKED" : "LOCKED") << "]"
         << " (Req: " << root->reqCoins << " Coins, " << root->reqKeys << " Keys)\n";

    printSkinTree(root->firstChild, depth + 1);
    printSkinTree(root->secondChild, depth + 1);
}

SkinNode* searchSkin(SkinNode* root, string namaSkin) {
    if (root == nullptr) return nullptr;
    if (root->namaSkin == namaSkin) return root;

    SkinNode* found = searchSkin(root->firstChild, namaSkin);
    if (found != nullptr) return found;

    return searchSkin(root->secondChild, namaSkin);
}