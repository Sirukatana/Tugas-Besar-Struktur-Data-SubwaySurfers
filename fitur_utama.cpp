#include "STD.h"

// ==========================================================
// INISIALISASI KONDISI DEFAULT AKUN (SAMA UNTUK user1 & user2)
// ==========================================================
void initDefaultAccountData(ProfilNode* p) {
    p->info.highScore = 0;
    p->info.totalCharacters = 1;
    p->info.totalBoards = 1;
    p->info.keys = 20;
    p->info.coins = 1500;
    p->info.activeCharacter = "Jake";
    p->info.activeCharSkin = "Default Jake";
    p->info.activeBoard = "Hoverboard";
    p->info.activeBoardSkin = "Default Board";

    initItemList(p->info.listChar);
    initItemList(p->info.listBoard);
    initMissionQueue(p->info.missionQ);

    // 1. Setup Karakter 1: Jake (Depth 0 -> Depth 1 -> 2 Leaf di Depth 2)
    SkinNode* jakeRoot  = createSkinNode("Default Jake", true, 0, 0);
    SkinNode* jakeDark  = createSkinNode("Dark Outfit", false, 500, 5);
    SkinNode* jakeStar  = createSkinNode("Star Outfit", false, 1000, 15);
    SkinNode* jakeCyber = createSkinNode("Cyber Outfit", false, 1200, 18);
    addChildSkin(jakeRoot, jakeDark);
    addChildSkin(jakeDark, jakeStar);
    addChildSkin(jakeDark, jakeCyber);
    insertLastItem(p->info.listChar, createItemNode("Jake", true, 0, 0, jakeRoot));

    // 2. Setup Karakter 2: Tricky (Depth 0 -> Depth 1 -> 2 Leaf di Depth 2)
    SkinNode* trickyRoot   = createSkinNode("Default Tricky", false, 0, 0);
    SkinNode* trickyHeart  = createSkinNode("Heart Outfit", false, 800, 10);
    SkinNode* trickyCamo   = createSkinNode("Camo Outfit", false, 1500, 20);
    SkinNode* trickyHipHop = createSkinNode("HipHop Outfit", false, 1600, 22);
    addChildSkin(trickyRoot, trickyHeart);
    addChildSkin(trickyHeart, trickyCamo);
    addChildSkin(trickyHeart, trickyHipHop);
    insertLastItem(p->info.listChar, createItemNode("Tricky", false, 1000, 5, trickyRoot));

    // 3. Setup Board 1: Hoverboard (Depth 0 -> Depth 1 -> 2 Leaf di Depth 2)
    SkinNode* hbRoot   = createSkinNode("Default Board", true, 0, 0);
    SkinNode* hbJump   = createSkinNode("Super Jump Skin", false, 400, 5);
    SkinNode* hbDrift  = createSkinNode("Smooth Drift Skin", false, 900, 10);
    SkinNode* hbSpeed  = createSkinNode("Speed Up Skin", false, 950, 12);
    addChildSkin(hbRoot, hbJump);
    addChildSkin(hbJump, hbDrift);
    addChildSkin(hbJump, hbSpeed);
    insertLastItem(p->info.listBoard, createItemNode("Hoverboard", true, 0, 0, hbRoot));

    // 4. Setup Board 2: Freestyler (Depth 0 -> Depth 1 -> 2 Leaf di Depth 2)
    SkinNode* fsRoot       = createSkinNode("Default Freestyler", false, 0, 0);
    SkinNode* fsDouble     = createSkinNode("Double Jump Skin", false, 700, 10);
    SkinNode* fsHighJump   = createSkinNode("High Jump Skin", false, 1100, 14);
    SkinNode* fsSuperSpeed = createSkinNode("Super Speed Skin", false, 1150, 15);
    addChildSkin(fsRoot, fsDouble);
    addChildSkin(fsDouble, fsHighJump);
    addChildSkin(fsDouble, fsSuperSpeed);
    insertLastItem(p->info.listBoard, createItemNode("Freestyler", false, 1200, 8, fsRoot));

    // 5. Setup 3 Misi Harian Sederajat (Priority Queue berdasarkan kondisi selesai)
    enqueueMission(p->info.missionQ, "Harus mencapai 10000 skor", "Score", 10000, "Coin", 1500);
    enqueueMission(p->info.missionQ, "Mendapat 385 koin", "Coin", 385, "Key", 10);
    enqueueMission(p->info.missionQ, "Mendapat 13 kunci", "Key", 13, "Coin", 2000);

    // 6. Setup Stack Word Hunt
    initWordStack(p->info.wordHunt, "SURF", "Key", 25);
}

void setupDataAwal(ProfilList &PL) {
    // Membuat 2 user dengan kondisi default yang sama persis
    insertLastProfil(PL, createProfilNode("user1", "Indonesia"));
    insertLastProfil(PL, createProfilNode("user2", "Indonesia"));
}

// ==========================================================
// IMPLEMENTASI SUBPROGRAM FITUR UTAMA
// ==========================================================
void unlockSkinFeature(ItemNode* item, ProfilNode* p, bool isCharacter) {
    if (!item->isUnlocked) {
        cout << ">> [GAGAL] Buka " << item->nama << " terlebih dahulu!\n";
        return;
    }
    string namaSkin;
    cout << "Masukkan nama skin yang ingin di-unlock/equip (persis): ";
    cin.ignore();
    getline(cin, namaSkin);

    SkinNode* target = searchSkin(item->rootSkin, namaSkin);
    if (target == nullptr) {
        cout << ">> Skin tidak ditemukan.\n";
        return;
    }
    if (target->isUnlocked) {
        cout << ">> Skin sudah terbuka! Mengganti skin aktif ke " << target->namaSkin << ".\n";
        if (isCharacter) p->info.activeCharSkin = target->namaSkin;
        else p->info.activeBoardSkin = target->namaSkin;
        return;
    }
    if (target->parent != nullptr && !target->parent->isUnlocked) {
        cout << ">> [TERKUNCI] Kamu harus membuka skin ancestor (" << target->parent->namaSkin << ") terlebih dahulu!\n";
        return;
    }
    if (p->info.coins >= target->reqCoins && p->info.keys >= target->reqKeys) {
        p->info.coins -= target->reqCoins;
        p->info.keys -= target->reqKeys;
        target->isUnlocked = true;
        if (isCharacter) p->info.activeCharSkin = target->namaSkin;
        else p->info.activeBoardSkin = target->namaSkin;
        cout << ">> [BERHASIL] Skin '" << target->namaSkin << "' terbuka dan langsung dipakai!\n";
    } else {
        cout << ">> [GAGAL] Koin atau Kunci tidak mencukupi!\n";
    }
}

void kelolaItemMLL(ItemList &L, ProfilNode* p, bool isCharacter) {
    ItemNode* curr = L.head;
    if (curr == nullptr) return;

    int pilih = -1;
    while (pilih != 0) {
        cout << "\n========================================\n";
        cout << (isCharacter ? "   SUB MENU KARAKTER (MLL + SKIN TREE)" : "   SUB MENU BOARD (MLL + SKIN TREE)") << "\n";
        cout << "========================================\n";
        cout << "Nama           : " << curr->nama << "\n";
        cout << "Status         : " << (curr->isUnlocked ? "DIMILIKI" : "TERKUNCI") << "\n";
        cout << "Syarat Unlock  : " << curr->reqCoins << " Coins, " << curr->reqKeys << " Keys\n";
        cout << "Saldo Aktif    : " << p->info.coins << " Coins | " << p->info.keys << " Keys\n";
        cout << "\nHierarki Skin (Tree):\n";
        printSkinTree(curr->rootSkin);
        cout << "----------------------------------------\n";
        cout << "1. Geser Kanan (Next DLL)\n";
        cout << "2. Geser Kiri (Prev DLL)\n";
        cout << "3. Unlock / Pilih (Equip) " << (isCharacter ? "Karakter" : "Board") << "\n";
        cout << "4. Unlock / Pilih (Equip) Skin\n";
        cout << "0. Kembali\n";
        cout << "Pilihan: ";
        cin >> pilih;

        if (pilih == 1) {
            if (curr->next != nullptr) curr = curr->next;
            else cout << ">> Sudah berada di akhir list.\n";
        } else if (pilih == 2) {
            if (curr->prev != nullptr) curr = curr->prev;
            else cout << ">> Sudah berada di awal list.\n";
        } else if (pilih == 3) {
            if (curr->isUnlocked) {
                if (isCharacter) {
                    p->info.activeCharacter = curr->nama;
                    p->info.activeCharSkin = curr->rootSkin->namaSkin;
                } else {
                    p->info.activeBoard = curr->nama;
                    p->info.activeBoardSkin = curr->rootSkin->namaSkin;
                }
                cout << ">> Berhasil memilih " << curr->nama << "!\n";
            } else {
                if (p->info.coins >= curr->reqCoins && p->info.keys >= curr->reqKeys) {
                    p->info.coins -= curr->reqCoins;
                    p->info.keys -= curr->reqKeys;
                    curr->isUnlocked = true;
                    curr->rootSkin->isUnlocked = true;
                    if (isCharacter) {
                        p->info.totalCharacters++;
                        p->info.activeCharacter = curr->nama;
                        p->info.activeCharSkin = curr->rootSkin->namaSkin;
                    } else {
                        p->info.totalBoards++;
                        p->info.activeBoard = curr->nama;
                        p->info.activeBoardSkin = curr->rootSkin->namaSkin;
                    }
                    cout << ">> [BERHASIL] " << curr->nama << " berhasil di-unlock dan dipilih!\n";
                } else {
                    cout << ">> [GAGAL] Koin atau Kunci tidak cukup!\n";
                }
            }
        } else if (pilih == 4) {
            unlockSkinFeature(curr, p, isCharacter);
        }
    }
}

void menuMe(ProfilNode* p) {
    int subMe = -1;
    while (subMe != 0) {
        cout << "\n========================================\n";
        cout << "                MENU ME\n";
        cout << "========================================\n";
        cout << "Active Character : " << p->info.activeCharacter << " (" << p->info.activeCharSkin << ")\n";
        cout << "Active Board     : " << p->info.activeBoard << " (" << p->info.activeBoardSkin << ")\n";
        cout << "----------------------------------------\n";
        cout << "1. Karakter\n";
        cout << "2. Board\n";
        cout << "0. Kembali\n";
        cout << "Pilihan: ";
        cin >> subMe;

        if (subMe == 1) kelolaItemMLL(p->info.listChar, p, true);
        else if (subMe == 2) kelolaItemMLL(p->info.listBoard, p, false);
    }
}

void menuMission(ProfilNode* p) {
    MissionQueue &MQ = p->info.missionQ;
    WordStack &WS = p->info.wordHunt;

    int pilih = -1;
    while (pilih != 0) {
        cout << "\n========================================\n";
        cout << "              MENU MISSION\n";
        cout << "========================================\n";
        cout << "[A] LIST MISI HARIAN (Priority Queue - Kondisi Selesai)\n";
        if (MQ.head == nullptr) {
            cout << "    Semua misi harian telah selesai!\n";
        } else {
            MissionNode* temp = MQ.head;
            int no = 1;
            while (temp != nullptr) {
                cout << "    " << no << ". " << temp->deskripsi
                     << " (" << temp->currentProgress << "/" << temp->targetProgress << ")"
                     << " -> Reward: " << temp->jumlahReward << " " << temp->tipeReward << "\n";
                temp = temp->next;
                no++;
            }
        }

        cout << "\n[B] WORD HUNT (Stack - Push Only)\n";
        cout << "    List Huruf  : ";
        for (int i = 0; i < (int)WS.targetKata.length(); i++) {
            cout << WS.targetKata[i] << " ";
        }
        cout << "\n    Progress    : [ ";
        for (int i = 0; i <= WS.top; i++) {
            cout << WS.huruf[i] << " ";
        }
        cout << "] (" << (WS.top + 1) << "/" << WS.targetKata.length() << ")\n";
        cout << "    Reward      : " << WS.jumlahReward << " " << WS.tipeReward << "\n";
        cout << "----------------------------------------\n";
        cout << "0. Kembali\n";
        cout << "Pilihan: ";
        cin >> pilih;
    }
}

void simulasiLari(ProfilNode* p) {
    MissionQueue &MQ = p->info.missionQ;
    WordStack &WS = p->info.wordHunt;

    int skorLari, koinDapat, kunciDapat;
    bool dapatHuruf;
    char inputHuruf;

    cout << "\n========================================\n";
    cout << "           SIMULASI LARI (RUN)\n";
    cout << "========================================\n";
    cout << "Karakter Aktif : " << p->info.activeCharacter << " (" << p->info.activeCharSkin << ")\n";
    cout << "Board Aktif    : " << p->info.activeBoard << " (" << p->info.activeBoardSkin << ")\n";
    cout << "----------------------------------------\n";
    cout << "Masukkan skor lari yang dicapai  : ";
    cin >> skorLari;
    cout << "Masukkan koin yang dikumpulkan   : ";
    cin >> koinDapat;
    cout << "Masukkan kunci yang dikumpulkan  : ";
    cin >> kunciDapat;
    cout << "Apakah huruf Word Hunt ditemukan? (y/n): ";
    cin >> inputHuruf;

    dapatHuruf = (inputHuruf == 'y' || inputHuruf == 'Y');

    // Update saldo profil
    p->info.coins += koinDapat;
    p->info.keys += kunciDapat;

    if (skorLari > p->info.highScore) {
        p->info.highScore = skorLari;
        cout << ">> NEW HIGH SCORE: " << p->info.highScore << "!\n";
    }

    // Update progres semua misi sederajat & dequeue yang terpenuhi lebih dulu
    MissionNode* curr = MQ.head;
    while (curr != nullptr) {
        MissionNode* nextNode = curr->next;

        if (curr->jenisMisi == "Score") {
            if (skorLari > curr->currentProgress) {
                curr->currentProgress = skorLari;
            }
        } else if (curr->jenisMisi == "Coin") {
            curr->currentProgress += koinDapat;
        } else if (curr->jenisMisi == "Key") {
            curr->currentProgress += kunciDapat;
        }

        if (curr->currentProgress >= curr->targetProgress) {
            curr->isCompleted = true;
            cout << ">> [MISI SELESAI] '" << curr->deskripsi << "' telah terpenuhi dan di-dequeue!\n";
            cout << ">> Reward +" << curr->jumlahReward << " " << curr->tipeReward << " ditambahkan ke Profil!\n";
            if (curr->tipeReward == "Coin") p->info.coins += curr->jumlahReward;
            else p->info.keys += curr->jumlahReward;

            dequeueCompletedMission(MQ, curr);
        }
        curr = nextNode;
    }

    // Update Stack Word Hunt (Hanya Push jika ditemukan)
    if (dapatHuruf) {
        if (!isStackFull(WS)) {
            char hurufBaru = WS.targetKata[WS.top + 1];
            pushHuruf(WS, hurufBaru);
            cout << ">> Huruf '" << hurufBaru << "' berhasil ditambahkan (Push) ke Stack Word Hunt!\n";
            if (isStackFull(WS)) {
                cout << ">> [SELAMAT] Word Hunt '" << WS.targetKata << "' LENGKAP! Reward +"
                     << WS.jumlahReward << " " << WS.tipeReward << " diterima!\n";
                if (WS.tipeReward == "Coin") p->info.coins += WS.jumlahReward;
                else p->info.keys += WS.jumlahReward;
            }
        } else {
            cout << ">> Stack Word Hunt sudah penuh (kata sudah lengkap).\n";
        }
    } else {
        cout << ">> Tidak ada huruf Word Hunt yang ditemukan pada sesi lari ini (Stack tetap).\n";
    }
}

void printProfilAktif(ProfilNode* p) {
    if (p == nullptr) return;
    cout << "\n========================================\n";
    cout << "         PROFIL PEMAIN (SLL)\n";
    cout << "========================================\n";
    cout << "Username         : " << p->info.username << "\n";
    cout << "Nationality      : " << p->info.nationality << "\n";
    cout << "High Score       : " << p->info.highScore << "\n";
    cout << "Characters       : " << p->info.totalCharacters << "\n";
    cout << "Boards           : " << p->info.totalBoards << "\n";
    cout << "Kunci (Keys)     : " << p->info.keys << "\n";
    cout << "Koin (Coins)     : " << p->info.coins << "\n";
    cout << "----------------------------------------\n";
    cout << "Active Character : " << p->info.activeCharacter << " (" << p->info.activeCharSkin << ")\n";
    cout << "Active Board     : " << p->info.activeBoard << " (" << p->info.activeBoardSkin << ")\n";
    cout << "========================================\n";
}
