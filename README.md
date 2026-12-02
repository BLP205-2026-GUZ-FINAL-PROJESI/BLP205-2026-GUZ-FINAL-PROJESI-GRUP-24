# BLP205-2026-GUZ-FINAL-PROJESI-GRUP-24
# BLP205-2026-GUZ-FINAL-PROJESI-GRUP-24

## Kampus Kutuphane ve Ogrenci Hizmetleri Otomasyonu (C++11)

Bu proje, **Dogus Universitesi MYO BLP 205 Veri Yapilari** dersi final projesi kapsaminda **Grup 24** tarafindan gelistirilmistir. Sistem, bir kampus kutuphanesinin kitap katalogu yonetimini, ogrenci odunc alma kuyrugunu, islem gecmisi takibini, siralama/arama performans analizlerini ve kampus ici en kisa rota hesaplamalarini C++11 veri yapilari kullanarak gerceklestirir.

---

### Grup Uyeleri ve Modul Dagilimi

| Sira | Ad Soyad | Ogrenci No | Sorumlu Oldugu Modul | Veri Yapilari / Algoritmalar |
| :--- | :--- | :--- | :--- | :--- |
| 1 | [Bünyamim Ege Yavuz] | [202507012115] | **Modul 1** | Cift Yonlu Bagli Liste, Dairesel Bagli Liste, Dosya Islemleri (`fstream`) |
| 2 | [Sami Deniz Tunalı] | [202507012028] | **Modul 2** | Dinamik Yigin (`Stack` - LIFO) ve Dinamik Kuyruk (`Queue` - FIFO) |
| 3 | [Onur Mert Damar] | [202507012065] | **Modul 3** | Bubble Sort, Insertion Sort, Quick Sort, Binary Search |
| 4 | [Ali Orkun Sarıdağ] | [202507012071] | **Modul 4** | Graf (`Graph` Komsuluk Matrisi), BFS, DFS, Dijkstra En Kisa Yol |

---

### Proje Modulleri ve Teknik Ozellikler

* **Modul 1 - Bagli Listeler ve Dosya Islemleri:**
  * Kitap katalogu icin **Cift Yonlu Dogrusal Bagli Liste** (`head` ve `tail` isaretcileri ile ileri/geri gezinme, basa/sona/araya ekleme, ID ile silme ve istatistik analizi).
  * Kutuphane duyurulari icin **Tek Yonlu Dairesel Bagli Liste** (tam tur gezinme).
  * Katalog kayitlarinin `katalog_kayitlari.txt` dosyasina `|` ayraci ile yazilmasi ve geri okunmasi.
* **Modul 2 - Yigin (Stack) ve Kuyruk (Queue):**
  * Odunc kitap bekleyen ogrenciler icin bagli liste tabanli **Dinamik Kuyruk (`OduncKuyrugu`)** (`enqueue` ve `dequeue` islemleri $O(1)$).
  * Sistemdeki tum islemleri kaydeden ve geri alabilen bagli liste tabanli **Dinamik Yigin (`IslemYigini`)** (`push`, `pop/undo`, `peek` islemleri $O(1)$).
* **Modul 3 - Siralama ve Arama Algoritmalari:**
  * Bagli listeden dinamik diziye aktarilan kitap verileri uzerinde **Bubble Sort** ve **Insertion Sort** algoritmalarinin karsilastirma ve takas/kaydirma sayilarinin analizi ($O(n^2)$).
  * **Quick Sort** ($O(n \log n)$) ile ID'ye gore siralama ve sirali dizi uzerinde **Binary Search** ($O(\log n)$) ile adim sayisi olcumlu kitap arama.
* **Modul 4 - Graf ve Kampus Rota Analizi:**
  * 6 kampus birimini ve aralarindaki yurume mesafelerini tutan 2 boyutlu **Komsuluk Matrisi (`KampusGrafi`)**.
  * Kampus birimleri uzerinde **BFS** (Genislik Oncelikli Arama) ve **DFS** (Derinlik Oncelikli Arama) gezinmeleri.
  * Iki kampus birimi arasindaki en kisa yurume rotasini ve toplam mesafeyi hesaplayan **Dijkstra Algoritmasi**.

---

### Derleme ve Calistirma Talimatlari

Proje harici bir kutuphane gerektirmeden standart **C++11** derleyicisi (`g++`) ile calisir.

1. **Derleme:**
   ```bash
   g++ -std=c++11 main.cpp -o kutuphane
