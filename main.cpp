#include "STD.h"

int main() {
    ProfilList listProfil;
    initProfilList(listProfil);
    setupDataAwal(listProfil);

    int pilihLogin = -1;
    while (pilihLogin != 0) {
        cout << "\n========================================\n";
        cout << "     SUBWAY SURFERS - PILIH AKUN\n";
        cout << "========================================\n";
        cout << "1. Masuk sebagai user1\n";
        cout << "2. Masuk sebagai user2\n";
        cout << "0. Keluar Program\n";
        cout << "Pilihan: ";
        cin >> pilihLogin;

        ProfilNode* activePlayer = nullptr;
        if (pilihLogin == 1) {
            activePlayer = searchProfil(listProfil, "user1");
        } else if (pilihLogin == 2) {
            activePlayer = searchProfil(listProfil, "user2");
        } else if (pilihLogin == 0) {
            break;
        }

        if (activePlayer != nullptr) {
            cout << ">> Berhasil login sebagai " << activePlayer->info.username << "!\n";
            int menuUtama = -1;
            while (menuUtama != 5) {
                cout << "\n========================================\n";
                cout << "     SUBWAY SURFERS - CONSOLE SIM\n";
                cout << "     Player: " << activePlayer->info.username << "\n";
                cout << "========================================\n";
                cout << "1. Play (Simulasi Lari)\n";
                cout << "2. Me (Karakter & Board)\n";
                cout << "3. Mission (Daily Mission & Word Hunt)\n";
                cout << "4. Profil\n";
                cout << "5. Logout\n";
                cout << "Pilihan: ";
                cin >> menuUtama;

                if (menuUtama == 1) {
                    simulasiLari(activePlayer);
                } else if (menuUtama == 2) {
                    menuMe(activePlayer);
                } else if (menuUtama == 3) {
                    menuMission(activePlayer);
                } else if (menuUtama == 4) {
                    printProfilAktif(activePlayer);
                } else if (menuUtama == 5) {
                    cout << ">> Logout dari " << activePlayer->info.username << "...\n";
                }
            }
        }
    }

    cout << "Terima kasih telah bermain!\n";
    return 0;
}
