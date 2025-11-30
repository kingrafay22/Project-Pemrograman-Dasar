#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <ctime>
#include <limits>

using namespace std;

struct Playstation {
    int id;
    string nama;
    string tipe;
    double hargaPerHari;
    bool tersedia;
};

struct Transaksi {
    int idTransaksi;
    int idPS;
    string namaPenyewa;
    int hariSewa;
    double totalHarga;
    string tanggal;
};

vector<Playstation> daftarPlaystation;
vector<Transaksi> daftarTransaksi;
int nextIdTransaksi = 1;

void initPlaystation() {
    daftarPlaystation.clear();
    daftarPlaystation.push_back({1, "PS5 Pro", "PS5", 100000.0, true});
    daftarPlaystation.push_back({2, "PS5 Slim", "PS5", 70000.0, true});
    daftarPlaystation.push_back({3, "PS4 Slim", "PS4", 40000.0, true});
    daftarPlaystation.push_back({4, "PS3 Classic", "PS3", 30000.0, true});
}

string getTanggalNow() {
    time_t now = time(nullptr);
    tm *ltm = localtime(&now);
    return to_string(ltm->tm_mday) + "/" + to_string(ltm->tm_mon + 1) + "/" + to_string(1900 + ltm->tm_year);
}

void tampilkanPSTersedia() {
    cout << "\n=== DAFTAR PLAYSTATION TERSEDIA ===\n";
    cout << left << setw(5) << "ID" << setw(20) << "Nama" << setw(8) << "Tipe" << setw(12) << "Harga/Hari" << setw(10) << "Status" << "\n";
    cout << string(55, '-') << "\n";
    bool ada = false;
    for (const auto &ps : daftarPlaystation) {
        if (ps.tersedia) {
            cout << left << setw(5) << ps.id
                 << setw(20) << ps.nama
                 << setw(8) << ps.tipe
                 << "Rp " << setw(8) << fixed << setprecision(0) << ps.hargaPerHari
                 << setw(10) << "Tersedia" << "\n";
            ada = true;
        }
    }
    if (!ada) cout << "Tidak ada PlayStation tersedia.\n";
}

void tampilkanSemuaPS() {
    cout << "\n=== DAFTAR PLAYSTATION (SEMUA) ===\n";
    cout << left << setw(5) << "ID" << setw(20) << "Nama" << setw(8) << "Tipe" << setw(12) << "Harga/Hari" << setw(10) << "Status" << "\n";
    cout << string(55, '-') << "\n";
    for (const auto &ps : daftarPlaystation) {
        cout << left << setw(5) << ps.id
             << setw(20) << ps.nama
             << setw(8) << ps.tipe
             << "Rp " << setw(8) << fixed << setprecision(0) << ps.hargaPerHari
             << setw(10) << (ps.tersedia ? "Tersedia" : "Disewa") << "\n";
    }
}

void tampilkanRiwayat() {
    cout << "\n=== RIWAYAT TRANSAKSI ===\n";
    if (daftarTransaksi.empty()) {
        cout << "Belum ada transaksi.\n";
        return;
    }
    cout << left << setw(6) << "ID" << setw(6) << "PSID" << setw(20) << "Penyewa" << setw(8) << "Hari" << "Total | Tanggal\n";
    cout << string(70, '-') << "\n";
    for (const auto &t : daftarTransaksi) {
        cout << left << setw(6) << t.idTransaksi
             << setw(6) << t.idPS
             << setw(20) << t.namaPenyewa
             << setw(8) << t.hariSewa
             << "Rp " << fixed << setprecision(0) << t.totalHarga << " | " << t.tanggal << "\n";
    }
}

Playstation* findPSById(int id) {
    for (auto &ps : daftarPlaystation) if (ps.id == id) return &ps;
    return nullptr;
}

// CLASS UNTUK PROSES SEWA PLAYSTATION
class SewaPlaystation {
private:
    int idPS;
    string namaPenyewa;
    int durasiHari;
    Playstation* psPtr;

    bool validasiInput() {
        psPtr = findPSById(idPS);
        if (!psPtr) {
            cout << "PS dengan ID tersebut tidak ditemukan.\n";
            return false;
        }
        if (!psPtr->tersedia) {
            cout << "Maaf, PS ini sedang disewa.\n";
            return false;
        }
        if (durasiHari <= 0) {
            cout << "Durasi tidak valid.\n";
            return false;
        }
        return true;
    }

    double hitungTotal() {
        return durasiHari * psPtr->hargaPerHari;
    }

    void tampilkanRincian(double total) {
        cout << "\nRincian:\n";
        cout << "PS: " << psPtr->nama << " (" << psPtr->tipe << ")\n";
        cout << "Durasi: " << durasiHari << " Hari\n";
        cout << "Total: Rp " << fixed << setprecision(0) << total << "\n";
    }

    bool konfirmasiSewa() {
        cout << "Konfirmasi sewa (y/n): ";
        char konf;
        cin >> konf;
        return (konf == 'y' || konf == 'Y');
    }

    void simpanTransaksi(double total) {
        psPtr->tersedia = false;
        Transaksi t;
        t.idTransaksi = nextIdTransaksi++;
        t.idPS = psPtr->id;
        t.namaPenyewa = namaPenyewa;
        t.hariSewa = durasiHari;
        t.totalHarga = total;
        t.tanggal = getTanggalNow();
        daftarTransaksi.push_back(t);
        cout << "Sewa berhasil. ID Transaksi: " << t.idTransaksi << "\n";
    }

public:
    void prosesSewa() {
        tampilkanPSTersedia();
        
        cout << "\nMasukkan ID PlayStation yang ingin disewa: ";
        if (!(cin >> idPS)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input tidak valid.\n";
            return;
        }
        
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Nama penyewa: ";
        getline(cin, namaPenyewa);
        
        cout << "Durasi sewa berapa Hari??: ";
        if (!(cin >> durasiHari)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Durasi tidak valid.\n";
            return;
        }
        
        if (!validasiInput()) return;
        
        double total = hitungTotal();
        tampilkanRincian(total);
        
        if (konfirmasiSewa()) {
            simpanTransaksi(total);
        } else {
            cout << "Penyewaan dibatalkan.\n";
        }
    }
};

void kembalikanPlaystation() {
    cout << "\nMasukkan ID PlayStation yang dikembalikan: ";
    int id;
    if (!(cin >> id)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Input tidak valid.\n";
        return;
    }
    Playstation* ps = findPSById(id);
    if (!ps) {
        cout << "PS tidak ditemukan.\n";
        return;
    }
    if (ps->tersedia) {
        cout << "PS ini sudah tersedia (tidak dalam penyewaan).\n";
        return;
    }
    ps->tersedia = true;
    cout << "PlayStation " << ps->nama << " berhasil dikembalikan.\n";
}

bool loginAdmin() {
    const string USER = "admin";
    const string PASS = "admin123";
    string u, p;
    cout << "\n== LOGIN ADMIN ==\n";
    cout << "Username: ";
    cin >> u;
    cout << "Password: ";
    cin >> p;
    return (u == USER && p == PASS);
}

void menuAdmin() {
    if (!loginAdmin()) {
        cout << "Login gagal.\n";
        return;
    }
    int pilihan = 0;
    while (pilihan != 5) {
        cout << "\n-- MENU ADMIN (KASIR) --\n";
        cout << "1. Lihat semua PS\n2. Lihat PS tersedia\n3. Proses sewa\n4. Kembalikan PS\n5. Lihat riwayat / Keluar\nPilihan: ";
        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            pilihan = 0;
        }
        switch (pilihan) {
            case 1: tampilkanSemuaPS(); break;
            case 2: tampilkanPSTersedia(); break;
            case 3: {
                SewaPlaystation sewa;
                sewa.prosesSewa();
                break;
            }
            case 4: kembalikanPlaystation(); break;
            case 5: tampilkanRiwayat(); cout << "Keluar menu admin.\n"; break;
            default: if (pilihan!=0) cout << "Pilihan tidak valid.\n";
        }
    }
}

int main() {
    initPlaystation();
    cout << "=== APLIKASI RENTAL PS TIGAER ===\n";
    int pilih = 0;
    while (pilih != 3) {
        cout << "\n1. Login Admin (Kasir)\n2. Lihat PS tersedia (tanpa login)\n3. Keluar\nPilihan: ";
        if (!(cin >> pilih)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            pilih = 0;
        }
        switch (pilih) {
            case 1: menuAdmin(); break;
            case 2: tampilkanPSTersedia(); break;
            case 3: cout << "Terima kasih.\n"; break;
            default: if (pilih!=0) cout << "Pilihan tidak valid.\n";
        }
    }
    return 0;
}