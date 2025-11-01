#include <iostream>
#include <string>
using namespace std;

const int SIZE = 10;

enum SlotState { EMPTY, OCCUPIED, DELETED };

struct Contact {
    string nama;
    string nomorTelepon;
    SlotState state;
};

int hashFunction(string nama) {
    int hash = 0;
    for (int i = 0; i < nama.length(); i++) {
        hash += (int)nama[i];
    }
    return (hash % SIZE + SIZE) % SIZE;
}

void initTable(Contact table[]) {
    for (int i = 0; i < SIZE; i++) {
        table[i].state = EMPTY;
    }
}

bool tambahKontak(Contact table[], string nama, string nomor) {
    int idx = hashFunction(nama);
    int firstDeleted = -1;

    for (int step = 0; step < SIZE; step++) {
        int i = (idx + step) % SIZE;

        if (table[i].state == OCCUPIED) {
            if (table[i].nama == nama) {
                table[i].nomorTelepon = nomor;
                cout << "Kontak berhasil diupdate!\n";
                return true;
            }
        } else if (table[i].state == DELETED) {
            if (firstDeleted == -1) firstDeleted = i;
        } else {
            if (firstDeleted != -1) i = firstDeleted;
            table[i].nama = nama;
            table[i].nomorTelepon = nomor;
            table[i].state = OCCUPIED;
            cout << "Kontak berhasil ditambahkan!\n";
            return true;
        }
    }

    if (firstDeleted != -1) {
        table[firstDeleted].nama = nama;
        table[firstDeleted].nomorTelepon = nomor;
        table[firstDeleted].state = OCCUPIED;
        cout << "Kontak berhasil ditambahkan!\n";
        return true;
    }
    
    cout << "Hash table penuh!\n";
    return false;
}

Contact* cariKontak(Contact table[], string nama) {
    int idx = hashFunction(nama);

    for (int step = 0; step < SIZE; step++) {
        int i = (idx + step) % SIZE;

        if (table[i].state == EMPTY) {
            return NULL;
        }
        if (table[i].state == OCCUPIED && table[i].nama == nama) {
            return &table[i];
        }
    }
    return NULL;
}

bool hapusKontak(Contact table[], string nama) {
    Contact* e = cariKontak(table, nama);
    if (!e) {
        cout << "Kontak tidak ditemukan!\n";
        return false;
    }
    e->state = DELETED;
    cout << "Kontak berhasil dihapus!\n";
    return true;
}

void tampilkanKontak(Contact table[]) {
    cout << "\nDAFTAR KONTAK:\n";
    int no = 1;
    bool ada = false;

    for (int i = 0; i < SIZE; i++) {
        if (table[i].state == OCCUPIED) {
            ada = true;
            cout << no++ << ". " << table[i].nama << " - " << table[i].nomorTelepon << endl;
        }
    }

    if (!ada) cout << "Belum ada kontak.\n";
}

void tampilkanHashTable(Contact table[]) {
    cout << "\nIsi Hash Table (Open Addressing, Linear Probing):\n";
    for (int i = 0; i < SIZE; i++) {
        cout << i << ": ";
        if (table[i].state == EMPTY) {
            cout << "EMPTY\n";
        } else if (table[i].state == DELETED) {
            cout << "DELETED\n";
        } else {
            cout << "(" << table[i].nama << "," << table[i].nomorTelepon << ")\n";
        }
    }
}

int main() {
    Contact table[SIZE];
    initTable(table);

    int pilihan;
    string nama, nomor;

    cout << "\nSISTEM BUKU TELEPON - OPEN ADDRESSING\n";

    do {
        cout << "\nMENU:\n";
        cout << "1. Tambah Kontak\n";
        cout << "2. Cari Kontak\n";
        cout << "3. Hapus Kontak\n";
        cout << "4. Tampilkan Semua Kontak\n";
        cout << "5. Tampilkan Hash Table\n";
        cout << "6. Keluar\n";
        cout << "Pilih: ";
        cin >> pilihan;
        cin.ignore();

        switch(pilihan) {
            case 1:
                cout << "\nNama: ";
                getline(cin, nama);
                cout << "Nomor HP: ";
                getline(cin, nomor);
                tambahKontak(table, nama, nomor);
                break;

            case 2:
                cout << "\nCari nama: ";
                getline(cin, nama);
                {
                    Contact* hasil = cariKontak(table, nama);
                    if (hasil) {
                        cout << "\nNama " << hasil->nama << " ditemukan dengan nomor = " << hasil->nomorTelepon << endl;
                    } else {
                        cout << "\nNama " << nama << " tidak ditemukan!\n";
                    }
                }
                break;

            case 3:
                cout << "\nNama yang akan dihapus: ";
                getline(cin, nama);
                cout << "\nSetelah menghapus " << nama << ":\n";
                hapusKontak(table, nama);
                break;

            case 4:
                tampilkanKontak(table);
                break;

            case 5:
                tampilkanHashTable(table);
                break;

            case 6:
                cout << "\nTerima kasih!\n";
                break;

            default:
                cout << "Pilihan tidak valid!\n";
        }

    } while(pilihan != 6);

    return 0;
}