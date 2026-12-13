#include "STD.h"

// ==========================================================
// IMPLEMENTASI PRIMITIF PRIORITY QUEUE MISSION
// ==========================================================
void initMissionQueue(MissionQueue &Q) {
    Q.head = nullptr;
}

void enqueueMission(MissionQueue &Q, string desc, string jenis, int target, string rType, int rQty) {
    MissionNode* baru = new MissionNode;
    baru->deskripsi = desc;
    baru->jenisMisi = jenis;
    baru->targetProgress = target;
    baru->currentProgress = 0;
    baru->isCompleted = false;
    baru->tipeReward = rType;
    baru->jumlahReward = rQty;
    baru->next = nullptr;

    // Semua misi memiliki derajat yang sama, dimasukkan ke belakang antrean
    if (Q.head == nullptr) {
        Q.head = baru;
    } else {
        MissionNode* temp = Q.head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = baru;
    }
}

void dequeueMission(MissionQueue &Q) {
    if (Q.head == nullptr) return;
    MissionNode* hapus = Q.head;
    Q.head = Q.head->next;
    delete hapus;
}

// Misi yang terpenuhi diprioritaskan ke depan antrean lalu di-dequeue
void dequeueCompletedMission(MissionQueue &Q, MissionNode* completedNode) {
    if (Q.head == nullptr || completedNode == nullptr) return;
    if (Q.head != completedNode) {
        MissionNode* prev = Q.head;
        while (prev->next != nullptr && prev->next != completedNode) {
            prev = prev->next;
        }
        if (prev->next == completedNode) {
            prev->next = completedNode->next;
            completedNode->next = Q.head;
            Q.head = completedNode;
        }
    }
    dequeueMission(Q);
}

// ==========================================================
// IMPLEMENTASI PRIMITIF STACK WORD HUNT (HANYA PUSH)
// ==========================================================
void initWordStack(WordStack &S, string target, string rType, int rQty) {
    S.top = -1;
    S.targetKata = target;
    S.tipeReward = rType;
    S.jumlahReward = rQty;
}

bool isStackFull(WordStack S) {
    return S.top == (int)S.targetKata.length() - 1;
}

void pushHuruf(WordStack &S, char c) {
    if (!isStackFull(S)) {
        S.top++;
        S.huruf[S.top] = c;
    }
}
