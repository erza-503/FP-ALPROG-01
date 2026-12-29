#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>
#include <mmsystem.h>
#include <conio.h>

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

void restartLagu() {
    mciSendStringA("seek lagu to start", NULL, 0, NULL);
    mciSendStringA("play lagu", NULL, 0, NULL);
}
// Fungsi untuk menghentikan MP3
void stopLagu() {
    mciSendStringA("stop lagu", NULL, 0, NULL);
    mciSendStringA("close lagu", NULL, 0, NULL);
}

// Fungsi untuk mengecek apakah lagu sudah selesai diputar
bool apakahLaguSelesai() {
    char status[128] = "";
    mciSendStringA("status lagu mode", status, sizeof(status), NULL);
    return string(status) == "stopped";
}


// Fungsi kontrol pemutaran yang sama untuk Putar Lagu & Playlist
// Mengembalikan teks: "next" (lagu berikutnya), "prev" (lagu sebelumnya), atau "stop" (berhenti)
string kontrolPemutaran() {
    cout << endl;
    cout << "Kontrol (tekan angka langsung tanpa Enter):" << endl;
    cout << "[1] Pause | [2] Lanjut | [3] Restart | [4] Prev Lagu | [5] Next Lagu | [6] Stop & Kembali" << endl;

    while (true) {
        // Jika lagu sudah selesai, otomatis lanjut ke lagu berikutnya
        if (apakahLaguSelesai()) {
            stopLagu();
            return "next";
        }

        // Cek apakah ada tombol keyboard yang ditekan
        if (_kbhit()) {
            char tombol = _getch();

            if (tombol == '1') {
                pauseLagu();
                cout << "Lagu dijeda." << endl;
            } else if (tombol == '2') {
                lanjutLagu();
                cout << "Lagu dilanjutkan." << endl;
            } else if (tombol == '3') {
                restartLagu();
                cout << "Lagu diulang dari awal." << endl;
            } else if (tombol == '4') {
                stopLagu();
                return "prev";
            } else if (tombol == '5') {
                stopLagu();
                return "next";
            } else if (tombol == '6') {
                stopLagu();
                cout << "Lagu dihentikan." << endl;
                return "stop";
            }
        }

        Sleep(100); // Jeda 0.1 detik agar tidak memberatkan komputer
    }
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

    daftarLagu[1].judul = "2112";
    daftarLagu[1].artis = "Reality Club";
    daftarLagu[1].fileMp3 = "songs/2112 - Reality Club (Official Lyric Video).mp3";
    daftarLagu[1].fileLirik = "songs/2112.txt";

    daftarLagu[2].judul = "Merry Christmas, Please Don't Call";
    daftarLagu[2].artis = "Bleachers";
    daftarLagu[2].fileMp3 = "songs/Bleachers - Merry Christmas, Please Don't Call (Official Music Video).mp3";
    daftarLagu[2].fileLirik = "songs/merry_christmas_please_dont_call.txt";

    daftarLagu[3].judul = "Tek It (Sped Up)";
    daftarLagu[3].artis = "Cafune";
    daftarLagu[3].fileMp3 = "songs/Cafuné - Tek It (Sped Up) (LYRICS) I watch the moon [TikTok Song].mp3";
    daftarLagu[3].fileLirik = "songs/tek_it.txt";

    daftarLagu[4].judul = "Man I Need";
    daftarLagu[4].artis = "Olivia Dean";
    daftarLagu[4].fileMp3 = "songs/Olivia Dean - Man I Need.mp3";
    daftarLagu[4].fileLirik = "songs/man_i_need.txt";

    daftarLagu[5].judul = "Best Friend";
    daftarLagu[5].artis = "Rex Orange County";
    daftarLagu[5].fileMp3 = "songs/Rex Orange County - Best Friend (Official Audio).mp3";
    daftarLagu[5].fileLirik = "songs/best_friend.txt";

    daftarLagu[6].judul = "Line Without a Hook";
    daftarLagu[6].artis = "Ricky Montgomery";
    daftarLagu[6].fileMp3 = "songs/Ricky Montgomery - Line Without a Hook (Official Lyric Video).mp3";
    daftarLagu[6].fileLirik = "songs/line_without_a_hook.txt";

    daftarLagu[7].judul = "Pasilyo";
    daftarLagu[7].artis = "SunKissed Lola";
    daftarLagu[7].fileMp3 = "songs/SunKissed Lola - Pasilyo (Official Lyric Video).mp3";
    daftarLagu[7].fileLirik = "songs/pasilyo.txt";

    daftarLagu[8].judul = "About You";
    daftarLagu[8].artis = "The 1975";
    daftarLagu[8].fileMp3 = "songs/The 1975 - About You (Official).mp3";
    daftarLagu[8].fileLirik = "songs/about_you.txt";

    daftarLagu[9].judul = "Be My Baby";
    daftarLagu[9].artis = "The Ronettes";
    daftarLagu[9].fileMp3 = "songs/The Ronettes - Be My Baby (Official Audio).mp3";
    daftarLagu[9].fileLirik = "songs/be_my_baby.txt";

    // Pengelompokan 2 Playlist (menyimpan indeks lagu dari daftarLagu)
    string namaPlaylist1 = "Hits Dude";
    int playlist1[5] = {0, 1, 5, 3, 7};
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
        cout << "--- DAFTAR LAGU ---" << endl;
        for (int i = 0; i < jumlahLagu; i++) {
            cout << i + 1 << ". " << daftarLagu[i].judul << " - " << daftarLagu[i].artis << endl;
        }
        cout << endl;
        cout << "--- PLAYLIST ---" << endl;
        cout << "11. " << namaPlaylist1 << " (" << jumlahPlaylist1 << " lagu)" << endl;
        cout << "12. " << namaPlaylist2 << " (" << jumlahPlaylist2 << " lagu)" << endl;
        cout << endl;
        cout << "0. Keluar" << endl;
        cout << "====================================" << endl;
        cout << "Pilih nomor (1-12): ";
        cin >> pilihMenu;

        // MODE 1: PUTAR LAGU (nomor 1 sampai 10)
        if (pilihMenu >= 1 && pilihMenu <= jumlahLagu) {
            int posisi = pilihMenu - 1;

            while (posisi < jumlahLagu) {
                system("cls");
                cout << "====================================" << endl;
                cout << "Lagu  : (" << posisi + 1 << "/" << jumlahLagu << ")" << endl;
                cout << "Judul : " << daftarLagu[posisi].judul << endl;
                cout << "Artis : " << daftarLagu[posisi].artis << endl;
                cout << "====================================" << endl;

                putarLagu(daftarLagu[posisi].fileMp3);
                tampilkanLirik(daftarLagu[posisi].fileLirik);

                string aksi = kontrolPemutaran();

                if (aksi == "stop") {
                    break; // Keluar dan kembali ke menu utama
                } else if (aksi == "prev") {
                    if (posisi > 0) {
                        posisi = posisi - 1; // Pindah ke lagu sebelumnya
                    }
                } else if (aksi == "next") {
                    posisi = posisi + 1; // Pindah ke lagu berikutnya
                }
            }
        }
        // MODE 2: PUTAR PLAYLIST (nomor 11 atau 12)
        else if (pilihMenu == 11 || pilihMenu == 12) {
            string namaAktif;
            int isiAktif[5];
            int jumlahAktif;

            // Salin data playlist yang dipilih
            if (pilihMenu == 11) {
                namaAktif = namaPlaylist1;
                jumlahAktif = jumlahPlaylist1;
                for (int k = 0; k < jumlahAktif; k++) {
                    isiAktif[k] = playlist1[k];
                }
            } else {
                namaAktif = namaPlaylist2;
                jumlahAktif = jumlahPlaylist2;
                for (int k = 0; k < jumlahAktif; k++) {
                    isiAktif[k] = playlist2[k];
                }
            }

            int posisi = 0;
            while (posisi < jumlahAktif) {
                int indexLagu = isiAktif[posisi];

                system("cls");
                cout << "====================================" << endl;
                cout << "Playlist : " << namaAktif << " (" << posisi + 1 << "/" << jumlahAktif << ")" << endl;
                cout << "Judul    : " << daftarLagu[indexLagu].judul << endl;
                cout << "Artis    : " << daftarLagu[indexLagu].artis << endl;
                cout << "====================================" << endl;

                putarLagu(daftarLagu[indexLagu].fileMp3);
                tampilkanLirik(daftarLagu[indexLagu].fileLirik);

                // Tampilkan daftar lagu dalam playlist di bawah lirik
                cout << endl;
                cout << "====================================" << endl;
                cout << "Antrean Playlist:" << endl;
                for (int j = 0; j < jumlahAktif; j++) {
                    int nomorLagu = isiAktif[j];
                    if (j == posisi) {
                        cout << ">> " << j + 1 << ". " << daftarLagu[nomorLagu].judul
                             << " - " << daftarLagu[nomorLagu].artis << " [Sedang Diputar]" << endl;
                    } else {
                        cout << "   " << j + 1 << ". " << daftarLagu[nomorLagu].judul
                             << " - " << daftarLagu[nomorLagu].artis << endl;
                    }
                }
                cout << "====================================" << endl;

                string aksi = kontrolPemutaran();

                if (aksi == "stop") {
                    break; // Keluar dan kembali ke menu utama
                } else if (aksi == "prev") {
                    if (posisi > 0) {
                        posisi = posisi - 1; // Pindah ke lagu sebelumnya
                    }
                } else if (aksi == "next") {
                    posisi = posisi + 1; // Pindah ke lagu berikutnya
                }
            }
        }
        else if (pilihMenu == 0) {
            cout << "Terima kasih telah menggunakan FP-ALPROG-01 Spotify!" << endl;
        }
        else {
            cout << "Pilihan tidak valid!" << endl;
            system("pause");
        }

    } while (pilihMenu != 0);

    return 0;
}
