#include "STD.h"

// ==========================================================
// IMPLEMENTASI PRIMITIF SLL PROFIL
// ==========================================================
void initProfilList(ProfilList &PL) {
    PL.head = nullptr;
}

ProfilNode* createProfilNode(string username, string nationality) {
    ProfilNode* baru = new ProfilNode;
    baru->info.username = username;
    baru->info.nationality = nationality;
    baru->next = nullptr;
    initDefaultAccountData(baru);
    return baru;
}

void insertLastProfil(ProfilList &PL, ProfilNode* baru) {
    if (PL.head == nullptr) {
        PL.head = baru;
    } else {
        ProfilNode* temp = PL.head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = baru;
    }
}

ProfilNode* searchProfil(ProfilList PL, string username) {
    ProfilNode* temp = PL.head;
    while (temp != nullptr) {
        if (temp->info.username == username) {
            return temp;
        }
        temp = temp->next;
    }
    return nullptr;
}
