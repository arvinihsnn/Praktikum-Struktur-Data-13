#include "multilist.h"

int main() {
    listinduk L;
    CreateList(L);

    cout << "=== 1. INSERT INDUK ===" << endl;
    address P1 = alokasi(101);
    address P2 = alokasi(102);
    address P3 = alokasi(103);
    address P4 = alokasi(104);

    insertFirst(L, P1);
    insertLast(L, P3);
    insertAfter(L, P2, P1);
    insertAfter(L, P4, P3);

    cout << "Jumlah list induk: " << nbList(L) << endl;
    printInfo(L);

    cout << "\n=== 2. INSERT ANAK ===" << endl;
    address_anak A1 = alokasiAnak(11);
    address_anak A2 = alokasiAnak(12);
    address_anak A3 = alokasiAnak(13);
    insertFirstAnak(P1->lanak, A1);
    insertLastAnak(P1->lanak, A3);
    insertAfterAnak(P1->lanak, A2, A1);

    address_anak B1 = alokasiAnak(21);
    address_anak B2 = alokasiAnak(22);
    insertFirstAnak(P2->lanak, B1);
    insertLastAnak(P2->lanak, B2);

    address_anak C1 = alokasiAnak(31);
    insertFirstAnak(P3->lanak, C1);

    printInfo(L);
    cout << "Jumlah anak induk 101: " << nbListAnak(P1->lanak) << endl;

    cout << "\n=== 3. PENCARIAN (FIND) ===" << endl;
    address cariInduk = findElm(L, 102);
    cout << "Cari induk 102: " << (cariInduk != Nil ? "Ditemukan" : "Tidak ditemukan") << endl;
    cout << "Cek alamat P2 ada di L: " << (fFindElm(L, P2) ? "Ya" : "Tidak") << endl;

    address_anak cariAnak = findElm(P1->lanak, 12);
    cout << "Cari anak 12 di induk 101: " << (cariAnak != Nil ? "Ditemukan" : "Tidak ditemukan") << endl;
    cout << "Cek alamat A2 ada di anak 101: " << (fFindElmanak(P1->lanak, A2) ? "Ya" : "Tidak") << endl;

    if (findBefore(L, P3) != Nil) {
        cout << "Elemen sebelum induk 103: " << findBefore(L, P3)->info << endl;
    }
    if (findBeforeAnak(P1->lanak, 101, A3) != Nil) {
        cout << "Elemen anak sebelum 13: " << findBeforeAnak(P1->lanak, 101, A3)->info << endl;
    }

    cout << "\n=== 4. DELETE ANAK & INDUK ===" << endl;
    delPAnak(P1->lanak, 12);
    address_anak anakTerhapus = Nil;
    delFirstAnak(P2->lanak, anakTerhapus);
    dealokasiAnak(anakTerhapus);
    delLastAnak(P2->lanak, anakTerhapus);
    dealokasiAnak(anakTerhapus);

    delp(L, 102);
    address indukTerhapus = Nil;
    delFirst(L, indukTerhapus);
    dealokasi(indukTerhapus);
    delLast(L, indukTerhapus);
    dealokasi(indukTerhapus);

    printInfo(L);
    cout << "Jumlah list induk tersisa: " << nbList(L) << endl;

    cout << "\n=== 5. HAPUS SEMUA (DELALL) ===" << endl;
    delAll(L);
    cout << "List induk kosong? " << (ListEmpty(L) ? "Ya" : "Tidak") << endl;
    printInfo(L);

    return 0;
}