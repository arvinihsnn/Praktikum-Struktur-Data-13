#include "multilist.h"

boolean ListEmpty(listinduk L) {
    return (L.first == Nil && L.last == Nil);
}

boolean ListEmptyAnak(listanak L) {
    return (L.first == Nil && L.last == Nil);
}

void CreateList(listinduk &L) {
    L.first = Nil;
    L.last = Nil;
}

void CreateListAnak(listanak &L) {
    L.first = Nil;
    L.last = Nil;
}

address alokasi(infotypeinduk P) {
    address nodeBaru = new elemen_list_induk;
    nodeBaru->info = P;
    CreateListAnak(nodeBaru->lanak);
    nodeBaru->next = Nil;
    nodeBaru->prev = Nil;
    return nodeBaru;
}

address_anak alokasiAnak(infotypeanak P) {
    address_anak nodeBaru = new elemen_list_anak;
    nodeBaru->info = P;
    nodeBaru->next = Nil;
    nodeBaru->prev = Nil;
    return nodeBaru;
}

void dealokasi(address P) {
    if (P != Nil) {
        P->next = Nil;
        P->prev = Nil;
        delete P;
    }
}

void dealokasiAnak(address_anak P) {
    if (P != Nil) {
        P->next = Nil;
        P->prev = Nil;
        delete P;
    }
}

address findElm(listinduk L, infotypeinduk X) {
    address bantu = L.first;
    while (bantu != Nil) {
        if (bantu->info == X) {
            return bantu;
        }
        bantu = bantu->next;
    }
    return Nil;
}

address_anak findElm(listanak Lanak, infotypeanak X) {
    address_anak bantu = Lanak.first;
    while (bantu != Nil) {
        if (bantu->info == X) {
            return bantu;
        }
        bantu = bantu->next;
    }
    return Nil;
}

boolean fFindElm(listinduk L, address P) {
    address bantu = L.first;
    while (bantu != Nil) {
        if (bantu == P) {
            return true;
        }
        bantu = bantu->next;
    }
    return false;
}

boolean fFindElmanak(listanak Lanak, address_anak P) {
    address_anak bantu = Lanak.first;
    while (bantu != Nil) {
        if (bantu == P) {
            return true;
        }
        bantu = bantu->next;
    }
    return false;
}

address findBefore(listinduk L, address P) {
    if (P == Nil || P == L.first) {
        return Nil;
    }
    return P->prev;
}

address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P) {
    (void)X;
    if (P == Nil || P == Lanak.first) {
        return Nil;
    }
    return P->prev;
}

void insertFirst(listinduk &L, address P) {
    if (ListEmpty(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfter(listinduk &L, address P, address Prec) {
    if (Prec != Nil && P != Nil) {
        if (Prec == L.last) {
            insertLast(L, P);
        } else {
            P->next = Prec->next;
            P->prev = Prec;
            Prec->next->prev = P;
            Prec->next = P;
        }
    }
}

void insertLast(listinduk &L, address P) {
    if (ListEmpty(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void insertFirstAnak(listanak &L, address_anak P) {
    if (ListEmptyAnak(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec) {
    if (Prec != Nil && P != Nil) {
        if (Prec == L.last) {
            insertLastAnak(L, P);
        } else {
            P->next = Prec->next;
            P->prev = Prec;
            Prec->next->prev = P;
            Prec->next = P;
        }
    }
}

void insertLastAnak(listanak &L, address_anak P) {
    if (ListEmptyAnak(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void delFirst(listinduk &L, address &P) {
    if (!ListEmpty(L)) {
        P = L.first;
        if (L.first == L.last) {
            L.first = Nil;
            L.last = Nil;
        } else {
            L.first = L.first->next;
            L.first->prev = Nil;
            P->next = Nil;
        }
        address_anak anakHapus;
        while (!ListEmptyAnak(P->lanak)) {
            delFirstAnak(P->lanak, anakHapus);
            dealokasiAnak(anakHapus);
        }
    } else {
        P = Nil;
    }
}

void delLast(listinduk &L, address &P) {
    if (!ListEmpty(L)) {
        P = L.last;
        if (L.first == L.last) {
            L.first = Nil;
            L.last = Nil;
        } else {
            L.last = L.last->prev;
            L.last->next = Nil;
            P->prev = Nil;
        }
        address_anak anakHapus;
        while (!ListEmptyAnak(P->lanak)) {
            delFirstAnak(P->lanak, anakHapus);
            dealokasiAnak(anakHapus);
        }
    } else {
        P = Nil;
    }
}

void delAfter(listinduk &L, address &P, address Prec) {
    if (!ListEmpty(L) && Prec != Nil && Prec->next != Nil) {
        P = Prec->next;
        if (P == L.last) {
            delLast(L, P);
        } else {
            Prec->next = P->next;
            P->next->prev = Prec;
            P->next = Nil;
            P->prev = Nil;
            address_anak anakHapus;
            while (!ListEmptyAnak(P->lanak)) {
                delFirstAnak(P->lanak, anakHapus);
                dealokasiAnak(anakHapus);
            }
        }
    } else {
        P = Nil;
    }
}

void delp(listinduk &L, infotypeinduk X) {
    address target = findElm(L, X);
    address dihapus = Nil;
    if (target != Nil) {
        if (target == L.first) {
            delFirst(L, dihapus);
        } else if (target == L.last) {
            delLast(L, dihapus);
        } else {
            delAfter(L, dihapus, target->prev);
        }
        dealokasi(dihapus);
    }
}

void delFirstAnak(listanak &L, address_anak &P) {
    if (!ListEmptyAnak(L)) {
        P = L.first;
        if (L.first == L.last) {
            L.first = Nil;
            L.last = Nil;
        } else {
            L.first = L.first->next;
            L.first->prev = Nil;
            P->next = Nil;
        }
    } else {
        P = Nil;
    }
}

void delLastAnak(listanak &L, address_anak &P) {
    if (!ListEmptyAnak(L)) {
        P = L.last;
        if (L.first == L.last) {
            L.first = Nil;
            L.last = Nil;
        } else {
            L.last = L.last->prev;
            L.last->next = Nil;
            P->prev = Nil;
        }
    } else {
        P = Nil;
    }
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec) {
    if (!ListEmptyAnak(L) && Prec != Nil && Prec->next != Nil) {
        P = Prec->next;
        if (P == L.last) {
            delLastAnak(L, P);
        } else {
            Prec->next = P->next;
            P->next->prev = Prec;
            P->next = Nil;
            P->prev = Nil;
        }
    } else {
        P = Nil;
    }
}

void delPAnak(listanak &L, infotypeanak X) {
    address_anak target = findElm(L, X);
    address_anak dihapus = Nil;
    if (target != Nil) {
        if (target == L.first) {
            delFirstAnak(L, dihapus);
        } else if (target == L.last) {
            delLastAnak(L, dihapus);
        } else {
            delAfterAnak(L, dihapus, target->prev);
        }
        dealokasiAnak(dihapus);
    }
}

void printInfo(listinduk L) {
    if (ListEmpty(L)) {
        cout << "List induk kosong." << endl;
        return;
    }
    address bantu = L.first;
    int i = 1;
    while (bantu != Nil) {
        cout << "Induk " << i << " [ID: " << bantu->info << "] -> ";
        printInfoAnak(bantu->lanak);
        bantu = bantu->next;
        i++;
    }
}

int nbList(listinduk L) {
    int jumlah = 0;
    address bantu = L.first;
    while (bantu != Nil) {
        jumlah++;
        bantu = bantu->next;
    }
    return jumlah;
}

void printInfoAnak(listanak Lanak) {
    if (ListEmptyAnak(Lanak)) {
        cout << "(tidak ada anak)" << endl;
        return;
    }
    address_anak bantu = Lanak.first;
    cout << "Anak: ";
    while (bantu != Nil) {
        cout << bantu->info;
        if (bantu->next != Nil) {
            cout << " <-> ";
        }
        bantu = bantu->next;
    }
    cout << endl;
}

int nbListAnak(listanak Lanak) {
    int jumlah = 0;
    address_anak bantu = Lanak.first;
    while (bantu != Nil) {
        jumlah++;
        bantu = bantu->next;
    }
    return jumlah;
}

void delAll(listinduk &L) {
    address dihapus = Nil;
    while (!ListEmpty(L)) {
        delFirst(L, dihapus);
        dealokasi(dihapus);
    }
}