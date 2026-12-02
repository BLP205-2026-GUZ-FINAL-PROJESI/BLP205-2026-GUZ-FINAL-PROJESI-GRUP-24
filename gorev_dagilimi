# GOREV DAGILIMI VE PROJE PLANI (GRUP 24)

**Ders:** BLP 205 - Veri Yapilari  
**Kurum:** Dogus Universitesi Meslek Yuksekokulu  
**Proje Adi:** Kampus Kutuphane ve Ogrenci Hizmetleri Otomasyonu (C++11)  
**Teslim Tarihi:** 6 Aralik 2026

---

## 1. Grup Uyeleri ve Sorumluluk Tablosu

| Sira | Ad Soyad | Ogrenci No | Sorumlu Oldugu Modul | Gelistirilen Veri Yapilari ve Algoritmalar |
| :--- | :--- | :--- | :--- | :--- |
| 1 | Bunyamin Ege Yavuz | 202507012115 | **Modul 1** | Cift Yonlu Dogrusal Bagli Liste, Tek Yonlu Dairesel Bagli Liste, Dosya Islemleri (`ofstream` / `ifstream`) |
| 2 | Sami Deniz Tunali | 202507012028 | **Modul 2** | Dinamik Bagli Liste Tabanli Yigin (`Stack` - LIFO) ve Kuyruk (`Queue` - FIFO) |
| 3 | Onur Mert Damar | 202507012065 | **Modul 3** | Bubble Sort, Insertion Sort, Quick Sort ve Binary Search |
| 4 | Ali Orkun Saridag | 202507012071 | **Modul 4** | Graf (`Graph` Komsuluk Matrisi), BFS, DFS ve Dijkstra En Kisa Yol Algoritmasi |

---

## 2. Modul Bazli Detayli Gorev ve Kod Sorumluluklari

### Modul 1: Bagli Listeler ve Dosya Islemleri
* **Sorumlu Uye:** Bunyamin Ege Yavuz (`202507012115`)
* **Kod Siniflari ve Fonksiyonlar:** `Kitap`, `KitapDugumu`, `KitapKatalogu`, `DuyuruDugumu`, `DuyuruPanosu`, `modul1Menu()`
* **Yapilan Isler:**
  * Kitap katalogu icin `head` ve `tail` isaretcili Cift Yonlu Bagli Liste tasarimi (basa, sona, araya ekleme ve ID ile silme).
  * `next` ile bastan sona, `prev` ile sondan basa gezinme ve tek geciste katalog istatistik analizi.
  * Kutuphane duyurulari icin Tek Yonlu Dairesel Bagli Liste yapisi ve tam tur listeleme.
  * Katalog verilerinin `katalog_kayitlari.txt` dosyasina `|` ayraci ile yazilmasi ve geri okunmasi.

### Modul 2: Yigin (Stack) ve Kuyruk (Queue)
* **Sorumlu Uye:** Sami Deniz Tunali (`202507012028`)
* **Kod Siniflari ve Fonksiyonlar:** `IslemDugumu`, `IslemYigini`, `OgrenciKuyrukDugumu`, `OduncKuyrugu`, `modul2Menu()`
* **Yapilan Isler:**
  * Sabit boyut siniri olmamasi icin dinamik bagli liste tabanli Yigin (`IslemYigini`) yapisi (`push`, `pop/undo`, `peek/top`, `listele` - $O(1)$).
  * Odunc kitap talepleri icin `frontNode` ve `rearNode` isaretcili dinamik Kuyruk (`OduncKuyrugu`) yapisi (`enqueue`, `dequeue`, `listele` - $O(1)$).
  * Sistem genelinde yapilan kitap ekleme, silme ve dosya islemlerinin otomatik olarak islem gecmisi yiginina entegre edilmesi.

### Modul 3: Siralama ve Arama Algoritmalari
* **Sorumlu Uye:** Onur Mert Damar (`202507012065`)
* **Kod Fonksiyonlari:** `diziyeAktar()`, `bubbleSortSayfa()`, `insertionSortSayfa()`, `partitionID()`, `quickSortID()`, `binarySearchID()`, `modul3Menu()`
* **Yapilan Isler:**
  * Cift yonlu bagli listedeki kitap verilerinin dinamik diziye aktarilmasi ve bellek yonetimi (`delete[]`).
  * Sayfa sayisina gore `Bubble Sort` ve `Insertion Sort` algoritmalarinin karsilastirma ve takas/kaydirma sayilarinin olculmesi.
  * Kitap ID numarasina gore `Quick Sort` ile siralama ve sirali dizi uzerinde adim sayisi olcumlu `Binary Search` aramasi.

### Modul 4: Graf ve Kampus Rota Analizi
* **Sorumlu Uye:** Ali Orkun Saridag (`202507012071`)
* **Kod Sinifi ve Fonksiyonlar:** `KampusGrafi`, `kenarEkle()`, `matrisYazdir()`, `bfs()`, `dfs()`, `dijkstra()`, `modul4Menu()`
* **Yapilan Isler:**
  * 6 kampus birimi ve aralarindaki yurume mesafelerinin 2 boyutlu Komsuluk Matrisi (`6x6`) ile modellenmesi.
  * Kampus birimleri uzerinde Genislik Oncelikli Arama (`BFS`) ve Derinlik Oncelikli Arama (`DFS`) gezinmeleri.
  * Iki kampus birimi arasindaki en kisa yurume rotasini ve toplam mesafeyi hesaplayan `Dijkstra` algoritmasi.

---

## 3. Ortak Ekip Calismasi ve GitHub Akisi

* **Entegrasyon ve Test:** Tum modullerin `main.cpp` icinde tek menu altinda birlestirilmesi, bellek sizintisi (`delete`) kontrolleri ve `hizliTamDemo()` test akisi tum grup uyeleri tarafindan dogrulanmistir.
* **Dokumantasyon ve Sunum:** `README.md`, `GOREV_DAGILIMI.md`, `TEST_SENARYOLARI.md` dosyalari ve program ekran goruntuleri (`screenshots/`) ekip olarak hazirlanmistir.
