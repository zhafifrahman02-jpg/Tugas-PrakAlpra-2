#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

struct Lagu {
    string judul;
    string artis;
    float durasi;
    int tahun;
};

// BST
struct NodeBST {
    Lagu data;
    NodeBST* kiri;
    NodeBST* kanan;
    NodeBST(Lagu l) : data(l), kiri(nullptr), kanan(nullptr) {}
};

NodeBST* root = nullptr;

NodeBST* insert(NodeBST* node, Lagu l) {
    if (!node) return new NodeBST(l);
    if (l.judul < node->data.judul)
        node->kiri = insert(node->kiri, l);
    else if (l.judul > node->data.judul)
        node->kanan = insert(node->kanan, l);
    return node;
}

NodeBST* cari(NodeBST* node, string judul) {
    if (!node || node->data.judul == judul) return node;
    if (judul < node->data.judul) return cari(node->kiri, judul);
    return cari(node->kanan, judul);
}

NodeBST* minNode(NodeBST* node) {
    while (node->kiri) node = node->kiri;
    return node;
}

NodeBST* hapus(NodeBST* node, string judul) {
    if (!node) return nullptr;
    if (judul < node->data.judul)
        node->kiri = hapus(node->kiri, judul);
    else if (judul > node->data.judul)
        node->kanan = hapus(node->kanan, judul);
    else {
        if (!node->kiri) { NodeBST* t = node->kanan; delete node; return t; }
        if (!node->kanan) { NodeBST* t = node->kiri; delete node; return t; }
        NodeBST* pengganti = minNode(node->kanan);
        node->data = pengganti->data;
        node->kanan = hapus(node->kanan, pengganti->data.judul);
    }
    return node;
}

void hapusSemua(NodeBST* node) {
    if (!node) return;
    hapusSemua(node->kiri);
    hapusSemua(node->kanan);
    delete node;
}

// QUEUE (untuk playlist)
struct NodeQ {
    Lagu data;
    NodeQ* next;
    NodeQ(Lagu l) : data(l), next(nullptr) {}
};

struct Queue {
    NodeQ* depan = nullptr;
    NodeQ* belakang = nullptr;
    int total = 0;

    bool kosong() { return depan == nullptr; }

    void enqueue(Lagu l) {
        NodeQ* baru = new NodeQ(l);
        if (kosong()) depan = belakang = baru;
        else { belakang->next = baru; belakang = baru; }
        total++;
    }

    Lagu dequeue() {
        NodeQ* tmp = depan;
        Lagu l = tmp->data;
        depan = depan->next;
        if (!depan) belakang = nullptr;
        delete tmp;
        total--;
        return l;
    }

    bool ada(string judul) {
        NodeQ* cur = depan;
        while (cur) {
            if (cur->data.judul == judul) return true;
            cur = cur->next;
        }
        return false;
    }

    void hapusJudul(string judul) {
        while (depan && depan->data.judul == judul) {
            NodeQ* tmp = depan;
            depan = depan->next;
            if (!depan) belakang = nullptr;
            delete tmp; total--;
        }
        if (!depan) return;
        NodeQ* cur = depan;
        while (cur->next) {
            if (cur->next->data.judul == judul) {
                NodeQ* tmp = cur->next;
                cur->next = tmp->next;
                if (tmp == belakang) belakang = cur;
                delete tmp; total--;
            } else cur = cur->next;
        }
    }

    void tampil() {
        NodeQ* cur = depan;
        int i = 1;
        while (cur) {
            cout << "  " << i++ << ". "
                 << left << setw(28) << cur->data.judul
                 << setw(16) << cur->data.artis
                 << fixed << setprecision(2) << cur->data.durasi << " mnt"
                 << "  (" << cur->data.tahun << ")\n";
            cur = cur->next;
        }
    }

    ~Queue() { while (!kosong()) dequeue(); }
};

// STACK (untuk riwayat)
struct NodeS {
    Lagu data;
    NodeS* bawah;
    NodeS(Lagu l) : data(l), bawah(nullptr) {}
};

struct Stack {
    NodeS* top = nullptr;
    int total = 0;

    bool kosong() { return top == nullptr; }

    void push(Lagu l) {
        NodeS* baru = new NodeS(l);
        baru->bawah = top;
        top = baru;
        total++;
    }

    void tampil() {
        NodeS* cur = top;
        int i = 1;
        while (cur) {
            cout << "  " << i++ << ". "
                 << left << setw(28) << cur->data.judul
                 << setw(16) << cur->data.artis
                 << fixed << setprecision(2) << cur->data.durasi << " mnt"
                 << "  (" << cur->data.tahun << ")\n";
            cur = cur->bawah;
        }
    }

    ~Stack() {
        while (!kosong()) {
            NodeS* tmp = top;
            top = top->bawah;
            delete tmp;
        }
    }
};

Queue playlist;
Stack riwayat;

// helper
void clearBuf() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool inputInt(int &n) {
    if (!(cin >> n)) { cin.clear(); clearBuf(); return false; }
    clearBuf(); return true;
}

bool inputFloat(float &f) {
    if (!(cin >> f)) { cin.clear(); clearBuf(); return false; }
    clearBuf(); return true;
}

void garisLurus() { cout << string(60, '-') << "\n"; }

// nomor urut buat traversal
int nomor = 0;

void headerTabel() {
    garisLurus();
    cout << "  No  " << left << setw(28) << "Judul" << setw(16) << "Artis"
         << setw(9) << "Durasi" << "Tahun\n";
    garisLurus();
}

void cetakBaris(Lagu l) {
    cout << "  " << setw(4) << ++nomor
         << left << setw(28) << l.judul
         << setw(16) << l.artis
         << fixed << setprecision(2) << setw(7) << l.durasi << " "
         << l.tahun << "\n";
}

void preorder(NodeBST* n)  { if (!n) return; cetakBaris(n->data); preorder(n->kiri);  preorder(n->kanan); }
void inorder(NodeBST* n)   { if (!n) return; inorder(n->kiri);   cetakBaris(n->data); inorder(n->kanan);  }
void postorder(NodeBST* n) { if (!n) return; postorder(n->kiri); postorder(n->kanan); cetakBaris(n->data); }

void enterLanjut() {
    cout << "\nTekan Enter untuk lanjut...";
    cin.get();
}

// 1 tambah lagu
void tambahLagu() {
    cout << "\n=== Tambah Lagu ===\n";
    Lagu l;
    cout << "Judul   : "; getline(cin, l.judul);
    if (l.judul.empty()) { cout << "Judul tidak boleh kosong.\n"; return; }
    if (cari(root, l.judul)) { cout << "Lagu sudah ada!\n"; return; }

    cout << "Artis   : "; getline(cin, l.artis);
    if (l.artis.empty()) { cout << "Artis tidak boleh kosong.\n"; return; }

    cout << "Tahun   : ";
    if (!inputInt(l.tahun) || l.tahun < 1900 || l.tahun > 2100) {
        cout << "Tahun tidak valid.\n"; return;
    }
    cout << "Durasi  : ";
    if (!inputFloat(l.durasi) || l.durasi <= 0) {
        cout << "Durasi harus lebih dari 0.\n"; return;
    }

    root = insert(root, l);
    cout << "Lagu berhasil ditambahkan!\n";
}

// 2 ntampilkan semua lagu
void tampilkanLagu() {
    if (!root) { cout << "\nBelum ada lagu di database.\n"; return; }

    cout << "\nPilih traversal:\n";
    cout << "1. Preorder\n2. Inorder\n3. Postorder\nPilih: ";
    int p;
    if (!inputInt(p) || p < 1 || p > 3) { cout << "Pilihan tidak valid.\n"; return; }

    nomor = 0;
    headerTabel();
    if (p == 1) preorder(root);
    else if (p == 2) inorder(root);
    else postorder(root);
    garisLurus();
    enterLanjut();
}

// 3 cari lagu
void cariLagu() {
    cout << "\n=== Cari Lagu ===\n";
    cout << "Judul: "; string j; getline(cin, j);
    NodeBST* h = cari(root, j);
    if (!h) { cout << "Lagu tidak ditemukan.\n"; return; }
    cout << "\nDitemukan:\n";
    garisLurus();
    cout << "Judul  : " << h->data.judul  << "\n";
    cout << "Artis  : " << h->data.artis  << "\n";
    cout << "Tahun  : " << h->data.tahun  << "\n";
    cout << "Durasi : " << fixed << setprecision(2) << h->data.durasi << " menit\n";
    garisLurus();
}

// 4 tambah ke playlist
void tambahPlaylist() {
    cout << "\n=== Tambah ke Playlist ===\n";
    cout << "Judul: "; string j; getline(cin, j);
    NodeBST* h = cari(root, j);
    if (!h) { cout << "Lagu tidak ditemukan di database.\n"; return; }
    playlist.enqueue(h->data);
    cout << "\"" << j << "\" ditambahkan ke playlist!\n";
    cout << "Total di playlist: " << playlist.total << " lagu\n";
}

// 5 tampilkan playlist
void tampilkanPlaylist() {
    cout << "\n=== Playlist Aktif ===\n";
    if (playlist.kosong()) { cout << "Playlist masih kosong.\n"; enterLanjut(); return; }
    cout << "Total: " << playlist.total << " lagu\n";
    headerTabel();
    playlist.tampil();
    garisLurus();
    enterLanjut();
}

// 6 putar lagu
void putarLagu() {
    if (playlist.kosong()) { cout << "\nPlaylist kosong.\n"; enterLanjut(); return; }

    while (!playlist.kosong()) {
        Lagu l = playlist.dequeue();
        riwayat.push(l);
        cout << "\n================================\n";
        cout << "Now playing: " << l.judul << " - " << l.artis << "\n";
        cout << "================================\n";
        if (!playlist.kosong()) {
            cout << "1. Lagu berikutnya\n2. Stop\nPilih: ";
            int p;
            if (!inputInt(p) || p == 2) { cout << "Playlist dihentikan.\n"; break; }
        } else {
            cout << "Semua lagu selesai diputar.\n";
        }
    }
    enterLanjut();
}

// 7 replay lagu
void replayLagu() {
    cout << "\n=== Replay Lagu ===\n";
    cout << "Judul: "; string j; getline(cin, j);
    NodeBST* h = cari(root, j);
    if (!h) { cout << "Lagu tidak ditemukan.\n"; return; }

    cout << "1. Berdasarkan jumlah\n2. Berdasarkan menit\nPilih: ";
    int mode;
    if (!inputInt(mode) || (mode != 1 && mode != 2)) { cout << "Pilihan tidak valid.\n"; return; }

    int kali = 0;
    if (mode == 1) {
        cout << "Berapa kali: ";
        if (!inputInt(kali) || kali <= 0) { cout << "Jumlah tidak valid.\n"; return; }
    } else {
        float menit;
        cout << "Total menit: ";
        if (!inputFloat(menit) || menit <= 0) { cout << "Input tidak valid.\n"; return; }
        kali = (int)(menit / h->data.durasi);
        if (kali == 0) { cout << "Durasi lagu lebih panjang dari waktu yang diminta.\n"; return; }
        cout << "Lagu diputar " << kali << " kali\n";
    }

    cout << "\nMemutar lagu...\n";
    for (int i = 1; i <= kali; i++) {
        riwayat.push(h->data);
        cout << i << ". " << h->data.judul << " - " << h->data.artis << "\n";
    }
}

// 8 riwayat
void lihatRiwayat() {
    cout << "\n=== Riwayat Pemutaran ===\n";
    if (riwayat.kosong()) { cout << "Belum ada riwayat.\n"; enterLanjut(); return; }
    cout << "Total: " << riwayat.total << " entri\n";
    headerTabel();
    riwayat.tampil();
    garisLurus();
    enterLanjut();
}

// 9 hapus lagu
void hapusLagu() {
    if (!root) { cout << "\nDatabase kosong.\n"; return; }
    cout << "\n=== Hapus Lagu ===\n";
    cout << "Judul yang ingin dihapus: "; string j; getline(cin, j);
    if (!cari(root, j)) { cout << "Lagu tidak ditemukan.\n"; return; }

    if (playlist.ada(j)) {
        playlist.hapusJudul(j);
        cout << "Lagu juga dihapus dari playlist.\n";
    }

    root = hapus(root, j);
    cout << "Lagu berhasil dihapus!\n";
    cout << "\nSisa lagu:\n";
    if (root) {
        nomor = 0;
        headerTabel();
        inorder(root);
        garisLurus();
    } else {
        cout << "Database sekarang kosong.\n";
    }
}

// MAIN
int main() {
    int pilih;
    do {
        cout << "\n===== MuzikPlay =====\n";
        cout << " 1. Tambah Lagu\n";
        cout << " 2. Tampilkan Lagu\n";
        cout << " 3. Cari Lagu\n";
        cout << " 4. Tambah ke Playlist\n";
        cout << " 5. Tampilkan Playlist\n";
        cout << " 6. Putar Lagu\n";
        cout << " 7. Replay Lagu\n";
        cout << " 8. Riwayat\n";
        cout << " 9. Hapus Lagu\n";
        cout << "10. Keluar\n";
        cout << "Pilih: ";

        if (!inputInt(pilih)) {
            cout << "Input tidak valid.\n";
            pilih = 0;
            continue;
        }

        switch (pilih) {
            case 1: tambahLagu();       break;
            case 2: tampilkanLagu();    break;
            case 3: cariLagu();         break;
            case 4: tambahPlaylist();   break;
            case 5: tampilkanPlaylist();break;
            case 6: putarLagu();        break;
            case 7: replayLagu();       break;
            case 8: lihatRiwayat();     break;
            case 9: hapusLagu();        break;
            case 10: cout << "Terima kasih!\n"; break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilih != 10);

    hapusSemua(root);
    return 0;
}
