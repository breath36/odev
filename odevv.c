#include <stdio.h>

#define MAX_SUREC 100
#define MAX_GANTT 1000

/* Global Deðiþkenler: Gantt þemasý ve baðlam deðiþimi takibi */
int gantt_pid[MAX_GANTT];
int gantt_bas[MAX_GANTT];
int gantt_bit[MAX_GANTT];
int gantt_sayac = 0;
int baglam_degisimi = 0;

/* Üye 1: Her algoritmadan önce global durumlarý ve Gantt sayaçlarýný sýfýrlar */
void sistemi_sifirla(void) {
    gantt_sayac = 0;
    baglam_degisimi = 0;
}

/* Üye 1: Gantt þemasýna blok ekler ve static lokal deðiþken ile baðlam deðiþimini sayar */
void gantt_ekle(int pid, int bas, int bit) {
    static int son_pid = -1;

    /* Yeni algoritma öncesi static deðiþkeni sýfýrlama sinyali */
    if (pid == -2) {
        son_pid = -1;
        return;
    }

    if (bas == bit) return;

    gantt_pid[gantt_sayac] = pid;
    gantt_bas[gantt_sayac] = bas;
    gantt_bit[gantt_sayac] = bit;
    gantt_sayac++;

    /* Ýlk süreç ve boþta bloklarý (-1) baðlam deðiþimi sayýlmaz */
    if (pid != -1) {
        if (son_pid != -1 && pid != son_pid) {
            baglam_degisimi++;
        }
        son_pid = pid;
    }
}

/* Üye 1: Gantt þemasýný her satýrda en fazla 6 blok olacak þekilde yazdýrýr */
void gantt_yazdir(void) {
    int i;
    printf("\nGantt Semasi:\n");
    for (i = 0; i < gantt_sayac; i++) {
        if (gantt_pid[i] == -1) {
            printf("[BOS %d-%d] ", gantt_bas[i], gantt_bit[i]);
        } else {
            printf("[P%d %d-%d] ", gantt_pid[i], gantt_bas[i], gantt_bit[i]);
        }
        if ((i + 1) % 6 == 0 && i != gantt_sayac - 1) {
            printf("\n");
        }
    }
    printf("\n");
}

/* Üye 2: Ortalama bekleme ve dönüþ sürelerini pointer parametrelerle döndürür */
void ortalamalar(int n, int bekleme[], int donus[], double *ort_bekleme, double *ort_donus) {
    int i;
    int top_bek = 0;
    int top_don = 0;

    for (i = 0; i < n; i++) {
        top_bek += bekleme[i];
        top_don += donus[i];
    }

    *ort_bekleme = (double)top_bek / n;
    *ort_donus = (double)top_don / n;
}

/* Üye 2: Süreç sonuç tablosunu ve özet metrikleri ekrana basar */
void sonuclari_yazdir(const char *alg_adi, int n, int no[], int gelis[], int cpu[],
                      int bitis[], int donus[], int bekleme[],
                      double *ort_bek, double *ort_don) {
    int i;
    printf("\n========================================\n");
    printf("ALGORITMA: %s\n", alg_adi);
    printf("========================================");
    gantt_yazdir();

    printf("\nSurec\tGelis\tCPU\tBitis\tDonus\tBekleme\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               no[i], gelis[i], cpu[i], bitis[i], donus[i], bekleme[i]);
    }

    ortalamalar(n, bekleme, donus, ort_bek, ort_don);
    printf("\nOrtalama Bekleme Suresi : %.2f\n", *ort_bek);
    printf("Ortalama Donus Suresi   : %.2f\n", *ort_don);
    printf("Baglam Degisimi Sayisi  : %d\n", baglam_degisimi);
}

/* Üye 1: FCFS (First Come First Served) algoritmasýný simüle eder */
void fcfs_calistir(int n, int no[], int gelis[], int cpu[], double *ort_bek, double *ort_don) {
    int i, j, gecici;
    int k_no[MAX_SUREC], k_gelis[MAX_SUREC], k_cpu[MAX_SUREC];
    int bitis[MAX_SUREC], donus[MAX_SUREC], bekleme[MAX_SUREC];
    int saat = 0;

    sistemi_sifirla();
    gantt_ekle(-2, 0, 0);

    for (i = 0; i < n; i++) {
        k_no[i] = no[i];
        k_gelis[i] = gelis[i];
        k_cpu[i] = cpu[i];
    }

    /* Geliþ zamanýna göre sýrala (eþitlikte süreç numarasý küçük olan önce) */
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (k_gelis[j] > k_gelis[j + 1] ||
               (k_gelis[j] == k_gelis[j + 1] && k_no[j] > k_no[j + 1])) {
                gecici = k_gelis[j]; k_gelis[j] = k_gelis[j + 1]; k_gelis[j + 1] = gecici;
                gecici = k_cpu[j];   k_cpu[j] = k_cpu[j + 1];     k_cpu[j + 1] = gecici;
                gecici = k_no[j];    k_no[j] = k_no[j + 1];       k_no[j + 1] = gecici;
            }
        }
    }

    for (i = 0; i < n; i++) {
        int idx = k_no[i] - 1; /* Orijinal süreç sýrasýna yazmak için indeks */
        if (saat < k_gelis[i]) {
            gantt_ekle(-1, saat, k_gelis[i]);
            saat = k_gelis[i];
        }
        gantt_ekle(k_no[i], saat, saat + k_cpu[i]);
        saat += k_cpu[i];
        bitis[idx] = saat;
        donus[idx] = bitis[idx] - gelis[idx];
        bekleme[idx] = donus[idx] - cpu[idx];
    }

    sonuclari_yazdir("FCFS", n, no, gelis, cpu, bitis, donus, bekleme, ort_bek, ort_don);
}

/* Üye 2: SJF (Shortest Job First - Kesintisiz) algoritmasýný simüle eder */
void sjf_calistir(int n, int no[], int gelis[], int cpu[], double *ort_bek, double *ort_don) {
    int i, tamamlanan = 0, saat = 0;
    int bitti[MAX_SUREC] = {0};
    int bitis[MAX_SUREC], donus[MAX_SUREC], bekleme[MAX_SUREC];

    sistemi_sifirla();
    gantt_ekle(-2, 0, 0);

    while (tamamlanan < n) {
        int secilen = -1;
        for (i = 0; i < n; i++) {
            if (!bitti[i] && gelis[i] <= saat) {
                if (secilen == -1 || cpu[i] < cpu[secilen] ||
                   (cpu[i] == cpu[secilen] && gelis[i] < gelis[secilen]) ||
                   (cpu[i] == cpu[secilen] && gelis[i] == gelis[secilen] && no[i] < no[secilen])) {
                    secilen = i;
                }
            }
        }

        if (secilen == -1) {
            /* Gelmiþ süreç yoksa en erken gelecek sürece ilerle */
            int en_erken = -1;
            for (i = 0; i < n; i++) {
                if (!bitti[i] && (en_erken == -1 || gelis[i] < en_erken)) {
                    en_erken = gelis[i];
                }
            }
            gantt_ekle(-1, saat, en_erken);
            saat = en_erken;
        } else {
            gantt_ekle(no[secilen], saat, saat + cpu[secilen]);
            saat += cpu[secilen];
            bitis[secilen] = saat;
            donus[secilen] = bitis[secilen] - gelis[secilen];
            bekleme[secilen] = donus[secilen] - cpu[secilen];
            bitti[secilen] = 1;
            tamamlanan++;
        }
    }

    sonuclari_yazdir("SJF (Kesintisiz)", n, no, gelis, cpu, bitis, donus, bekleme, ort_bek, ort_don);
}

/* Üye 3: Round Robin (Tur Tabanlý) algoritmasýný simüle eder */
void rr_calistir(int n, int no[], int gelis[], int cpu[], int quantum, double *ort_bek, double *ort_don) {
    int i, tamamlanan = 0, saat = 0;
    int kalan[MAX_SUREC];
    int bitis[MAX_SUREC], donus[MAX_SUREC], bekleme[MAX_SUREC];

    sistemi_sifirla();
    gantt_ekle(-2, 0, 0);

    for (i = 0; i < n; i++) {
        kalan[i] = cpu[i];
    }

    while (tamamlanan < n) {
        int turda_calisti = 0;

        /* P1'den Pn'ye dairesel tur */
        for (i = 0; i < n; i++) {
            if (kalan[i] > 0 && gelis[i] <= saat) {
                int calisma = (kalan[i] < quantum) ? kalan[i] : quantum;
                gantt_ekle(no[i], saat, saat + calisma);
                saat += calisma;
                kalan[i] -= calisma;
                turda_calisti = 1;

                if (kalan[i] == 0) {
                    bitis[i] = saat;
                    donus[i] = bitis[i] - gelis[i];
                    bekleme[i] = donus[i] - cpu[i];
                    tamamlanan++;
                }
            }
        }

        /* Bir turda hiçbir süreç çalýþmadýysa boþta kuralý uygulanýr */
        if (!turda_calisti) {
            int en_erken = -1;
            for (i = 0; i < n; i++) {
                if (kalan[i] > 0 && (en_erken == -1 || gelis[i] < en_erken)) {
                    en_erken = gelis[i];
                }
            }
            gantt_ekle(-1, saat, en_erken);
            saat = en_erken;
        }
    }

    sonuclari_yazdir("Round Robin", n, no, gelis, cpu, bitis, donus, bekleme, ort_bek, ort_don);
}

/* Ortak: Verileri okur, algoritmalarý çalýþtýrýr ve sonuçlarý karþýlaþtýrýr */
int main(void) {
    int n, quantum, i;
    int no[MAX_SUREC], gelis[MAX_SUREC], cpu[MAX_SUREC];
    double fcfs_bek, fcfs_don;
    double sjf_bek, sjf_don;
    double rr_bek, rr_don;

    printf("Surec sayisini giriniz: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX_SUREC) return 1;

    for (i = 0; i < n; i++) {
        no[i] = i + 1;
        printf("P%d gelis zamani ve CPU suresi: ", i + 1);
        scanf("%d %d", &gelis[i], &cpu[i]);
    }

    printf("Round Robin zaman dilimi (quantum): ");
    scanf("%d", &quantum);

    fcfs_calistir(n, no, gelis, cpu, &fcfs_bek, &fcfs_don);
    sjf_calistir(n, no, gelis, cpu, &sjf_bek, &sjf_don);
    rr_calistir(n, no, gelis, cpu, quantum, &rr_bek, &rr_don);

    printf("\n========================================\n");
    printf("ALGORITMA KARSILASTIRMASI (Ortalama Bekleme)\n");
    printf("FCFS: %.2f | SJF: %.2f | Round Robin: %.2f\n", fcfs_bek, sjf_bek, rr_bek);

    if (fcfs_bek <= sjf_bek && fcfs_bek <= rr_bek) {
        printf("En dusuk ortalama bekleme suresi: FCFS (%.2f)\n", fcfs_bek);
    } else if (sjf_bek <= fcfs_bek && sjf_bek <= rr_bek) {
        printf("En dusuk ortalama bekleme suresi: SJF (%.2f)\n", sjf_bek);
    } else {
        printf("En dusuk ortalama bekleme suresi: Round Robin (%.2f)\n", rr_bek);
    }

    return 0;
}
