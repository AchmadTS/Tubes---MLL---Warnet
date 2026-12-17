#include "ADT.h"
#include <iostream>

using namespace std;

// -------------- Operation Wajib MLL 1 to N --------------

// 1. Operasi Parent (Komputer)
void createList(List_Warnet &L) {
    L.first = nullptr;
}

Adr_Komputer createKomputer(string idPC, string namaPC, string tipe, int tarifPerJam, string status) {
    Adr_Komputer K = new Elm_Komputer;
    K->info.idPC = idPC;
    K->info.namaPC = namaPC;
    K->info.tipe = tipe;
    K->info.tarifPerJam = tarifPerJam;
    K->info.status = status;
    K->next = nullptr;
    K->nextBilling = nullptr;
    return K;
}

Adr_Komputer findKomputer(List_Warnet L, string idPC) {
    Adr_Komputer K = L.first;
    while (K != nullptr && K->info.idPC != idPC) {
        K = K->next;
    }
    return K;
}

// Insert Last
void insertKomputer(List_Warnet &L, Adr_Komputer K) {
    Adr_Komputer Q;
    if (findKomputer(L, K->info.idPC) != nullptr) {
        cout << "ID Komputer sudah terdaftar" << endl;
    } else {
        if (L.first == nullptr) {
            L.first = K;
        } else {
            Q = L.first;
            while (Q->next != nullptr) {
                Q = Q->next;
            }
            Q->next = K;
        }
        cout << "Komputer [" << K->info.idPC << "] berhasil ditambahkan!" << endl;
    }
}

void deleteKomputer(List_Warnet &L, string idPC) {
    Adr_Komputer K, prec;
    Adr_Billing B;

    K = findKomputer(L, idPC);
    if (K == nullptr) {
        cout << "Komputer tidak ditemukan!" << endl;
    } else {
        while (K->nextBilling != nullptr) {
            B = K->nextBilling;
            K->nextBilling = B->next;
            B->next = nullptr;
            delete B;
        }
        if (K == L.first) {
            L.first = K->next;
        } else {
            prec = L.first;
            while (prec->next != K) {
                prec = prec->next;
            }
            prec->next = K->next;
        }
        K->next = nullptr;
        delete K;
        cout << "Komputer [" << idPC << "] beserta seluruh riwayat billing-nya berhasil dihapus!" << endl;
    }
}

void printKomputer(List_Warnet L) {
    Adr_Komputer K;
    if (L.first == nullptr) {
        cout << "Data komputer kosong!" << endl;
    } else {
        K = L.first;
        while (K != nullptr) {
            cout << "[" << K->info.idPC << "] " << K->info.namaPC << " | " << K->info.tipe << " | Rp" << K->info.tarifPerJam << "/jam | Status: " << K->info.status << endl;
            K = K->next;
        }
    }
}

// 2. Operasi Child (Billing)
Adr_Billing createBilling(string idBilling, string namaUser, int jamMulai, int durasi) {
    Adr_Billing B = new Elm_Billing;
    B->info.idBilling = idBilling;
    B->info.namaUser = namaUser;
    B->info.jamMulai = jamMulai;
    B->info.durasi = durasi;
    B->info.jamSelesai = 0;
    B->info.totalBayar = 0;
    B->next = nullptr;
    return B;
}

Adr_Billing findBilling(Adr_Komputer K, string idBilling) {
    Adr_Billing B;
    if (K == nullptr) {
        return nullptr;
    } else {
        B = K->nextBilling;
        while (B != nullptr && B->info.idBilling != idBilling) {
            B = B->next;
        }
        return B;
    }
}

bool bentrok(Adr_Komputer K, Adr_Billing B, int tambahanJam) {
    Adr_Billing Q = K->nextBilling;
    int sBaru = B->info.jamMulai;
    int eBaru = sBaru + B->info.durasi + tambahanJam;
    int sCurr, eCurr;
    while (Q != nullptr) {
        if (Q != B) {
            sCurr = Q->info.jamMulai;
            eCurr = sCurr + Q->info.durasi;
            if (sBaru < eCurr && sCurr < eBaru) {
                return true;
            }
        }
        Q = Q->next;
    }
    return false;
}

// Insert Last
void insertBilling(Adr_Komputer &K, Adr_Billing B) {
    Adr_Billing Q;
    if (K == nullptr) {
        cout << "Komputer tidak ditemukan!" << endl;
    } else if (findBilling(K, B->info.idBilling) != nullptr) {
        cout << "ID Billing sudah terdaftar pada komputer ini!" << endl;
    } else if (B->info.jamMulai < 0 || B->info.durasi <= 0 || B->info.jamMulai + B->info.durasi > 24) {
        cout << "Jam atau durasi tidak valid!" << endl;
    } else if (bentrok(K, B)) {
        cout << "Jam bentrok dengan billing lain pada komputer ini!" << endl;
    } else {
        B->info.totalBayar = B->info.durasi * K->info.tarifPerJam;
        B->info.jamSelesai = B->info.jamMulai + B->info.durasi;
        if (K->nextBilling == nullptr) {
            K->nextBilling = B;
        } else {
            Q = K->nextBilling;
            while (Q->next != nullptr) {
                Q = Q->next;
            }
            Q->next = B;
        }
        cout << "Billing [" << B->info.idBilling << "] ditambahkan ke [" << K->info.idPC << "] | Total Bayar: Rp" << B->info.totalBayar << endl;
    }
}

void deleteBilling(Adr_Komputer &K, string idBilling) {
    Adr_Billing B, prec;

    if (K == nullptr) {
        cout << "Komputer tidak ditemukan!" << endl;
    } else {
        B = findBilling(K, idBilling);
        if (B == nullptr) {
            cout << "Data billing tidak ditemukan!" << endl;
        } else {
            if (B == K->nextBilling) {          // Billing berada di awal
                K->nextBilling = B->next;
            } else {                            // Billing berada di tengah/akhir
                prec = K->nextBilling;
                while (prec->next != B) {
                    prec = prec->next;
                }
                prec->next = B->next;
            }
            B->next = nullptr;
            delete B;
            cout << "Billing [" << idBilling << "] pada [" << K->info.idPC << "] berhasil dihapus!" << endl;
        }
    }
}

void printBilling(Adr_Komputer K) {
    Adr_Billing B;
    if (K == nullptr) {
        cout << "Komputer tidak ditemukan!" << endl;
    } else if (K->nextBilling == nullptr) {
        cout << "      Belum ada riwayat billing pada komputer ini" << endl;
    } else {
        B = K->nextBilling;
        while (B != nullptr) {
            if (B->next == nullptr) {
                cout << " +--";
            } else {
                cout << " |--";
            }
            cout << " ID Billing: " << B->info.idBilling << " | " << B->info.namaUser << " | " << B->info.jamMulai << ":00 - " << B->info.jamSelesai << ":00 | " << B->info.durasi << " Jam | Rp" << B->info.totalBayar << endl;
            B = B->next;
        }
    }
}

// 3. Operasi Print Keseluruhan
void printAll(List_Warnet L) {
    Adr_Komputer K;
    if (L.first == nullptr) {
        cout << "Data warnet kosong!" << endl;
    } else {
        K = L.first;
        while (K != nullptr) {
            cout << "[" << K->info.idPC << "] " << K->info.namaPC << " | " << K->info.tipe << " | Rp" << K->info.tarifPerJam << "/jam | Status: " << K->info.status << endl;
            printBilling(K);
            cout << endl;
            K = K->next;
        }
    }
}

// 4. Fitur kreatif tambahan
void updateTarifPC(List_Warnet &L, string idPC, int tarifBaru) {
    Adr_Komputer K = findKomputer(L, idPC);
    if (K == nullptr) {
        cout << "Komputer tidak ditemukan!" << endl;
    } else if (tarifBaru <= 0) {
        cout << "Tarif baru tidak valid (harus lebih dari 0)!" << endl;
    } else {
        int tarifLama = K->info.tarifPerJam;
        K->info.tarifPerJam = tarifBaru;
        cout << "Tarif komputer [" << idPC << "] berhasil diperbarui dari Rp" << tarifLama << "/jam menjadi Rp" << tarifBaru << "/jam!" << endl;
    }
}

void hitungTotalPendapatan(List_Warnet L) {
    if (L.first == nullptr) {
        cout << "Data warnet kosong!" << endl;
    } else {
        Adr_Komputer K = L.first;
        Adr_Billing B;
        int totalKeseluruhan = 0;

        while (K != nullptr) {
            int totalPerPC = 0;
            int jumlahBilling = 0;

            B = K->nextBilling;
            while (B != nullptr) {
                totalPerPC += B->info.totalBayar;
                jumlahBilling++;
                B = B->next;
            }

            cout << "[" << K->info.idPC << "] " << K->info.namaPC << " (" << K->info.tipe << ") | " << jumlahBilling << " Billing | Pendapatan: Rp" << totalPerPC << endl;
            totalKeseluruhan += totalPerPC;
            K = K->next;
        }

        cout << "---------------------------------------------------------" << endl;
        cout << "Total Pendapatan Keseluruhan Warnet: Rp" << totalKeseluruhan << endl;
    }
}

// Method Tambahan: perpanjangSesi
void perpanjangSesi(Adr_Komputer K, Adr_Billing B, int tambahanJam) {
    Adr_Billing Q;
    int jamSelesaiBaru, durasiBaru, jamMulaiSesiLain, jamSelesaiSesiLain;
    bool terjadiBentrok;

    if (K == nullptr || B == nullptr) {
        cout << "ID PC atau ID Billing tidak ditemukan!" << endl;
    } else if (tambahanJam <= 0) {
        cout << "Tambahan jam harus lebih dari 0!" << endl;
    } else {
        jamSelesaiBaru = B->info.jamSelesai + tambahanJam;
        durasiBaru = B->info.durasi + tambahanJam;

        // cek jika jam selesai baru lebih dari 24
        if (jamSelesaiBaru > 24) {
            cout << "Perpanjangan sesi melebihi jam operasional!" << endl;
        } else {
            terjadiBentrok = false;
            Q = K->nextBilling;
            while (Q != nullptr && terjadiBentrok == false) {
                if (Q != B) {
                    jamMulaiSesiLain = Q->info.jamMulai;
                    jamSelesaiSesiLain = jamMulaiSesiLain + Q->info.durasi;
                    if (B->info.jamMulai < jamSelesaiSesiLain && jamMulaiSesiLain < jamSelesaiBaru) {
                        terjadiBentrok = true;
                    }
                }
                Q = Q->next;
            }

            if (terjadiBentrok) {
                cout << "Perpanjangan sesi bentrok dengan billing lain di komputer ini!" << endl;
            } else {
                B->info.durasi = durasiBaru;
                B->info.jamSelesai = jamSelesaiBaru;
                B->info.totalBayar = B->info.totalBayar + (tambahanJam * K->info.tarifPerJam);
                cout << "Billing [" << B->info.idBilling << "] diperpanjang "
                     << tambahanJam << "jam | Jam selesai baru: "
                     << B->info.jamSelesai << ":00" << "| Total Bayar: Rp" << B->info.totalBayar << endl;
            }
        }
    }
}

// Method Tambahan: statistikSesi
void statistikSesi(Adr_Komputer K) {
    int jumlahBilling, totalJam, totalPendapatan;
    Adr_Billing B, billingDurasiTerlama, BillingBiayaTertinggi;
    double rataRataDurasi;

    if (K == nullptr) {
        cout << "ID Kompter ini tidak ditemukan!" << endl;
    } else if (K->nextBilling == nullptr) {
        cout << "Belum ada billing pada komputer ini!" << endl;
    } else {
        jumlahBilling = 0;
        totalJam = 0;
        totalPendapatan = 0;

        billingDurasiTerlama = K->nextBilling;
        BillingBiayaTertinggi = K->nextBilling;

        B = K->nextBilling;
        while (B != nullptr) {
            jumlahBilling = jumlahBilling + 1;
            totalJam = totalJam + B->info.durasi;
            totalPendapatan = totalPendapatan + B->info.totalBayar;
            if (B->info.durasi ) {
                billingDurasiTerlama = B;
            }
            if (B->info.totalBayar > BillingBiayaTertinggi->info.totalBayar) {
                BillingBiayaTertinggi = B;
            }
            B = B->next;
        }

        rataRataDurasi = totalJam / jumlahBilling;

        cout << "--- STATISTIK [" << K->info.idPC << "] " << K->info.namaPC << " ---" << endl;
        cout << "Jumlah billing     : " << jumlahBilling << endl;
        cout << "Total jam          : " << totalJam << endl;
        cout << "Rata rata durasi   : " << rataRataDurasi << endl;
        cout << "Billing terlama    : " << "[" << billingDurasiTerlama->info.idBilling << "] "
            << billingDurasiTerlama->info.namaUser << " (" << billingDurasiTerlama->info.durasi << " Jam)" << endl;
        cout << "Billing termahal   : " << "[" << BillingBiayaTertinggi->info.idBilling << "] "
            << BillingBiayaTertinggi->info.namaUser << " (Rp " << BillingBiayaTertinggi->info.totalBayar << ")" << endl;
        cout << "Total pendapatan   : Rp" << totalPendapatan << endl;
    }
}
