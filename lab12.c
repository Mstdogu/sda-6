#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char model[50];
    char procesor[50];
    int memoria;
    float viteza;
    float pret;
} Computer;

long long comparatii = 0;
long long schimbari = 0;

void afisareComputer(Computer c) {
    printf("%-15s %-15s %-10d %-10.2f %-10.2f\n",
           c.model, c.procesor, c.memoria, c.viteza, c.pret);
}

void afisareTablou(Computer a[], int n) {
    printf("\n%-15s %-15s %-10s %-10s %-10s\n",
           "Model", "Procesor", "Memorie", "Viteza", "Pret");
    printf("-------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        afisareComputer(a[i]);
    }
}

void schimb(Computer *a, Computer *b) {
    Computer temp = *a;
    *a = *b;
    *b = temp;
    schimbari++;
}

void citireComputer(Computer *c) {
    printf("Model: ");
    scanf("%s", c->model);

    printf("Procesor: ");
    scanf("%s", c->procesor);

    printf("Memorie RAM GB: ");
    scanf("%d", &c->memoria);

    printf("Viteza GHz: ");
    scanf("%f", &c->viteza);

    printf("Pret: ");
    scanf("%f", &c->pret);
}

void heapify(Computer a[], int n, int i) {
    int celMaiMic = i;
    int st = 2 * i + 1;
    int dr = 2 * i + 2;

    if (st < n) {
        comparatii++;
        if (a[st].pret < a[celMaiMic].pret) {
            celMaiMic = st;
        }
    }

    if (dr < n) {
        comparatii++;
        if (a[dr].pret < a[celMaiMic].pret) {
            celMaiMic = dr;
        }
    }

    if (celMaiMic != i) {
        schimb(&a[i], &a[celMaiMic]);
        heapify(a, n, celMaiMic);
    }
}

void heapSortDesc(Computer a[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(a, n, i);
    }

    for (int i = n - 1; i > 0; i--) {
        schimb(&a[0], &a[i]);
        heapify(a, i, 0);
    }
}

void generareAleatoare(Computer a[], int n) {
    for (int i = 0; i < n; i++) {
        sprintf(a[i].model, "Model%d", i + 1);
        sprintf(a[i].procesor, "CPU%d", rand() % 10 + 1);
        a[i].memoria = 4 + rand() % 61;
        a[i].viteza = 1.0 + (rand() % 400) / 100.0;
        a[i].pret = 1000 + rand() % 40000;
    }
}

void generareCrescatoare(Computer a[], int n) {
    for (int i = 0; i < n; i++) {
        sprintf(a[i].model, "Model%d", i + 1);
        sprintf(a[i].procesor, "CPU%d", i + 1);
        a[i].memoria = 4 + i % 64;
        a[i].viteza = 1.0 + (i % 40) / 10.0;
        a[i].pret = i + 1;
    }
}

void generareDescrescatoare(Computer a[], int n) {
    for (int i = 0; i < n; i++) {
        sprintf(a[i].model, "Model%d", i + 1);
        sprintf(a[i].procesor, "CPU%d", i + 1);
        a[i].memoria = 4 + i % 64;
        a[i].viteza = 1.0 + (i % 40) / 10.0;
        a[i].pret = n - i;
    }
}

void analiza(int tip, int n) {
    Computer *a = malloc(n * sizeof(Computer));

    if (a == NULL) {
        printf("Eroare la alocarea memoriei.\n");
        return;
    }

    if (tip == 1) generareAleatoare(a, n);
    if (tip == 2) generareCrescatoare(a, n);
    if (tip == 3) generareDescrescatoare(a, n);

    comparatii = 0;
    schimbari = 0;

    clock_t start = clock();
    heapSortDesc(a, n);
    clock_t end = clock();

    double timp = (double)(end - start) / CLOCKS_PER_SEC;

    printf("\nRezultate pentru n = %d\n", n);
    printf("Timp de rulare: %.6f secunde\n", timp);
    printf("Numar de comparatii: %lld\n", comparatii);
    printf("Numar de schimbari: %lld\n", schimbari);

    free(a);
}

int main() {
    int optiune;
    srand(time(NULL));

    do {
        printf("\n===== MENIU =====\n");
        printf("1. Tabloul demonstrativ de n elemente (5 <= n <= 20)\n");
        printf("2. Tabloul cu valori aleatorii\n");
        printf("3. Tabloul sortat crescator\n");
        printf("4. Tabloul sortat descrescator\n");
        printf("5. Analiza empirica a functiei heap sort\n");
        printf("0. Iesire\n");
        printf("Alegeti optiunea: ");
        scanf("%d", &optiune);

        if (optiune == 1) {
            int n;
            printf("Introduceti n: ");
            scanf("%d", &n);

            if (n < 5 || n > 20) {
                printf("n trebuie sa fie intre 5 si 20.\n");
                continue;
            }

            Computer a[20];

            for (int i = 0; i < n; i++) {
                printf("\nComputerul %d:\n", i + 1);
                citireComputer(&a[i]);
            }

            printf("\nTabloul initial:");
            afisareTablou(a, n);

            comparatii = 0;
            schimbari = 0;

            heapSortDesc(a, n);

            printf("\nTabloul sortat descrescator dupa pret:");
            afisareTablou(a, n);

            printf("\nNumar de comparatii: %lld\n", comparatii);
            printf("Numar de schimbari: %lld\n", schimbari);
        }

        else if (optiune == 2) {
            analiza(1, 10000);
            analiza(1, 100000);
            analiza(1, 1000000);
        }

        else if (optiune == 3) {
            analiza(2, 10000);
            analiza(2, 100000);
            analiza(2, 1000000);
        }

        else if (optiune == 4) {
            analiza(3, 10000);
            analiza(3, 100000);
            analiza(3, 1000000);
        }

        else if (optiune == 5) {
            printf("\nAnaliza heap sort descrescator dupa pret:\n");

            printf("\n--- Valori aleatorii ---");
            analiza(1, 10000);
            analiza(1, 100000);
            analiza(1, 1000000);

            printf("\n--- Tablou crescator ---");
            analiza(2, 10000);
            analiza(2, 100000);
            analiza(2, 1000000);

            printf("\n--- Tablou descrescator ---");
            analiza(3, 10000);
            analiza(3, 100000);
            analiza(3, 1000000);
        }

        else if (optiune == 0) {
            printf("Iesire din program.\n");
        }

        else {
            printf("Optiune invalida.\n");
        }

    } while (optiune != 0);

    return 0;
}