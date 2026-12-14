#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <cstdint>
using namespace std;

const int TOTAL_SOAL = 30;
const int MAKS_SESI = 10;
const int MAKS_DATA = 100;

struct Soal {
    string pertanyaan;
    string opsi[4];
    char kunci;
};

struct Peserta {
    string nama;
    int skor;
    int kategori;
};

Soal bankSoal[TOTAL_SOAL] = {
    {"Perangkat keras komputer yang berfungsi sebagai \"otak\" untuk memproses semua instruksi dan perhitungan adalah ...",
        {"RAM", "Hard Disk", "CPU", "GPU"}, 'C'},
    {"Manakah di antara berikut ini yang termasuk sistem operasi bersifat open-source?",
        {"Windows 11", "macOS", "Linux Ubuntu", "iOS"}, 'C'},
    {"Dalam jaringan komputer, apa kepanjangan dari IP pada istilah IP Address?",
        {"Internet Protocol", "Internal Process", "Information Provider", "Integrated Port"}, 'A'},
    {"Bahasa markup standar yang digunakan untuk membuat struktur halaman web adalah ...",
        {"Python", "HTML", "C++", "SQL"}, 'B'},
    {"Jenis memori komputer yang bersifat volatile (data hilang jika listrik terputus) adalah ...",
        {"SSD", "ROM", "Flashdisk", "RAM"}, 'D'},
    {"Serangan siber dengan menyamar sebagai pihak tepercaya untuk mencuri data sensitif disebut ...",
        {"DDoS", "Phishing", "Ransomware", "Brute Force"}, 'B'},
    {"Teknologi nirkabel jarak pendek untuk menghubungkan earphone ke ponsel adalah ...",
        {"NFC", "Wi-Fi", "Bluetooth", "Infrared"}, 'C'},
    {"Di C++, tipe data yang paling tepat untuk menyimpan nilai pecahan atau desimal adalah ...",
        {"int", "char", "bool", "double"}, 'D'},
    {"Berapa jumlah bit dalam 1 Byte?",
        {"4 bit", "8 bit", "16 bit", "32 bit"}, 'B'},
    {"Protokol keamanan yang membuat alamat situs web diawali https:// adalah ...",
        {"FTP", "SMTP", "SSL/TLS", "DHCP"}, 'C'},
    {"Komponen yang mengolah data grafis dan tampilan visual pada layar monitor adalah ...",
        {"Motherboard", "Power Supply", "GPU (VGA)", "Sound Card"}, 'C'},
    {"Platform penyimpanan awan (cloud storage) yang dikembangkan oleh Google adalah ...",
        {"OneDrive", "iCloud", "Dropbox", "Google Drive"}, 'D'},
    {"Perintah Git untuk mengunduh perubahan terbaru dari repositori remote ke lokal adalah ...",
        {"git push", "git pull", "git commit", "git init"}, 'B'},
    {"Teknologi AI yang berfokus pada kemampuan komputer memahami dan menghasilkan bahasa manusia disebut ...",
        {"Computer Vision", "Natural Language Processing (NLP)", "Robotics", "Internet of Things (IoT)"}, 'B'},
    {"Sistem bilangan yang hanya menggunakan angka 0 dan 1 dalam komputasi digital disebut ...",
        {"Desimal", "Oktal", "Heksadesimal", "Biner"}, 'D'},
    {"Apa nama selat yang memisahkan Pulau Jawa dan Pulau Sumatra?",
        {"Selat Bali", "Selat Malaka", "Selat Sunda", "Selat Makassar"}, 'C'},
    {"Planet terbesar di tata surya kita adalah ...",
        {"Saturnus", "Jupiter", "Uranus", "Neptunus"}, 'B'},
    {"Negara manakah yang memiliki julukan \"Negeri Gajah Putih\"?",
        {"Vietnam", "Kamboja", "Laos", "Thailand"}, 'D'},
    {"Siapakah penemu bola lampu pijar yang paling dikenal dalam sejarah?",
        {"Nikola Tesla", "Alexander Graham Bell", "Thomas Alva Edison", "Albert Einstein"}, 'C'},
    {"Apa nama mata uang resmi negara Korea Selatan?",
        {"Yen", "Yuan", "Won", "Baht"}, 'C'},
    {"Unsur kimia dengan lambang O pada tabel periodik adalah ...",
        {"Osmium", "Oksigen", "Emas", "Oganesson"}, 'B'},
    {"Benua terkecil di dunia berdasarkan luas wilayahnya adalah ...",
        {"Eropa", "Antartika", "Australia", "Amerika Selatan"}, 'C'},
    {"Organ tubuh yang berfungsi utama menyaring darah dan menghasilkan urine adalah ...",
        {"Hati", "Paru-paru", "Jantung", "Ginjal"}, 'D'},
    {"Siapakah pelukis asal Italia yang menciptakan karya Mona Lisa?",
        {"Vincent van Gogh", "Pablo Picasso", "Leonardo da Vinci", "Michelangelo"}, 'C'},
    {"Gas yang paling banyak menyusun atmosfer Bumi (sekitar 78%) adalah ...",
        {"Oksigen", "Karbon dioksida", "Nitrogen", "Hidrogen"}, 'C'},
    {"Deret angka: 2, 6, 12, 20, 30, ... Angka berikutnya adalah ...",
        {"38", "40", "42", "44"}, 'C'},
    {"Semua mahasiswa Informatika pandai membuat program. Budi mahasiswa Informatika. Kesimpulannya ...",
        {"Budi tidak suka membuat program", "Budi pandai membuat program",
         "Sebagian mahasiswa Informatika tidak pandai membuat program", "Hanya Budi yang pandai membuat program"}, 'B'},
    {"Diskon 20% untuk tas seharga Rp250.000. Harga yang harus dibayar setelah diskon adalah ...",
        {"Rp180.000", "Rp200.000", "Rp210.000", "Rp230.000"}, 'B'},
    {"Jika 5 mesin butuh 5 menit untuk membuat 5 barang, berapa menit yang dibutuhkan 100 mesin untuk membuat 100 barang?",
        {"100 menit", "50 menit", "20 menit", "5 menit"}, 'D'},
    {"Dalam ruangan ada 4 orang. Jika semua saling berjabat tangan tepat satu kali, total jabat tangan adalah ...",
        {"4", "6", "8", "12"}, 'B'}
};

uint32_t benihAcak = 1;

int acak(int batas) {
    benihAcak = benihAcak * 1103515245u + 12345u;
    return (benihAcak / 65536u) % batas;
}

void tukarInt(int *a, int *b) {
    int sementara = *a;
    *a = *b;
    *b = sementara;
}

void tukarPeserta(Peserta *a, Peserta *b) {
    Peserta sementara = *a;
    *a = *b;
    *b = sementara;
}

void tambahBenar(int *jumlahBenar) {
    *jumlahBenar = *jumlahBenar + 1;
}

void ambilRentang(int kategori, int *awal, int *jumlah) {
    switch (kategori) {
        case 1: *awal = 0;  *jumlah = 15; break;
        case 2: *awal = 15; *jumlah = 10; break;
        case 3: *awal = 25; *jumlah = 5;  break;
        default: *awal = 0; *jumlah = TOTAL_SOAL;
    }
}

string namaKategori(int kategori) {
    if (kategori == 1) {
        return "Teknologi";
    } else if (kategori == 2) {
        return "Pengetahuan Umum";
    } else if (kategori == 3) {
        return "Logika Matematika";
    } else {
        return "Campuran";
    }
}

int jumlahRekursif(int data[], int n) {
    if (n == 0) {
        return 0;
    }
    return data[n - 1] + jumlahRekursif(data, n - 1);
}

void acakUrutan(int urutan[], int awal, int jumlah) {
    for (int i = 0; i < jumlah; i++) {
        urutan[i] = awal + i;
    }
    for (int i = jumlah - 1; i > 0; i--) {
        int j = acak(i + 1);
        tukarInt(&urutan[i], &urutan[j]);
    }
}

int bacaAngka(int batas) {
    string masukan;
    while (true) {
        if (!getline(cin, masukan)) {
            return batas;
        }
        if (masukan.length() > 0) {
            char c = masukan[0];
            if (c >= '1' && c <= '0' + batas) {
                return c - '0';
            }
        }
        cout << "Pilihan tidak valid, ulangi: ";
    }
}

char bacaPilihan() {
    string masukan;
    while (true) {
        cout << "Jawabanmu (A/B/C/D): ";
        if (!getline(cin, masukan)) {
            return 'A';
        }
        if (masukan.length() > 0) {
            char c = masukan[0];
            if (c >= 'a' && c <= 'd') {
                c = c - 32;
            }
            if (c >= 'A' && c <= 'D') {
                return c;
            }
        }
        cout << "Pilihan tidak valid, ulangi.\n";
    }
}

void tampilkanSoal(const Soal &s, int nomor, int total) {
    cout << "\nSoal " << nomor << " dari " << total << "\n";
    cout << s.pertanyaan << "\n";
    for (int i = 0; i < 4; i++) {
        char huruf = 'A' + i;
        cout << "  " << huruf << ". " << s.opsi[i] << "\n";
    }
}

string predikat(int skor) {
    if (skor == 100) {
        return "Luar biasa! Sempurna!";
    } else if (skor >= 60) {
        return "Bagus, pertahankan!";
    } else if (skor >= 40) {
        return "Cukup, ayo belajar lagi.";
    } else {
        return "Perlu belajar lebih giat.";
    }
}

void simpanSkor(string nama, int skor, int kategori) {
    for (int i = 0; i < (int)nama.length(); i++) {
        if (nama[i] == ' ') {
            nama[i] = '_';
        }
    }
    ofstream file("skor.txt", ios::app);
    if (file.is_open()) {
        file << nama << " " << skor << " " << kategori << "\n";
        file.close();
    } else {
        cout << "Gagal menyimpan skor.\n";
    }
}

void tampilkanPapanSkor() {
    ifstream file("skor.txt");
    if (!file.is_open()) {
        cout << "\nBelum ada data skor. Mainkan kuis dulu!\n";
        return;
    }

    Peserta data[MAKS_DATA];
    int jumlah = 0;
    while (jumlah < MAKS_DATA &&
           file >> data[jumlah].nama >> data[jumlah].skor >> data[jumlah].kategori) {
        jumlah++;
    }
    file.close();

    for (int i = 0; i < jumlah - 1; i++) {
        for (int j = 0; j < jumlah - 1 - i; j++) {
            if (data[j].skor < data[j + 1].skor) {
                tukarPeserta(&data[j], &data[j + 1]);
            }
        }
    }

    cout << "\n=== PAPAN SKOR TERTINGGI ===\n";
    int tampil = jumlah;
    if (tampil > 5) {
        tampil = 5;
    }
    for (int i = 0; i < tampil; i++) {
        cout << (i + 1) << ". " << data[i].nama << " - " << data[i].skor
             << " (" << namaKategori(data[i].kategori) << ")\n";
    }
}

void mainKuis() {
    cout << "\nPilih kategori:\n";
    cout << "1. Teknologi (15 soal)\n";
    cout << "2. Pengetahuan Umum (10 soal)\n";
    cout << "3. Logika Matematika (5 soal)\n";
    cout << "4. Campuran (30 soal)\n";
    cout << "Pilihan (1-4): ";
    int kategori = bacaAngka(4);

    string nama;
    cout << "Masukkan nama kamu: ";
    getline(cin, nama);
    if (nama.length() == 0) {
        nama = "Anonim";
    }

    int awal = 0, jumlah = 0;
    ambilRentang(kategori, &awal, &jumlah);

    int sesi = jumlah;
    if (sesi > MAKS_SESI) {
        sesi = MAKS_SESI;
    }

    benihAcak = (uint32_t)time(0);
    int urutan[TOTAL_SOAL];
    acakUrutan(urutan, awal, jumlah);

    int poinSoal = 100 / sesi;
    int poin[MAKS_SESI];
    int jumlahBenar = 0;

    for (int i = 0; i < sesi; i++) {
        Soal s = bankSoal[urutan[i]];
        tampilkanSoal(s, i + 1, sesi);
        char jawab = bacaPilihan();

        if (jawab == s.kunci) {
            cout << ">> BENAR! +" << poinSoal << " poin\n";
            poin[i] = poinSoal;
            tambahBenar(&jumlahBenar);
        } else {
            cout << ">> SALAH. Jawaban benar: " << s.kunci << "\n";
            poin[i] = 0;
        }
    }

    int skorAkhir = jumlahRekursif(poin, sesi);

    cout << "\n=== HASIL KUIS ===\n";
    cout << "Nama     : " << nama << "\n";
    cout << "Kategori : " << namaKategori(kategori) << "\n";
    cout << "Benar    : " << jumlahBenar << " dari " << sesi << "\n";
    cout << "Skor     : " << skorAkhir << "\n";
    cout << "Nilai    : " << predikat(skorAkhir) << "\n";

    simpanSkor(nama, skorAkhir, kategori);
}

void caraMain() {
    cout << "\n=== CARA MAIN ===\n";
    cout << "1. Pilih kategori, soal diacak otomatis (maks. 10 soal).\n";
    cout << "2. Jawab dengan mengetik huruf A, B, C, atau D.\n";
    cout << "3. Skor maksimal 100, dibagi rata ke setiap soal.\n";
    cout << "4. Skor tersimpan di skor.txt dan muncul di Papan Skor.\n";
}

int main() {
    int pilihan = 0;

    do {
        cout << "\n=============================\n";
        cout << "      KUIS INFORMATIKA\n";
        cout << "=============================\n";
        cout << "1. Mulai Kuis\n";
        cout << "2. Papan Skor\n";
        cout << "3. Cara Main\n";
        cout << "4. Keluar\n";
        cout << "Pilih menu (1-4): ";
        pilihan = bacaAngka(4);

        switch (pilihan) {
            case 1: mainKuis(); break;
            case 2: tampilkanPapanSkor(); break;
            case 3: caraMain(); break;
            case 4: cout << "\nTerima kasih sudah bermain!\n"; break;
        }
    } while (pilihan != 4);

    return 0;
}