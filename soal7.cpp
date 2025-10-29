#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

struct Karyawan {
    string nama;
    int umur;
    string nik;
    string jabatan;
};

// ==================== BACA DATA ====================
void bacaData(Karyawan kar[], int jumlahMaks, int &count) { 
    // &count = parameter referensi, nilainya bisa diubah dari dalam fungsi
    ifstream file("kar.txt");
    if (!file) {
        cout << "File gagal dibuka!\n";
        count = 0;
        return; // keluar dari fungsi
    }

    string line;
    count = 0; // mulai dari nol
    while (getline(file, line) && count < jumlahMaks) {
        stringstream ss(line);
        ss >> kar[count].nama >> kar[count].umur >> kar[count].nik >> kar[count].jabatan;
        count++;
    }
    file.close();
}

// ==================== TULIS DATA KE FILE ====================
void tulisData(Karyawan kar[], int jumlah) {
    ofstream file("kar.txt");
    for (int i = 0; i < jumlah; i++) {
        file << kar[i].nama << " " << kar[i].umur << " " << kar[i].nik << " " << kar[i].jabatan << endl;
    }
    file.close();
}

// ==================== PROGRAM UTAMA ====================
int main() {
    const int jumlahKar = 100;
    Karyawan kar[jumlahKar];
    int count = 0;
    char operation;
    char ulang;

    do {
        cout << "\n=== Program Manajemen Data Karyawan ===\n";
        cout << "1. Menampilkan semua data karyawan\n";
        cout << "2. Menambahkan karyawan baru\n";
        cout << "3. Mengedit data karyawan berdasarkan NIK\n";
        cout << "4. Menghapus karyawan berdasarkan NIK\n";
        cout << "Pilih operasi (1-4): ";
        cin >> operation;
        cin.ignore();

        switch (operation) {
        // ==================== TAMPILKAN DATA ====================
        case '1': {
            bacaData(kar, jumlahKar, count);

            if (count == 0) {
                cout << "\nBelum ada data karyawan.\n";
            } else {
                cout << "\n=== Daftar Data Karyawan ===\n";
                for (int i = 0; i < count; i++) {
                    cout << "Karyawan " << i + 1 << ":\n";
                    cout << "Nama    : " << kar[i].nama << endl;
                    cout << "Umur    : " << kar[i].umur << endl;
                    cout << "NIK     : " << kar[i].nik << endl;
                    cout << "Jabatan : " << kar[i].jabatan << endl;
                    cout << "-----------------------------\n";
                }
            }
            system("pause");
            break;
        }

        // ==================== TAMBAH DATA ====================
        case '2': {
            ofstream file("kar.txt", ios::app);
            if (!file) {
                cerr << "Tidak dapat membuka file untuk menulis!\n";
                break;
            }

            Karyawan baru;
            cout << "Masukkan nama karyawan: ";
            getline(cin, baru.nama);
            cout << "Masukkan umur: ";
            cin >> baru.umur;
            cin.ignore();
            cout << "Masukkan NIK: ";
            getline(cin, baru.nik);
            cout << "Masukkan jabatan: ";
            getline(cin, baru.jabatan);

            file << baru.nama << " " << baru.umur << " " << baru.nik << " " << baru.jabatan << endl;
            file.close();

            cout << "\n✅ Data karyawan baru berhasil ditambahkan!\n";
            system("pause");
            break;
        }

        // ==================== EDIT DATA ====================
        case '3': {
            bacaData(kar, jumlahKar, count);
            if (count == 0) {
                cout << "\nTidak ada data untuk diedit.\n";
                break;
            }

            string nikEdit;
            cout << "Masukkan NIK karyawan yang ingin diedit: ";
            getline(cin, nikEdit);

            bool ditemukan = false;
            for (int i = 0; i < count; i++) {
                if (kar[i].nik == nikEdit) {
                    ditemukan = true;
                    cout << "\nData ditemukan!\n";
                    cout << "Nama lama    : " << kar[i].nama << endl;
                    cout << "Umur lama    : " << kar[i].umur << endl;
                    cout << "Jabatan lama : " << kar[i].jabatan << endl;

                    cout << "\nMasukkan data baru:\n";
                    cout << "Nama baru: ";
                    getline(cin, kar[i].nama);
                    cout << "Umur baru: ";
                    cin >> kar[i].umur;
                    cin.ignore();
                    cout << "Jabatan baru: ";
                    getline(cin, kar[i].jabatan);

                    tulisData(kar, count);
                    cout << "\n✅ Data berhasil diperbarui!\n";
                    system("pause");
                    break;
                }
            }

            if (!ditemukan) {
                cout << "\n❌ Karyawan dengan NIK " << nikEdit << " tidak ditemukan.\n";
            }
            break;
        }

        // ==================== HAPUS DATA ====================
        case '4': {
            bacaData(kar, jumlahKar, count);
            if (count == 0) {
                cout << "\nTidak ada data untuk dihapus.\n";
                break;
            }

            string nikHapus;
            cout << "Masukkan NIK karyawan yang ingin dihapus: ";
            getline(cin, nikHapus);

            bool ditemukan = false;
            int indexHapus = -1;
            for (int i = 0; i < count; i++) {
                if (kar[i].nik == nikHapus) {
                    ditemukan = true;
                    indexHapus = i;
                    break;
                }
            }

            if (ditemukan) {
                for (int i = indexHapus; i < count - 1; i++) {
                    kar[i] = kar[i + 1];
                }
                count--;
                tulisData(kar, count);
                cout << "\n✅ Data karyawan dengan NIK " << nikHapus << " berhasil dihapus.\n";
            } else {
                cout << "\n❌ Karyawan dengan NIK tersebut tidak ditemukan.\n";
            }
            system("pause");
            break;
        }

        // ==================== INPUT TIDAK VALID ====================
        default:
            cout << "\n❌ Pilihan tidak valid!\n";
            break;
        }

        cout << "\nApakah ingin melakukan operasi lain? (y/t): ";
        cin >> ulang;
        cin.ignore();

    } while (ulang == 'y' || ulang == 'Y');

    cout << "\nTerima kasih! Program selesai.\n";
    return 0;
}
