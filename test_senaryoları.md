# TEST SENARYOLARI VE DOGRULAMA RAPORU (GRUP 24)

**Ders:** BLP 205 - Veri Yapilari  
**Proje:** Kampus Kutuphane ve Ogrenci Hizmetleri Otomasyonu (C++11)  
**Test Ortami:** Windows 11 / g++ (`-std=c++11`) / Turkce Karakter Uyumlu Konsol

---

## 1. Modul 1: Bagli Listeler ve Dosya Islemleri Testleri
**Sorumlu:** Bunyamin Ege Yavuz (`202507012115`)

| Test ID | Test Adi | Girdi / Islem Adimi | Beklenen Cikti | Durum |
| :--- | :--- | :--- | :--- | :--- |
| **T-1.1** | Basa / Sona / Araya Kitap Ekleme | ID `101` (basa), ID `102` (sona), ID `105` (2. siraya) eklenir | `head` ve `tail` isaretcileri guncellenir; liste sirasi `101 -> 105 -> 102` olur | Basarili |
| **T-1.2** | Cift Yonlu Ileri & Geri Gezinme | `next` ile bastan sona, `prev` ile sondan basa listeleme calistirilir | Kayitlar once artan sirada, ardindan tam tersi sirada eksiksiz listelenir | Basarili |
| **T-1.3** | ID ile Kitap Silme ve Hata Kontrolu | Var olan ID `105` silinir; ardindan olmayan ID `999` silinmeye calisilir | `105` bellekten (`delete`) silinir; `999` icin `[HATA] Kayit bulunamadi` uyarisi verilir | Basarili |
| **T-1.4** | Dairesel Duyuru Panosu | 3 duyuru eklenir ve tam tur gezinme secilir | Son duyurudan sonra `head` dugumune donulerek dongusel tam tur tamamlanir | Basarili |
| **T-1.5** | Dosyaya Kaydetme ve Geri Yukleme | Katalog `katalog_kayitlari.txt` dosyasina yazilir, liste sifirlanip dosyadan okunur | `|` ayraci ile yazilan tum kitap alanlari kayipsiz olarak tekrar bagli listeye yuklenir | Basarili |

---

## 2. Modul 2: Yigin (Stack) ve Kuyruk (Queue) Testleri
**Sorumlu:** Sami Deniz Tunali (`202507012028`)

| Test ID | Test Adi | Girdi / Islem Adimi | Beklenen Cikti | Durum |
| :--- | :--- | :--- | :--- | :--- |
| **T-2.1** | Kuyruga Ogrenci Ekleme (`Enqueue`) | Sirasiyla `202501` (Ali), `202502` (Ayse) odunc kuyruguna eklenir | `frontNode` Ali'yi, `rearNode` Ayse'yi gosterir; FIFO sirasi korunur | Basarili |
| **T-2.2** | Kuyruktan Hizmet Verme (`Dequeue`) | Siradaki ogrenciye kitap verilir (`dequeue`) | Ilk giren `202501` (Ali) kuyruktan cikarilir, siranin basina Ayse gecer | Basarili |
| **T-2.3** | Bos Kuyruk Kontrolu (`Underflow`) | Kuyruk tamamen bosaltildiktan sonra tekrar `dequeue` cagrilir | Program cokmez; `[BILGI] Kuyruk bos, islem yapilacak ogrenci yok` mesaji doner | Basarili |
| **T-2.4** | Yigin `Peek` ve `Pop / Undo` | 3 islem `push` edildikten sonra once `peek`, ardindan `pop` calistirilir | `peek` son islemi silmeden gosterir; `pop` son islemi yigindan cikarip bellegi serbest birakir | Basarili |
| **T-2.5** | Bos Yigin Kontrolu | Yigin bos iken `pop` veya `peek` secilir | `[BILGI] Islem gecmisi yigini bos` uyarisi verilir ve guvenli sekilde menuye donulur | Basarili |

---

## 3. Modul 3: Siralama ve Arama Algoritmalari Testleri
**Sorumlu:** Onur Mert Damar (`202507012065`)

| Test ID | Test Adi | Girdi / Islem Adimi | Beklenen Cikti | Durum |
| :--- | :--- | :--- | :--- | :--- |
| **T-3.1** | Bubble Sort Performans Olcumu | Katalogdaki kitaplar sayfa sayisina gore `Bubble Sort` ile siralanir | Kucukten buyuge sirali liste ve toplam karsilastirma / takas (`swap`) sayisi ekrana yazdirilir | Basarili |
| **T-3.2** | Insertion Sort Performans Olcumu | Ayni veri seti sayfa sayisina gore `Insertion Sort` ile siralanir | Sirali liste ve karsilastirma / kaydirma (`shift`) sayisi gosterilir | Basarili |
| **T-3.3** | Quick Sort ile ID Siralama | Karisik ID'li kitap dizisi `Quick Sort` ($O(n \log n)$) ile siralanir | Tum kitaplar ID numarasina gore artan sirada duzenlenir | Basarili |
| **T-3.4** | Binary Search Basarili & Basarisiz Arama | Quick Sort sonrasi mevcut bir ID (`103`) ve olmayan bir ID (`888`) aranir | `103` kac adimda bulunduguyla birlikte gosterilir; `888` icin bulunamadi mesaji doner | Basarili |

---

## 4. Modul 4: Graf ve Kampus Rota Analizi Testleri
**Sorumlu:** Ali Orkun Saridag (`202507012071`)

| Test ID | Test Adi | Girdi / Islem Adimi | Beklenen Cikti | Durum |
| :--- | :--- | :--- | :--- | :--- |
| **T-4.1** | Komsuluk Matrisi Goruntuleme | 6 kampus birimi arasindaki kenar agirliklari matris olarak yazdirilir | `6x6` boyutunda simetrik yurume mesafesi matrisi duzgun hizalanmis sekilde listelenir | Basarili |
| **T-4.2** | BFS & DFS Graf Gezinmeleri | Baslangic dugumu `0` (Ana Kutuphane) secilerek `BFS` ve `DFS` calistirilir | Tum bagli kampus birimlerine tekrar dusmeden ziyaret sirasiyla ulasilir | Basarili |
| **T-4.3** | Dijkstra En Kisa Rota Hesabi | Baslangic `0` (Ana Kutuphane), hedef `5` (Yurtlar Bolgesi) secilir | Ara duraklari iceren en kisa guzergah ve toplam metre cinsinden mesafe hesaplanir | Basarili |
| **T-4.4** | Ayni Baslangic ve Hedef Kontrolu | Baslangic ve hedef dugum ayni (`2 -> 2`) secilir | Toplam mesafe `0 metre` olarak raporlanir ve donguye girilmez | Basarili |

---

## 5. Entegrasyon ve Giris Dogrulama Testleri

| Test ID | Test Adi | Girdi / Islem Adimi | Beklenen Cikti | Durum |
| :--- | :--- | :--- | :--- | :--- |
| **T-5.1** | Hizli Tam Demo Modu | Ana menuden `[5]` secenegi calistirilir | 4 modulun tamamini sirayla test eden otomatik senaryo hatasiz tamamlanir | Basarili |
| **T-5.2** | Hatali Veri Girisi Korumasi | Sayi beklenen menuye harf (`abc`) girilir | Sonsuz donguye girilmez; `[HATA] Gecersiz giris! Lutfen bir tam sayi giriniz` uyarisi verilir | Basarili |
