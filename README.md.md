# 🖥️ CPU Süreç Zamanlayıcı Simülasyonu (C)

Tek çekirdekli bir işlemcinin (CPU) süreç zamanlama kararlarını **FCFS**, **SJF (Kesintisiz)** ve **Round Robin** algoritmalarıyla simüle eden C programıdır.

Bu proje, **Algoritma ve Programlama** dersi kapsamında geliştirilmiş olup; bellek yönetimi, değişken kapsamı/ömrü, işaretçiler (pointers) ve paralel dizilerle veri tutarlılığı prensiplerini temel alır.

---

## 📋 Proje Kısıtları ve Mimari Özellikler

- **İzin Verilen Tek Kütüphane:** `<stdio.h>`
- **Kullanılmayan Yapılar:** `struct`, `malloc`/`free` ve izin verilenler dışındaki global değişkenler kullanılmamıştır.
- **Veri Yapısı:** Süreç verileri paralel diziler (`no[]`, `gelis[]`, `cpu[]`, `bitis[]`, `donus[]`, `bekleme[]`) üzerinden indis tutarlılığı korunarak yönetilir.
- **İşaretçi (Pointer) Kullanımı:** Fonksiyonlardan birden fazla sonuç döndürmek (`ortalamalar`) ve dizileri aktarmak için adresle aktarım (by-reference) uygulanmıştır.
- **Static Lokal Değişken:** `gantt_ekle` fonksiyonu içinde önceki süreci hatırlayarak bağlam değişimini saymak için kullanılmıştır.

---

## ⚙️ Simüle Edilen Algoritmalar

1. **FCFS (First Come First Served):** Süreçler geliş zamanına göre (eşitlikte süreç numarası küçük olan önce) sıralanır ve kesintisiz çalışır.
2. **SJF (Shortest Job First - Kesintisiz):** CPU her boşaldığında gelmiş ve bitmemiş süreçler arasından CPU süresi en kısa olan seçilir. Eşitlikte erken geliş zamanı, ardından küçük süreç numarası tercih edilir.
3. **Round Robin (Tur Tabanlı):** Süreçler $P_1, P_2, \dots, P_n$ sırasıyla dairesel turlarla dolaşılır. Hazır süreç en fazla `quantum` süresi kadar çalışır. Bir turda hiçbir süreç çalışmazsa saat en erken geliş zamanına ilerletilir ve `[BOS]` bloğu eklenir.

---

## 🚀 Derleme ve Çalıştırma

Kodu GCC veya herhangi bir standart C derleyicisi ile derleyip çalıştırabilirsiniz:

```bash
gcc main.c -o cpu_scheduler
./cpu_scheduler
```

---

## 💻 Örnek Girdi ve Çıktı

### Örnek Girdi
```text
Surec sayisini giriniz: 3
P1 gelis zamani ve CPU suresi: 0 5
P2 gelis zamani ve CPU suresi: 2 3
P3 gelis zamani ve CPU suresi: 4 2
Round Robin zaman dilimi (quantum): 2
```

### Örnek Çıktı Özeti
```text
========================================
ALGORITMA: FCFS
========================================
Gantt Semasi:
[P1 0-5] [P2 5-8] [P3 8-10] 

Surec   Gelis   CPU     Bitis   Donus   Bekleme
P1      0       5       5       5       0
P2      2       3       8       6       3
P3      4       2       10      6       4

Ortalama Bekleme Suresi : 2.33
Ortalama Donus Suresi   : 5.67
Baglam Degisimi Sayisi  : 2
```
*(Program sırasıyla SJF ve Round Robin sonuçlarını da ekrana basar ve en düşük ortalama bekleme süresine sahip algoritmayı belirler.)*

---

## 📂 Dosya ve Fonksiyon Yapısı

| Fonksiyon | Açıklama |
| :--- | :--- |
| `sistemi_sifirla()` | Her algoritmadan önce global Gantt ve bağlam değişimi sayaçlarını sıfırlar. |
| `gantt_ekle()` | Gantt şemasına süreç veya `[BOS]` bloğu ekler ve bağlam değişimini sayar. |
| `gantt_yazdir()` | Gantt bloklarını satır başına en fazla 6 blok olacak şekilde yazdırır. |
| `ortalamalar()` | Ortalama bekleme ve dönüş sürelerini pointer parametrelerle döndürür. |
| `sonuclari_yazdir()` | Süreç tablosunu ve algoritma özet metriklerini ekrana basar. |
| `fcfs_calistir()` | FCFS algoritmasını simüle eder. |
| `sjf_calistir()` | Kesintisiz SJF algoritmasını simüle eder. |
| `rr_calistir()` | Tur tabanlı Round Robin algoritmasını simüle eder. |
| `main()` | Kullanıcıdan girdileri alır, üç algoritmayı çalıştırır ve sonuçları karşılaştırır. |

---

## 👥 Grup Üyeleri ve Görev Dağılımı

- **Üye 1:** Ortak Gantt fonksiyonları (`sistemi_sifirla`, `gantt_ekle`, `gantt_yazdir`), `fcfs_calistir`
- **Üye 2:** İstatistik ve çıktı fonksiyonları (`ortalamalar`, `sonuclari_yazdir`), `sjf_calistir`
- **Üye 3:** `rr_calistir`
- **Ortak:** `main()` ve algoritma karşılaştırma mantığı