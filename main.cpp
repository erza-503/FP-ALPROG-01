#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>
#include <mmsystem.h>

using namespace std;

// Struct untuk menyimpan data 1 lagu
struct Lagu {
    string judul;
    string artis;
    string fileMp3;
    string fileLirik;
};

// Fungsi untuk memutar MP3
void putarLagu(string pathMp3) {
    string perintah = "open \"" + pathMp3 + "\" type mpegvideo alias lagu";
    mciSendStringA(perintah.c_str(), NULL, 0, NULL);
    mciSendStringA("play lagu", NULL, 0, NULL);
}

// Fungsi untuk pause MP3
void pauseLagu() {
    mciSendStringA("pause lagu", NULL, 0, NULL);
}

// Fungsi untuk melanjutkan MP3
void lanjutLagu() {
    mciSendStringA("resume lagu", NULL, 0, NULL);
}

// Fungsi untuk menghentikan MP3
void stopLagu() {
    mciSendStringA("stop lagu", NULL, 0, NULL);
    mciSendStringA("close lagu", NULL, 0, NULL);
}

// Fungsi untuk membaca dan menampilkan seluruh lirik dari file .txt
void tampilkanLirik(string pathLirik) {
    ifstream file(pathLirik);
    string baris;

    if (!file.is_open()) {
        cout << "Lirik tidak ditemukan." << endl;
        return;
    }

    cout << endl;
    cout << "--- LIRIK LAGU ---" << endl;
    while (getline(file, baris)) {
        cout << baris << endl;
    }
    cout << "------------------" << endl;

    file.close();
}

int main() {
    // Daftar 10 lagu menggunakan array biasa (mudah dipahami pemula)
    int jumlahLagu = 10;
    Lagu daftarLagu[10];

    daftarLagu[0].judul = "Cinta dan Rahasia";
    daftarLagu[0].artis = "Yura Yunita ft. Glenn Fredly";
    daftarLagu[0].fileMp3 = "songs/cinta_dan_rahasia.mp3";
    daftarLagu[0].fileLirik = "songs/cinta_dan_rahasia.txt";

    daftarLagu[1].judul = "All I Ever Wanted";
    daftarLagu[1].artis = "Hits Track";
    daftarLagu[1].fileMp3 = "songs/all_i_ever_wanted.mp3";
    daftarLagu[1].fileLirik = "songs/all_i_ever_wanted.txt";

    daftarLagu[2].judul = "Midnight Breeze (Dummy 3)";
    daftarLagu[2].artis = "SoundHelix";
    daftarLagu[2].fileMp3 = "songs/lagu3.mp3";
    daftarLagu[2].fileLirik = "songs/lagu3.txt";

    daftarLagu[3].judul = "Electric Sunset (Dummy 4)";
    daftarLagu[3].artis = "SoundHelix";
    daftarLagu[3].fileMp3 = "songs/lagu4.mp3";
    daftarLagu[3].fileLirik = "songs/lagu4.txt";

    daftarLagu[4].judul = "City Lights (Dummy 5)";
    daftarLagu[4].artis = "SoundHelix";
    daftarLagu[4].fileMp3 = "songs/lagu5.mp3";
    daftarLagu[4].fileLirik = "songs/lagu5.txt";

    daftarLagu[5].judul = "Ocean Drive (Dummy 6)";
    daftarLagu[5].artis = "SoundHelix";
    daftarLagu[5].fileMp3 = "songs/lagu6.mp3";
    daftarLagu[5].fileLirik = "songs/lagu6.txt";

    daftarLagu[6].judul = "Starlight Echo (Dummy 7)";
    daftarLagu[6].artis = "SoundHelix";
    daftarLagu[6].fileMp3 = "songs/lagu7.mp3";
    daftarLagu[6].fileLirik = "songs/lagu7.txt";

    daftarLagu[7].judul = "Golden Hour (Dummy 8)";
    daftarLagu[7].artis = "SoundHelix";
    daftarLagu[7].fileMp3 = "songs/lagu8.mp3";
    daftarLagu[7].fileLirik = "songs/lagu8.txt";

    daftarLagu[8].judul = "Neon Horizon (Dummy 9)";
    daftarLagu[8].artis = "SoundHelix";
    daftarLagu[8].fileMp3 = "songs/lagu9.mp3";
    daftarLagu[8].fileLirik = "songs/lagu9.txt";

    daftarLagu[9].judul = "After Rain (Dummy 10)";
    daftarLagu[9].artis = "SoundHelix";
    daftarLagu[9].fileMp3 = "songs/lagu10.mp3";
    daftarLagu[9].fileLirik = "songs/lagu10.txt";

    // Pengelompokan 2 Playlist (menyimpan indeks lagu dari daftarLagu)
    string namaPlaylist1 = "Hits Dude";
    int playlist1[5] = {0, 1, 2, 3, 4};
    int jumlahPlaylist1 = 5;

    string namaPlaylist2 = "Chill & Night";
    int playlist2[5] = {5, 6, 7, 8, 9};
    int jumlahPlaylist2 = 5;

    int pilihMenu;

    do {
        system("cls");
        cout << "====================================" << endl;
        cout << "       FP-ALPROG-01 SPOTIFY         " << endl;
        cout << "====================================" << endl;
        cout << "1. Putar 1 Lagu" << endl;
        cout << "2. Putar Playlist" << endl;
        cout << "0. Keluar" << endl;
        cout << "====================================" << endl;
        cout << "Pilih menu: ";
        cin >> pilihMenu;

        // MODE 1: PUTAR 1 LAGU SAJA
        if (pilihMenu == 1) {
            system("cls");
            cout << "====================================" << endl;
            cout << "            DAFTAR LAGU             " << endl;
            cout << "====================================" << endl;
            for (int i = 0; i < jumlahLagu; i++) {
                cout << i + 1 << ". " << daftarLagu[i].judul << " - " << daftarLagu[i].artis << endl;
            }
            cout << "0. Kembali" << endl;
            cout << "====================================" << endl;

            int pilihLagu;
            cout << "Pilih nomor lagu: ";
            cin >> pilihLagu;

            if (pilihLagu >= 1 && pilihLagu <= jumlahLagu) {
                int index = pilihLagu - 1;

                system("cls");
                cout << "====================================" << endl;
                cout << "Judul : " << daftarLagu[index].judul << endl;
                cout << "Artis : " << daftarLagu[index].artis << endl;
                cout << "====================================" << endl;

                putarLagu(daftarLagu[index].fileMp3);
                tampilkanLirik(daftarLagu[index].fileLirik);

                int kontrol;
                do {
                    cout << endl;
                    cout << "Kontrol: [1] Pause | [2] Lanjut | [3] Stop & Kembali" << endl;
                    cout << "Pilih: ";
                    cin >> kontrol;

                    if (kontrol == 1) {
                        pauseLagu();
                        cout << "Lagu dijeda." << endl;
                    } else if (kontrol == 2) {
                        lanjutLagu();
                        cout << "Lagu dilanjutkan." << endl;
                    } else if (kontrol == 3) {
                        stopLagu();
                        cout << "Lagu dihentikan." << endl;
                    } else {
                        cout << "Pilihan salah!" << endl;
                    }
                } while (kontrol != 3);
            }
        }
        // MODE 2: PUTAR PLAYLIST
        else if (pilihMenu == 2) {
            system("cls");
            cout << "====================================" << endl;
            cout << "          DAFTAR PLAYLIST           " << endl;
            cout << "====================================" << endl;
            cout << "1. " << namaPlaylist1 << " (" << jumlahPlaylist1 << " lagu)" << endl;
            cout << "2. " << namaPlaylist2 << " (" << jumlahPlaylist2 << " lagu)" << endl;
            cout << "0. Kembali" << endl;
            cout << "====================================" << endl;

            int pilihPL;
            cout << "Pilih nomor playlist: ";
            cin >> pilihPL;

            if (pilihPL == 1 || pilihPL == 2) {
                string namaAktif = (pilihPL == 1) ? namaPlaylist1 : namaPlaylist2;
                int* isiAktif = (pilihPL == 1) ? playlist1 : playlist2;
                int jumlahAktif = (pilihPL == 1) ? jumlahPlaylist1 : jumlahPlaylist2;

                for (int i = 0; i < jumlahAktif; i++) {
                    int index = isiAktif[i];

                    system("cls");
                    cout << "====================================" << endl;
                    cout << "Playlist : " << namaAktif << " (" << i + 1 << "/" << jumlahAktif << ")" << endl;
                    cout << "Judul    : " << daftarLagu[index].judul << endl;
                    cout << "Artis    : " << daftarLagu[index].artis << endl;
                    cout << "====================================" << endl;

                    putarLagu(daftarLagu[index].fileMp3);
                    tampilkanLirik(daftarLagu[index].fileLirik);

                    int kontrol;
                    bool berhentiPlaylist = false;

                    do {
                        cout << endl;
                        cout << "Kontrol: [1] Pause | [2] Lanjut | [3] Next Lagu | [4] Stop Playlist" << endl;
                        cout << "Pilih: ";
                        cin >> kontrol;

                        if (kontrol == 1) {
                            pauseLagu();
                            cout << "Lagu dijeda." << endl;
                        } else if (kontrol == 2) {
                            lanjutLagu();
                            cout << "Lagu dilanjutkan." << endl;
                        } else if (kontrol == 3) {
                            stopLagu();
                        } else if (kontrol == 4) {
                            stopLagu();
                            berhentiPlaylist = true;
                        } else {
                            cout << "Pilihan salah!" << endl;
                        }
                    } while (kontrol != 3 && kontrol != 4);

                    if (berhentiPlaylist) {
                        break;
                    }
                }
            }
        }
        else if (pilihMenu == 0) {
            cout << "Terima kasih telah menggunakan FP-ALPROG-01 Spotify!" << endl;
        }
        else {
            cout << "Menu tidak valid!" << endl;
            system("pause");
        }

    } while (pilihMenu != 0);

    return 0;
}
