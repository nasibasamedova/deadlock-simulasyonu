Nasiba Samedova:

#include <stdio.h>

#define MAX 10

int main() {
    int n, m;
    int available[MAX];
    int allocation[MAX][MAX];
    int request[MAX][MAX];
    int work[MAX];
    int finish[MAX];
    int deadlock[MAX];
    int deadlockCount = 0;

    int i, j, k;
    int bulundu, toplam;

    printf("====================================\n");
    printf("       DEADLOCK SIMULASYONU\n");
    printf("====================================\n\n");

    printf("Surec sayisini giriniz (1-10): ");
    scanf("%d", &n);

    printf("Kaynak sayisini giriniz (1-10): ");
    scanf("%d", &m);

    if (n < 1 || n > MAX || m < 1 || m > MAX) {
        printf("\nHatali surec veya kaynak sayisi!\n");
        return 1;
    }

    printf("\n--- KULLANILABILIR KAYNAKLAR ---\n");

    for (j = 0; j < m; j++) {
        printf("Kaynak %d miktari: ", j + 1);
        scanf("%d", &available[j]);

        if (available[j] < 0) {
            printf("Kaynak miktari negatif olamaz!\n");
            return 1;
        }
    }

    printf("\n--- SURECLERIN KULLANDIGI KAYNAKLAR ---\n");

    for (i = 0; i < n; i++) {
        printf("\nSurec P%d:\n", i + 1);

        for (j = 0; j < m; j++) {
            printf("Kaynak %d icin ayrilmis miktar: ", j + 1);
            scanf("%d", &allocation[i][j]);

            if (allocation[i][j] < 0) {
                printf("Negatif miktar girilemez!\n");
                return 1;
            }
        }
    }

    printf("\n--- SURECLERIN BEKLEDIGI KAYNAKLAR ---\n");

    for (i = 0; i < n; i++) {
        printf("\nSurec P%d:\n", i + 1);

        for (j = 0; j < m; j++) {
            printf("Kaynak %d icin istenen miktar: ", j + 1);
            scanf("%d", &request[i][j]);

            if (request[i][j] < 0) {
                printf("Negatif miktar girilemez!\n");
                return 1;
            }
        }
    }

    printf("\n====================================\n");
    printf("        DEADLOCK KONTROLU\n");
    printf("====================================\n");

    for (j = 0; j < m; j++) {
        work[j] = available[j];
    }

    for (i = 0; i < n; i++) {
        toplam = 0;

        for (j = 0; j < m; j++) {
            toplam += allocation[i][j];
        }

        finish[i] = (toplam == 0);
    }

    printf("\nSurec kontrolu baslatildi...\n");

    do {
        bulundu = 0;

        for (i = 0; i < n; i++) {
            if (finish[i] == 0) {
                int uygun = 1;

                for (j = 0; j < m; j++) {
                    if (request[i][j] > work[j]) {
                        uygun = 0;
                        break;
                    }
                }

                if (uygun) {
                    printf("\nP%d sureci tamamlanabilir.\n", i + 1);

                    for (k = 0; k < m; k++) {
                        work[k] += allocation[i][k];
                    }

                    finish[i] = 1;
                    bulundu = 1;
                }
            }
        }

    } while (bulundu);

    printf("\n------------------------------------\n");

    for (i = 0; i < n; i++) {
        if (finish[i] == 0) {
            deadlock[deadlockCount] = i;
            deadlockCount++;
        }
    }

    if (deadlockCount > 0) {
        printf("\nDEADLOCK TESPIT EDILDI!\n");
        printf("Kilitlenme durumunda kalan surecler:\n");

        for (i = 0; i < deadlockCount; i++) {
            printf("P%d ", deadlock[i] + 1);
        }

        printf("\n");
    } else {
        printf("\nDEADLOCK TESPIT EDILMEDI.\n");
        printf("Tum surecler tamamlanabilir.\n");
    }

    printf("\nSimulasyon tamamlandi.\n");

    return 0;
}
