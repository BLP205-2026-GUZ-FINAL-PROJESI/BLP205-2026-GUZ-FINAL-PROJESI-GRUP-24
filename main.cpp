#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <limits>
#include <climits>

using namespace std;

// ============================================================================
// YARDIMCI GIRDI KONTROL FONKSIYONLARI
// Sunum Notu: Kullanicinin sayi yerine harf girmesi durumunda programin
// sonsuz donguye girmesini veya cokmesini engelleyen guvenli okuma bloklari.
// ============================================================================
int tamSayiOku(const string& mesaj) {
    int deger;
    while (true) {
        cout << mesaj;
        if (cin >> deger) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return deger;
        }
        cout << "[HATA] Lutfen gecerli bir tam sayi giriniz!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string metinOku(const string& mesaj) {
    string satir;
    while (true) {
        cout << mesaj;
        if (!getline(cin, satir)) {
            cin.clear();
            continue;
        }
        // Basindaki ve sonundaki bosluklari temizle
        size_t ilk = satir.find_first_not_of(" \t\r\n");
        if (ilk != string::npos) {
            size_t son = satir.find_last_not_of(" \t\r\n");
            return satir.substr(ilk, son - ilk + 1);
        }
        cout << "[HATA] Bu alan bos birakilamaz!\n";
    }
}

void devamIcinBekle() {
    cout << "\nDevam etmek icin ENTER tusuna basiniz...";
    string dummy;
    getline(cin, dummy);
}

// ============================================================================
// MODUL 2: YIGIN (STACK) VE KUYRUK (QUEUE) VERI YAPILARI (2. OGRENCI)
// Sunum Notu: Diziler gibi sabit boyutlu olmamasi icin dinamik bagli liste
// tabanli kurulmustur. Tum ekleme/cikarma islemleri O(1) zaman karmasikligindadir.
// ============================================================================
struct IslemDugumu {
    string aciklama;
    IslemDugumu* next;
};

class IslemYigini {
private:
    IslemDugumu* topNode;

public:
    IslemYigini() : topNode(nullptr) {}

    ~IslemYigini() {
        temizle();
    }

    bool bosMu() const {
        return topNode == nullptr;
    }

    // Push: Yeni islemi yiginin en ustune ekler - Karmasiklik: O(1)
    void push(const string& aciklama) {
        IslemDugumu* yeni = new IslemDugumu{aciklama, topNode};
        topNode = yeni;
    }

    // Pop: En ustteki islemi yigindan cikarir ve bellekten siler (Undo) - Karmasiklik: O(1)
    bool pop(string& cikarilan) {
        if (bosMu()) return false;
        IslemDugumu* silinecek = topNode;
        cikarilan = silinecek->aciklama;
        topNode = topNode->next;
        delete silinecek;
        return true;
    }

    // Peek/Top: Yigindan cikarmadan en ustteki kaydi gosterir - Karmasiklik: O(1)
    bool peek(string& enUst) const {
        if (bosMu()) return false;
        enUst = topNode->aciklama;
        return true;
    }

    // Yigini bastan sona (en son yapilandan ilk yapilana) listeler - Karmasiklik: O(n)
    void listele() const {
        if (bosMu()) {
            cout << "[BILGI] Islem gecmisi yigini su an bos.\n";
            return;
        }
        cout << "\n--- ISLEM GECMISI YIGINI (STACK - LIFO) ---\n";
        IslemDugumu* curr = topNode;
        int sira = 1;
        while (curr != nullptr) {
            cout << sira++ << ". " << curr->aciklama << "\n";
            curr = curr->next;
        }
    }

    void temizle() {
        while (topNode != nullptr) {
            IslemDugumu* temp = topNode;
            topNode = topNode->next;
            delete temp;
        }
    }
};

struct OgrenciKuyrukDugumu {
    string ogrenciNo;
    string adSoyad;
    string talepEdilenKitap;
    OgrenciKuyrukDugumu* next;
};

class OduncKuyrugu {
private:
    OgrenciKuyrukDugumu* frontNode;
    OgrenciKuyrukDugumu* rearNode;

public:
    OduncKuyrugu() : frontNode(nullptr), rearNode(nullptr) {}

    ~OduncKuyrugu() {
        temizle();
    }

    bool bosMu() const {
        return frontNode == nullptr;
    }

    // Enqueue: Yeni ogrenciyi kuyrugun sonuna (rear) ekler - Karmasiklik: O(1)
    void enqueue(const string& ogrNo, const string& ad, const string& kitap) {
        OgrenciKuyrukDugumu* yeni = new OgrenciKuyrukDugumu{ogrNo, ad, kitap, nullptr};
        if (bosMu()) {
            frontNode = rearNode = yeni;
        } else {
            rearNode->next = yeni;
            rearNode = yeni;
        }
    }

    // Dequeue: Kuyrugun basindaki (front) ilk ogrenciye hizmet verir ve siler - Karmasiklik: O(1)
    bool dequeue(OgrenciKuyrukDugumu& cikan) {
        if (bosMu()) return false;
        OgrenciKuyrukDugumu* silinecek = frontNode;
        cikan = *silinecek;
        frontNode = frontNode->next;
        if (frontNode == nullptr) {
            rearNode = nullptr;
        }
        delete silinecek;
        return true;
    }

    // Kuyrugu FIFO sirasiyla (ilk gelenden son gelene) listeler - Karmasiklik: O(n)
    void listele() const {
        if (bosMu()) {
            cout << "[BILGI] Odunc kitap bekleyen ogrenci kuyrugu bos.\n";
            return;
        }
        cout << "\n--- ODUNC BEKLEME KUYRUGU (QUEUE - FIFO) ---\n";
        OgrenciKuyrukDugumu* curr = frontNode;
        int sira = 1;
        while (curr != nullptr) {
            cout << sira++ << ". Ogr No: " << curr->ogrenciNo
                 << " | Ad Soyad: " << curr->adSoyad
                 << " | Talep Kitap: " << curr->talepEdilenKitap << "\n";
            curr = curr->next;
        }
    }

    void temizle() {
        while (frontNode != nullptr) {
            OgrenciKuyrukDugumu* temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }
        rearNode = nullptr;
    }
};

// ============================================================================
// MODUL 1: BAGLI LISTELER VE DOSYA ISLEMLERI (1. OGRENCI)
// Sunum Notu: Kitap katalogu hem ileri (next) hem geri (prev) gezinebilmek icin
// Cift Yonlu Dogrusal Bagli Liste olarak tasarlanmistir. Duyurular ise
// baslangic dugumune donen Tek Yonlu Dairesel Bagli Liste yapisindadir.
// ============================================================================
struct Kitap {
    int id;
    string ad;
    string yazar;
    int sayfaSayisi;
};

struct KitapDugumu {
    Kitap veri;
    KitapDugumu* prev;
    KitapDugumu* next;
};

class KitapKatalogu {
private:
    KitapDugumu* head;
    KitapDugumu* tail;
    int elemanSayisi;

public:
    KitapKatalogu() : head(nullptr), tail(nullptr), elemanSayisi(0) {}

    ~KitapKatalogu() {
        temizle();
    }

    int boyut() const {
        return elemanSayisi;
    }

    bool idVarMi(int id) const {
        KitapDugumu* curr = head;
        while (curr != nullptr) {
            if (curr->veri.id == id) return true;
            curr = curr->next;
        }
        return false;
    }

    // Basa Ekleme: Yeni dugumu head oncesine baglar - Karmasiklik: O(1)
    bool basaEkle(const Kitap& k) {
        if (idVarMi(k.id)) return false;
        KitapDugumu* yeni = new KitapDugumu{k, nullptr, head};
        if (head == nullptr) {
            head = tail = yeni;
        } else {
            head->prev = yeni;
            head = yeni;
        }
        elemanSayisi++;
        return true;
    }

    // Sona Ekleme: tail isaretcisi sayesinde listeyi gezmeden sona ekler - Karmasiklik: O(1)
    bool sonaEkle(const Kitap& k) {
        if (idVarMi(k.id)) return false;
        KitapDugumu* yeni = new KitapDugumu{k, tail, nullptr};
        if (tail == nullptr) {
            head = tail = yeni;
        } else {
            tail->next = yeni;
            tail = yeni;
        }
        elemanSayisi++;
        return true;
    }

    // Araya Ekleme: Hedef ID'li dugumu bulup hemen oncesine ekler - O(n)
    bool arayaEkleOncesine(int hedefId, const Kitap& k, string& hataMesaji) {
        if (idVarMi(k.id)) {
            hataMesaji = "Bu ID zaten katalogda mevcut!";
            return false;
        }
        KitapDugumu* hedef = head;
        while (hedef != nullptr && hedef->veri.id != hedefId) {
            hedef = hedef->next;
        }
        if (hedef == nullptr) {
            hataMesaji = "Hedef kitap ID bulunamadi!";
            return false;
        }
        if (hedef == head) {
            return basaEkle(k);
        }
        KitapDugumu* yeni = new KitapDugumu{k, hedef->prev, hedef};
        hedef->prev->next = yeni;
        hedef->prev = yeni;
        elemanSayisi++;
        return true;
    }

    // ID ile Silme: Ilk, orta veya son dugum durumlarini kontrol edip delete yapar - O(n)
    bool idIleSil(int id, Kitap& silinenVeri) {
        KitapDugumu* curr = head;
        while (curr != nullptr && curr->veri.id != id) {
            curr = curr->next;
        }
        if (curr == nullptr) return false;

        silinenVeri = curr->veri;
        if (curr->prev != nullptr) {
            curr->prev->next = curr->next;
        } else {
            head = curr->next;
        }

        if (curr->next != nullptr) {
            curr->next->prev = curr->prev;
        } else {
            tail = curr->prev;
        }

        delete curr;
        elemanSayisi--;
        return true;
    }

    // Ileri Gezinme: head'den baslayip next baglantilariyla sona ilerler - O(n)
    void ileriListele() const {
        if (head == nullptr) {
            cout << "[BILGI] Kitap katalogu su an bos.\n";
            return;
        }
        cout << "\n============================================================\n";
        cout << "KITAP KATALOGU - BASTAN SONA (NEXT) | Toplam: " << elemanSayisi << " Kitap\n";
        cout << "============================================================\n";
        KitapDugumu* curr = head;
        int sira = 1;
        while (curr != nullptr) {
            cout << sira++ << ") [ID: " << curr->veri.id << "] "
                 << "Kitap Adi: " << curr->veri.ad
                 << " | Yazar: " << curr->veri.yazar
                 << " | Sayfa: " << curr->veri.sayfaSayisi << "\n";
            curr = curr->next;
        }
        cout << "============================================================\n";
    }

    // Geri Gezinme: tail'den baslayip prev baglantilariyla basa ilerler - O(n)
    void geriListele() const {
        if (tail == nullptr) {
            cout << "[BILGI] Kitap katalogu su an bos.\n";
            return;
        }
        cout << "\n============================================================\n";
        cout << "KITAP KATALOGU - SONDAN BASA (PREV) | Toplam: " << elemanSayisi << " Kitap\n";
        cout << "============================================================\n";
        KitapDugumu* curr = tail;
        int sira = 1;
        while (curr != nullptr) {
            cout << sira++ << ") [ID: " << curr->veri.id << "] "
                 << "Kitap Adi: " << curr->veri.ad
                 << " | Yazar: " << curr->veri.yazar
                 << " | Sayfa: " << curr->veri.sayfaSayisi << "\n";
            curr = curr->prev;
        }
        cout << "============================================================\n";
    }

    // Katalog Istatistikleri: Tek geciste toplam, ortalama, min, max ve esik analizi yapar - O(n)
    void analizYap(int sayfaEsigi) const {
        if (head == nullptr) {
            cout << "[BILGI] Analiz icin katalogda kayitli kitap bulunmuyor.\n";
            return;
        }
        long long toplamSayfa = 0;
        KitapDugumu* minKitap = head;
        KitapDugumu* maxKitap = head;
        KitapDugumu* curr = head;

        while (curr != nullptr) {
            toplamSayfa += curr->veri.sayfaSayisi;
            if (curr->veri.sayfaSayisi < minKitap->veri.sayfaSayisi) minKitap = curr;
            if (curr->veri.sayfaSayisi > maxKitap->veri.sayfaSayisi) maxKitap = curr;
            curr = curr->next;
        }

        double ortalama = static_cast<double>(toplamSayfa) / elemanSayisi;
        cout << "\n--- KATALOG ISTATISTIK ANALIZI ---\n";
        cout << "Toplam Kitap Sayisi   : " << elemanSayisi << "\n";
        cout << "Toplam Sayfa Sayisi   : " << toplamSayfa << "\n";
        cout << "Ortalama Sayfa Sayisi : " << fixed << setprecision(2) << ortalama << "\n";
        cout << "En Az Sayfali Kitap   : " << minKitap->veri.ad << " (" << minKitap->veri.sayfaSayisi << " sayfa)\n";
        cout << "En Cok Sayfali Kitap  : " << maxKitap->veri.ad << " (" << maxKitap->veri.sayfaSayisi << " sayfa)\n";

        cout << "\n--- " << sayfaEsigi << " SAYFA ESIGINI ASAN KITAPLAR ---\n";
        bool bulundu = false;
        curr = head;
        while (curr != nullptr) {
            if (curr->veri.sayfaSayisi > sayfaEsigi) {
                cout << "- [ID: " << curr->veri.id << "] " << curr->veri.ad
                     << " (" << curr->veri.sayfaSayisi << " sayfa)\n";
                bulundu = true;
            }
            curr = curr->next;
        }
        if (!bulundu) {
            cout << "Belirtilen esigi asan kitap bulunamadi.\n";
        }
    }

    // Dosya Islemleri: Alanlari '|' ayiraci ile metin dosyasina yazar ve geri okur.
    void dosyayaYazVeOku(const string& dosyaAdi) const {
        if (head == nullptr) {
            cout << "[BILGI] Dosyaya yazilacak kitap kaydi bulunmuyor.\n";
            return;
        }
        ofstream outFile(dosyaAdi);
        if (!outFile.is_open()) {
            cout << "[HATA] Dosya yazmak icin acilamadi: " << dosyaAdi << "\n";
            return;
        }
        KitapDugumu* curr = head;
        while (curr != nullptr) {
            outFile << curr->veri.id << "|"
                    << curr->veri.ad << "|"
                    << curr->veri.yazar << "|"
                    << curr->veri.sayfaSayisi << "\n";
            curr = curr->next;
        }
        outFile.close();
        cout << "[OK] Katalog '" << dosyaAdi << "' dosyasina basariyla yazildi.\n";

        ifstream inFile(dosyaAdi);
        if (!inFile.is_open()) {
            cout << "[HATA] Dosya okumak icin acilamadi!\n";
            return;
        }
        cout << "\n--- DOSYADAN OKUNAN KATALOG KAYITLARI ---\n";
        string satir;
        while (getline(inFile, satir)) {
            if (satir.empty()) continue;
            stringstream ss(satir);
            string idStr, ad, yazar, sayfaStr;
            getline(ss, idStr, '|');
            getline(ss, ad, '|');
            getline(ss, yazar, '|');
            getline(ss, sayfaStr, '|');
            cout << "ID: " << idStr << " | Kitap: " << ad
                 << " | Yazar: " << yazar << " | Sayfa: " << sayfaStr << "\n";
        }
        inFile.close();
    }

    Kitap* diziyeAktar(int& n) const {
        n = elemanSayisi;
        if (n == 0) return nullptr;
        Kitap* dizi = new Kitap[n];
        KitapDugumu* curr = head;
        int idx = 0;
        while (curr != nullptr) {
            dizi[idx++] = curr->veri;
            curr = curr->next;
        }
        return dizi;
    }

    void temizle() {
        while (head != nullptr) {
            KitapDugumu* temp = head;
            head = head->next;
            delete temp;
        }
        tail = nullptr;
        elemanSayisi = 0;
    }
};

struct DuyuruDugumu {
    string metin;
    DuyuruDugumu* next;
};

class DuyuruPanosu {
private:
    DuyuruDugumu* head;

public:
    DuyuruPanosu() : head(nullptr) {}

    ~DuyuruPanosu() {
        temizle();
    }

    void duyuruEkle(const string& metin) {
        DuyuruDugumu* yeni = new DuyuruDugumu{metin, nullptr};
        if (head == nullptr) {
            head = yeni;
            yeni->next = head;
        } else {
            DuyuruDugumu* curr = head;
            while (curr->next != head) {
                curr = curr->next;
            }
            curr->next = yeni;
            yeni->next = head;
        }
    }

    void tamTurListele() const {
        if (head == nullptr) {
            cout << "[BILGI] Duyuru panosu su an bos.\n";
            return;
        }
        cout << "\n--- DAIRESEL DUYURU PANOSU (TAM TUR) ---\n";
        DuyuruDugumu* curr = head;
        int no = 1;
        do {
            cout << "[Duyuru " << no++ << "] " << curr->metin << "\n";
            curr = curr->next;
        } while (curr != head);
        cout << "(Baslangic dugumune geri donuldu)\n";
    }

    void temizle() {
        if (head == nullptr) return;
        DuyuruDugumu* curr = head->next;
        while (curr != head) {
            DuyuruDugumu* silinecek = curr;
            curr = curr->next;
            delete silinecek;
        }
        delete head;
        head = nullptr;
    }
};

// ============================================================================
// MODUL 3: SIRALAMA VE ARAMA ALGORITMALARI (3. OGRENCI)
// Sunum Notu: Bagli listede dogrudan indeks erisimi O(n) oldugu icin veriler
// once diziye aktarilir. Bubble/Insertion Sort O(n^2), Quick Sort ortalama
// O(n log n) ve Binary Search ise O(log n) zaman karmasikliginda calisir.
// ============================================================================
void kitaplariYazdir(const Kitap* dizi, int n) {
    for (int i = 0; i < n; i++) {
        cout << "[ID: " << dizi[i].id << "] "
             << "Sayfa: " << dizi[i].sayfaSayisi
             << " | Kitap: " << dizi[i].ad
             << " (" << dizi[i].yazar << ")\n";
    }
}

void bubbleSortSayfa(Kitap* dizi, int n, long long& karsilastirma, long long& takas) {
    karsilastirma = 0;
    takas = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            karsilastirma++;
            if (dizi[j].sayfaSayisi > dizi[j + 1].sayfaSayisi) {
                Kitap temp = dizi[j];
                dizi[j] = dizi[j + 1];
                dizi[j + 1] = temp;
                takas++;
            }
        }
    }
}

void insertionSortSayfa(Kitap* dizi, int n, long long& karsilastirma, long long& kaydirma) {
    karsilastirma = 0;
    kaydirma = 0;
    for (int i = 1; i < n; i++) {
        Kitap anahtar = dizi[i];
        int j = i - 1;
        while (j >= 0) {
            karsilastirma++;
            if (dizi[j].sayfaSayisi > anahtar.sayfaSayisi) {
                dizi[j + 1] = dizi[j];
                kaydirma++;
                j--;
            } else {
                break;
            }
        }
        dizi[j + 1] = anahtar;
    }
}

int partitionID(Kitap* dizi, int low, int high, long long& karsilastirma, long long& takas) {
    int pivot = dizi[high].id;
    int i = low - 1;
    for (int j = low; j < high; j++) {
        karsilastirma++;
        if (dizi[j].id < pivot) {
            i++;
            Kitap temp = dizi[i];
            dizi[i] = dizi[j];
            dizi[j] = temp;
            takas++;
        }
    }
    Kitap temp = dizi[i + 1];
    dizi[i + 1] = dizi[high];
    dizi[high] = temp;
    takas++;
    return i + 1;
}

void quickSortID(Kitap* dizi, int low, int high, long long& karsilastirma, long long& takas) {
    if (low < high) {
        int pi = partitionID(dizi, low, high, karsilastirma, takas);
        quickSortID(dizi, low, pi - 1, karsilastirma, takas);
        quickSortID(dizi, pi + 1, high, karsilastirma, takas);
    }
}

int binarySearchID(const Kitap* dizi, int n, int arananId, int& adimSayisi) {
    int sol = 0;
    int sag = n - 1;
    adimSayisi = 0;
    while (sol <= sag) {
        adimSayisi++;
        int orta = sol + (sag - sol) / 2;
        if (dizi[orta].id == arananId) {
            return orta;
        }
        if (dizi[orta].id < arananId) {
            sol = orta + 1;
        } else {
            sag = orta - 1;
        }
    }
    return -1;
}

// ============================================================================
// MODUL 4: GRAF VE KAMPUS ROTA ANALIZI (4. OGRENCI)
// Sunum Notu: 6 kampus birimi dugum (vertex), yurume mesafeleri agirlikli
// kenar (edge) olarak 2B Komsuluk Matrisinde tutulur.
// ============================================================================
class KampusGrafi {
private:
    static const int BIRIM_SAYISI = 6;
    string birimler[BIRIM_SAYISI] = {
        "Merkez Kutuphane",
        "MYO Bilgisayar Lab",
        "Muhendislik Binasi",
        "Ogrenci Isleri",
        "Yemekhane ve Sosyal Alan",
        "Konferans Salonu"
    };
    int matris[BIRIM_SAYISI][BIRIM_SAYISI];

public:
    KampusGrafi() {
        for (int i = 0; i < BIRIM_SAYISI; i++) {
            for (int j = 0; j < BIRIM_SAYISI; j++) {
                matris[i][j] = 0;
            }
        }
        kenarEkle(0, 1, 120);
        kenarEkle(0, 2, 200);
        kenarEkle(0, 3, 150);
        kenarEkle(1, 2, 100);
        kenarEkle(1, 4, 180);
        kenarEkle(2, 5, 140);
        kenarEkle(3, 4, 90);
        kenarEkle(4, 5, 160);
    }

    void kenarEkle(int u, int v, int mesafe) {
        matris[u][v] = mesafe;
        matris[v][u] = mesafe;
    }

    void birimleriListele() const {
        cout << "\n--- KAMPUS BIRIMLERI ---\n";
        for (int i = 0; i < BIRIM_SAYISI; i++) {
            cout << "[" << i << "] " << birimler[i] << "\n";
        }
    }

    void matrisYazdir() const {
        cout << "\n--- KAMPUS KOMSULUK MATRISI (METRE) ---\n    ";
        for (int i = 0; i < BIRIM_SAYISI; i++) {
            cout << setw(6) << i;
        }
        cout << "\n";
        for (int i = 0; i < BIRIM_SAYISI; i++) {
            cout << "[" << i << "] ";
            for (int j = 0; j < BIRIM_SAYISI; j++) {
                cout << setw(6) << matris[i][j];
            }
            cout << "  (" << birimler[i] << ")\n";
        }
    }

    void bfs(int baslangic) const {
        if (baslangic < 0 || baslangic >= BIRIM_SAYISI) {
            cout << "[HATA] Gecersiz birim numarasi!\n";
            return;
        }
        bool ziyaret[BIRIM_SAYISI] = {false};
        int kuyruk[BIRIM_SAYISI];
        int front = 0, rear = 0;

        ziyaret[baslangic] = true;
        kuyruk[rear++] = baslangic;

        cout << "\n--- BFS GEZINMESI (Baslangic: " << birimler[baslangic] << ") ---\n";
        while (front < rear) {
            int u = kuyruk[front++];
            cout << "[" << u << "] " << birimler[u];
            for (int v = 0; v < BIRIM_SAYISI; v++) {
                if (matris[u][v] > 0 && !ziyaret[v]) {
                    ziyaret[v] = true;
                    kuyruk[rear++] = v;
                }
            }
            if (front < rear) cout << " -> ";
        }
        cout << "\n";
    }

    void dfsYardimci(int u, bool ziyaret[], bool& ilk) const {
        ziyaret[u] = true;
        if (!ilk) cout << " -> ";
        ilk = false;
        cout << "[" << u << "] " << birimler[u];
        for (int v = 0; v < BIRIM_SAYISI; v++) {
            if (matris[u][v] > 0 && !ziyaret[v]) {
                dfsYardimci(v, ziyaret, ilk);
            }
        }
    }

    void dfs(int baslangic) const {
        if (baslangic < 0 || baslangic >= BIRIM_SAYISI) {
            cout << "[HATA] Gecersiz birim numarasi!\n";
            return;
        }
        bool ziyaret[BIRIM_SAYISI] = {false};
        bool ilk = true;
        cout << "\n--- DFS GEZINMESI (Baslangic: " << birimler[baslangic] << ") ---\n";
        dfsYardimci(baslangic, ziyaret, ilk);
        cout << "\n";
    }

    void dijkstra(int kaynak, int hedef) const {
        if (kaynak < 0 || kaynak >= BIRIM_SAYISI || hedef < 0 || hedef >= BIRIM_SAYISI) {
            cout << "[HATA] Gecersiz kaynak veya hedef birim numarasi!\n";
            return;
        }
        int mesafe[BIRIM_SAYISI];
        bool islendi[BIRIM_SAYISI];
        int onceki[BIRIM_SAYISI];

        for (int i = 0; i < BIRIM_SAYISI; i++) {
            mesafe[i] = INT_MAX;
            islendi[i] = false;
            onceki[i] = -1;
        }
        mesafe[kaynak] = 0;

        for (int count = 0; count < BIRIM_SAYISI - 1; count++) {
            int minMesafe = INT_MAX;
            int u = -1;
            for (int v = 0; v < BIRIM_SAYISI; v++) {
                if (!islendi[v] && mesafe[v] <= minMesafe) {
                    minMesafe = mesafe[v];
                    u = v;
                }
            }
            if (u == -1) break;
            islendi[u] = true;

            for (int v = 0; v < BIRIM_SAYISI; v++) {
                if (!islendi[v] && matris[u][v] > 0 && mesafe[u] != INT_MAX &&
                    mesafe[u] + matris[u][v] < mesafe[v]) {
                    mesafe[v] = mesafe[u] + matris[u][v];
                    onceki[v] = u;
                }
            }
        }

        if (mesafe[hedef] == INT_MAX) {
            cout << "[BILGI] Secilen iki birim arasinda ulasilabilir rota yok.\n";
            return;
        }

        int rota[BIRIM_SAYISI];
        int adim = 0;
        for (int at = hedef; at != -1; at = onceki[at]) {
            rota[adim++] = at;
        }

        cout << "\n--- DIJKSTRA EN KISA ROTA SONUCU ---\n";
        cout << "Baslangic     : " << birimler[kaynak] << "\n";
        cout << "Hedef         : " << birimler[hedef] << "\n";
        cout << "En Kisa Mesafe: " << mesafe[hedef] << " metre\n";
        cout << "Izlenen Rota  : ";
        for (int i = adim - 1; i >= 0; i--) {
            cout << birimler[rota[i]];
            if (i > 0) cout << " -> ";
        }
        cout << "\n";
    }
};

// ============================================================================
// ORNEK VERI YUKLEME VE ADIM ADIM DEMO FONKSIYONLARI
// ============================================================================
void ornekVerileriYukle(KitapKatalogu& katalog, DuyuruPanosu& panosu,
                        OduncKuyrugu& kuyruk, IslemYigini& yigin) {
    katalog.sonaEkle({103, "Veri Yapilari ve Algoritmalar", "Ahmet Yilmaz", 420});
    katalog.sonaEkle({101, "C++ Programlama Sanati", "Mehmet Demir", 560});
    katalog.sonaEkle({105, "Ayrik Matematik", "Ayse Kaya", 310});
    katalog.sonaEkle({102, "Isletim Sistemleri", "Caner Ozturk", 490});
    katalog.sonaEkle({104, "Veritabani Yonetimi", "Zeynep Arslan", 275});

    panosu.duyuruEkle("Vize haftasi boyunca kutuphane 24 saat aciktir.");
    panosu.duyuruEkle("Odunc alinan kitaplarin iade suresi 15 gundur.");
    panosu.duyuruEkle("Yeni C++ ve Algoritma kaynaklari raflara eklendi.");

    kuyruk.enqueue("20250101", "Sami Deniz Tunali", "C++ Programlama Sanati");
    kuyruk.enqueue("20250102", "Onur Mert Damar", "Veri Yapilari ve Algoritmalar");
    kuyruk.enqueue("20250103", "Elif Yildiz", "Ayrik Matematik");

    yigin.push("Sistem baslatildi ve ornek veriler yuklendi.");
    yigin.push("5 adet ornek kitap kataloga eklendi.");
    yigin.push("3 ogrenci odunc kuyruguna kaydedildi.");

    cout << "[OK] Tum moduller icin ornek veriler basariyla bellege yuklendi!\n";
}

// Sunum Notu: Ciktilar ekrandan tasmadan incelenebilsin diye her modul arasinda duraklar.
void hizliTamDemo(KitapKatalogu& katalog, DuyuruPanosu& panosu,
                  OduncKuyrugu& kuyruk, IslemYigini& yigin, KampusGrafi& graf) {
    cout << "\n============================================================\n";
    cout << "           1. BOLUM: MODUL 1 (BAGLI LISTELER & DOSYA)       \n";
    cout << "============================================================\n";
    katalog.ileriListele();
    katalog.geriListele();
    katalog.analizYap(350);
    panosu.tamTurListele();
    katalog.dosyayaYazVeOku("katalog_kayitlari.txt");
    devamIcinBekle();

    cout << "\n============================================================\n";
    cout << "           2. BOLUM: MODUL 2 (STACK & QUEUE)                \n";
    cout << "============================================================\n";
    kuyruk.listele();
    yigin.listele();
    devamIcinBekle();

    cout << "\n============================================================\n";
    cout << "           3. BOLUM: MODUL 3 (SIRALAMA & ARAMA)             \n";
    cout << "============================================================\n";
    int n = 0;
    Kitap* dizi = katalog.diziyeAktar(n);
    if (dizi != nullptr && n > 0) {
        long long kars = 0, takas = 0;
        bubbleSortSayfa(dizi, n, kars, takas);
        cout << "\n[DEMO] Bubble Sort (Sayfa): Karsilastirma=" << kars << ", Takas=" << takas << "\n";

        quickSortID(dizi, 0, n - 1, kars, takas);
        cout << "[DEMO] Quick Sort (ID): Karsilastirma=" << kars << ", Takas=" << takas << "\n";

        int adim = 0;
        int idx = binarySearchID(dizi, n, 102, adim);
        if (idx != -1) {
            cout << "[DEMO] Binary Search (ID 102): Bulundu -> " << dizi[idx].ad << " (" << adim << " adimda)\n";
        }
        delete[] dizi;
    }
    devamIcinBekle();

    cout << "\n============================================================\n";
    cout << "           4. BOLUM: MODUL 4 (GRAF & DIJKSTRA)              \n";
    cout << "============================================================\n";
    graf.matrisYazdir();
    graf.bfs(0);
    graf.dfs(0);
    graf.dijkstra(0, 5);
    cout << "\n[OK] Hizli Tam Demo basariyla tamamlandi.\n";
    devamIcinBekle();
}

// ============================================================================
// ALT MENULER
// ============================================================================
void modul1Menu(KitapKatalogu& katalog, DuyuruPanosu& panosu, IslemYigini& yigin) {
    int secim;
    do {
        cout << "\n[MODUL 1: BAGLI LISTELER & DOSYA ISLEMLERI]\n";
        cout << "1. Kitap Basa Ekle (Cift Yonlu Bagli Liste)\n";
        cout << "2. Kitap Sona Ekle (Cift Yonlu Bagli Liste)\n";
        cout << "3. Kitap Araya Ekle (Hedef ID Oncesine)\n";
        cout << "4. Kitap Sil (ID ile)\n";
        cout << "5. Kitaplari Bastan Sona Listele (next ile Ileri)\n";
        cout << "6. Kitaplari Sondan Basa Listele (prev ile Ters)\n";
        cout << "7. Katalog Istatistik Analizi (Toplam, Ortalama, Min, Max, Filtre)\n";
        cout << "8. Dairesel Bagli Liste Duyuru Panosunu Goruntule / Ekle\n";
        cout << "9. Katalogu Dosyaya Yaz (ofstream) ve Dosyadan Oku (ifstream)\n";
        cout << "0. Ana Menuye Don\n";
        secim = tamSayiOku("Alt Seciminiz: ");

        if (secim == 1 || secim == 2 || secim == 3) {
            int hedefId = 0;
            if (secim == 3) {
                hedefId = tamSayiOku("Hangi kitap ID'sinin oncesine eklensin?: ");
            }
            Kitap k;
            k.id = tamSayiOku("Kitap ID: ");
            k.ad = metinOku("Kitap Adi (Turkce karakter kullanmayiniz): ");
            k.yazar = metinOku("Yazar Adi (Turkce karakter kullanmayiniz): ");
            k.sayfaSayisi = tamSayiOku("Sayfa Sayisi: ");
            if (k.sayfaSayisi <= 0) {
                cout << "[HATA] Sayfa sayisi 0'dan buyuk olmalidir!\n";
                continue;
            }
            if (secim == 1) {
                if (katalog.basaEkle(k)) {
                    cout << "[+] Kitap basariyla basa eklendi: " << k.ad << "\n";
                    yigin.push("Kitap basa eklendi: ID " + to_string(k.id) + " - " + k.ad);
                } else {
                    cout << "[HATA] Bu kitap ID zaten mevcut!\n";
                }
            } else if (secim == 2) {
                if (katalog.sonaEkle(k)) {
                    cout << "[+] Kitap basariyla sona eklendi: " << k.ad << "\n";
                    yigin.push("Kitap sona eklendi: ID " + to_string(k.id) + " - " + k.ad);
                } else {
                    cout << "[HATA] Bu kitap ID zaten mevcut!\n";
                }
            } else {
                string hata;
                if (katalog.arayaEkleOncesine(hedefId, k, hata)) {
                    cout << "[+] Kitap basariyla ID " << hedefId << " oncesine eklendi: " << k.ad << "\n";
                    yigin.push("Kitap araya eklendi: ID " + to_string(k.id) + " (ID " + to_string(hedefId) + " oncesi)");
                } else {
                    cout << "[HATA] " << hata << "\n";
                }
            }
        } else if (secim == 4) {
            int id = tamSayiOku("Silinecek Kitap ID: ");
            Kitap silinen;
            if (katalog.idIleSil(id, silinen)) {
                cout << "[-] Silinen kitap: " << silinen.ad << " (ID: " << silinen.id << ")\n";
                yigin.push("Kitap silindi: ID " + to_string(silinen.id) + " - " + silinen.ad);
            } else {
                cout << "[HATA] Belirtilen ID bulunamadi!\n";
            }
        } else if (secim == 5) {
            katalog.ileriListele();
        } else if (secim == 6) {
            katalog.geriListele();
        } else if (secim == 7) {
            int esik = tamSayiOku("Filtrelenecek minimum sayfa esigi: ");
            katalog.analizYap(esik);
        } else if (secim == 8) {
            cout << "1. Duyurulari Tam Tur Listele\n2. Yeni Duyuru Ekle\n";
            int alt = tamSayiOku("Secim: ");
            if (alt == 1) {
                panosu.tamTurListele();
            } else if (alt == 2) {
                string duyuru = metinOku("Duyuru metni (Turkce karakter kullanmayiniz): ");
                panosu.duyuruEkle(duyuru);
                cout << "[+] Duyuru dairesel listeye eklendi.\n";
                yigin.push("Yeni duyuru eklendi: " + duyuru);
            } else {
                cout << "[HATA] Gecersiz secim!\n";
            }
        } else if (secim == 9) {
            katalog.dosyayaYazVeOku("katalog_kayitlari.txt");
            yigin.push("Kitap katalogu dosyaya yazildi ve okundu.");
        } else if (secim != 0) {
            cout << "[HATA] Gecersiz secim! Lutfen 0-9 arasi bir deger giriniz.\n";
        }
    } while (secim != 0);
}

void modul2Menu(OduncKuyrugu& kuyruk, IslemYigini& yigin) {
    int secim;
    do {
        cout << "\n[MODUL 2: YIGIN (STACK) & KUYRUK (QUEUE)]\n";
        cout << "1. Odunc Sirasina Ogrenci Ekle (Queue Enqueue)\n";
        cout << "2. Siradaki Ogrenciye Kitap Ver ve Cikar (Queue Dequeue)\n";
        cout << "3. Bekleyen Ogrenci Kuyrugunu Listele (FIFO)\n";
        cout << "4. Islem Gecmisi Yiginini Goruntule (Stack LIFO)\n";
        cout << "5. En Son Yapilan Islemi Gor (Stack Peek/Top)\n";
        cout << "6. Son Islemi Geri Al / Yigindan Cikar (Stack Pop/Undo)\n";
        cout << "0. Ana Menuye Don\n";
        secim = tamSayiOku("Alt Seciminiz: ");

        if (secim == 1) {
            string no = metinOku("Ogrenci Numarasi: ");
            string ad = metinOku("Ogrenci Ad Soyad (Turkce karakter kullanmayiniz): ");
            string kitap = metinOku("Talep Edilen Kitap Adi (Turkce karakter kullanmayiniz): ");
            kuyruk.enqueue(no, ad, kitap);
            cout << "[+] Ogrenci odunc kuyruguna eklendi.\n";
            yigin.push("Kuyruga eklendi: " + no + " - " + ad);
        } else if (secim == 2) {
            OgrenciKuyrukDugumu cikan;
            if (kuyruk.dequeue(cikan)) {
                cout << "[OK] Hizmet verildi ve kuyruktan cikarildi: "
                     << cikan.ogrenciNo << " - " << cikan.adSoyad
                     << " (Kitap: " << cikan.talepEdilenKitap << ")\n";
                yigin.push("Kuyruktan hizmet verildi: " + cikan.ogrenciNo + " - " + cikan.adSoyad);
            } else {
                cout << "[BILGI] Kuyruk bos, islem yapilacak ogrenci yok.\n";
            }
        } else if (secim == 3) {
            kuyruk.listele();
        } else if (secim == 4) {
            yigin.listele();
        } else if (secim == 5) {
            string enUst;
            if (yigin.peek(enUst)) {
                cout << "[PEEK/TOP] En son yapilan islem: " << enUst << "\n";
            } else {
                cout << "[BILGI] Islem gecmisi yigini bos.\n";
            }
        } else if (secim == 6) {
            string cikarilan;
            if (yigin.pop(cikarilan)) {
                cout << "[POP/UNDO] Yigindan cikarilan islem: " << cikarilan << "\n";
            } else {
                cout << "[BILGI] Yigin bos, geri alinacak islem yok.\n";
            }
        } else if (secim != 0) {
            cout << "[HATA] Gecersiz secim! Lutfen 0-6 arasi bir deger giriniz.\n";
        }
    } while (secim != 0);
}

void modul3Menu(const KitapKatalogu& katalog) {
    int secim;
    do {
        cout << "\n[MODUL 3: SIRALAMA VE ARAMA ALGORITMALARI]\n";
        cout << "1. Bubble Sort vs Insertion Sort (Sayfa Sayisina Gore Karsilastirma)\n";
        cout << "2. Quick Sort (ID'ye Gore) ve Binary Search (Ikili Arama)\n";
        cout << "0. Ana Menuye Don\n";
        secim = tamSayiOku("Alt Seciminiz: ");

        if (secim == 1) {
            int n = 0;
            Kitap* dizi1 = katalog.diziyeAktar(n);
            if (dizi1 == nullptr || n == 0) {
                cout << "[BILGI] Siralama icin katalogda kitap bulunmuyor.\n";
                continue;
            }
            Kitap* dizi2 = katalog.diziyeAktar(n);

            long long bubbleKars = 0, bubbleTakas = 0;
            bubbleSortSayfa(dizi1, n, bubbleKars, bubbleTakas);

            long long insKars = 0, insKaydirma = 0;
            insertionSortSayfa(dizi2, n, insKars, insKaydirma);

            cout << "\n--- SAYFA SAYISINA GORE SIRALAMA SONUCU (KUCUKTEN BUYUGE) ---\n";
            kitaplariYazdir(dizi1, n);

            cout << "\n--- ALGORITMA PERFORMANS RAPORU ---\n";
            cout << "Bubble Sort    -> Karsilastirma: " << bubbleKars << " | Takas: " << bubbleTakas << "\n";
            cout << "Insertion Sort -> Karsilastirma: " << insKars << " | Kaydirma: " << insKaydirma << "\n";

            delete[] dizi1;
            delete[] dizi2;
        } else if (secim == 2) {
            int n = 0;
            Kitap* dizi = katalog.diziyeAktar(n);
            if (dizi == nullptr || n == 0) {
                cout << "[BILGI] Siralama ve arama icin katalogda kitap bulunmuyor.\n";
                continue;
            }
            long long quickKars = 0, quickTakas = 0;
            quickSortID(dizi, 0, n - 1, quickKars, quickTakas);

            cout << "\n--- QUICK SORT (ID'YE GORE SIRALI DIZI) ---\n";
            kitaplariYazdir(dizi, n);
            cout << "Quick Sort -> Karsilastirma: " << quickKars << " | Takas: " << quickTakas << "\n";

            int arananId = tamSayiOku("\nBinary Search ile aranacak Kitap ID: ");
            int adimSayisi = 0;
            int indeks = binarySearchID(dizi, n, arananId, adimSayisi);
            if (indeks != -1) {
                cout << "[BULUNDU] Indeks: " << indeks
                     << " | Kitap: " << dizi[indeks].ad
                     << " | Yazar: " << dizi[indeks].yazar
                     << " | Sayfa: " << dizi[indeks].sayfaSayisi
                     << " (Adim sayisi: " << adimSayisi << ")\n";
            } else {
                cout << "[BULUNAMADI] ID " << arananId << " katalogda mevcut degil."
                     << " (Adim sayisi: " << adimSayisi << ")\n";
            }
            delete[] dizi;
        } else if (secim != 0) {
            cout << "[HATA] Gecersiz secim! Lutfen 0-2 arasi bir deger giriniz.\n";
        }
    } while (secim != 0);
}

void modul4Menu(const KampusGrafi& graf) {
    int secim;
    do {
        cout << "\n[MODUL 4: GRAF (GRAPH) VERI YAPISI & KAMPUS ROTA ANALIZI]\n";
        cout << "1. Kampus Binalari Komsuluk Matrisini Goruntule (2B Dizi)\n";
        cout << "2. Graf BFS (Genislik Oncelikli Arama) Gezinmesi\n";
        cout << "3. Graf DFS (Derinlik Oncelikli Arama) Gezinmesi\n";
        cout << "4. Iki Kampus Binasi Arasi En Kisa Rota (Dijkstra Algoritmasi)\n";
        cout << "0. Ana Menuye Don\n";
        secim = tamSayiOku("Alt Seciminiz: ");

        if (secim == 1) {
            graf.matrisYazdir();
        } else if (secim == 2) {
            graf.birimleriListele();
            int bas = tamSayiOku("BFS Baslangic Birim No (0-5): ");
            graf.bfs(bas);
        } else if (secim == 3) {
            graf.birimleriListele();
            int bas = tamSayiOku("DFS Baslangic Birim No (0-5): ");
            graf.dfs(bas);
        } else if (secim == 4) {
            graf.birimleriListele();
            int kaynak = tamSayiOku("Baslangic Birim No (0-5): ");
            int hedef = tamSayiOku("Hedef Birim No (0-5): ");
            graf.dijkstra(kaynak, hedef);
        } else if (secim != 0) {
            cout << "[HATA] Gecersiz secim! Lutfen 0-4 arasi bir deger giriniz.\n";
        }
    } while (secim != 0);
}

// ============================================================================
// ANA PROGRAM (MAIN)
// Sunum Notu: Kullanici [0] ile cikis yaptiginda tum veri yapilarinin
// destructor (~) ve temizle() metotlari cagrilarak bellek sizintisi onlenir.
// ============================================================================
int main() {
    KitapKatalogu katalog;
    DuyuruPanosu panosu;
    OduncKuyrugu kuyruk;
    IslemYigini yigin;
    KampusGrafi graf;

    ornekVerileriYukle(katalog, panosu, kuyruk, yigin);

    int secim;
    do {
        cout << "\n============================================================\n";
        cout << "DOGUS UNIVERSITESI MYO BLP 205 VERI YAPILARI FINAL PROJESI\n";
        cout << "KAMPUS KUTUPHANE VE OGRENCI HIZMETLERI OTOMASYONU (C++)\n";
        cout << "============================================================\n";
        cout << "[1] MODUL 1 (1. Ogrenci): Bagli Listeler (Cift Yonlu & Dairesel) ve Dosya\n";
        cout << "[2] MODUL 2 (2. Ogrenci): Yigin (Stack Undo) ve Kuyruk (Queue Sira)\n";
        cout << "[3] MODUL 3 (3. Ogrenci): Siralama ve Arama Algoritmalari\n";
        cout << "[4] MODUL 4 (4. Ogrenci): Graf (Graph Matris, BFS, DFS, En Kisa Yol)\n";
        cout << "[5] HIZLI TAM DEMO: 4 Modulun Tum Fonksiyonlarini Bolum Bolum Goster\n";
        cout << "[6] KITAP LISTESINI GOSTER (Hizli Katalog Goruntuleme)\n";
        cout << "[0] Bellegi Temizle (delete) ve Cikis\n";
        secim = tamSayiOku("Seciminiz: ");

        switch (secim) {
            case 1:
                modul1Menu(katalog, panosu, yigin);
                break;
            case 2:
                modul2Menu(kuyruk, yigin);
                break;
            case 3:
                modul3Menu(katalog);
                break;
            case 4:
                modul4Menu(graf);
                break;
            case 5:
                hizliTamDemo(katalog, panosu, kuyruk, yigin, graf);
                break;
            case 6:
                katalog.ileriListele();
                break;
            case 0:
                katalog.temizle();
                panosu.temizle();
                kuyruk.temizle();
                yigin.temizle();
                cout << "[OK] Tum dinamik bellek dugumleri delete edildi. Program sonlandirildi.\n";
                break;
            default:
                cout << "[HATA] Gecersiz secim! Lutfen 0-6 arasi bir secenek giriniz.\n";
        }
    } while (secim != 0);

    return 0;
}