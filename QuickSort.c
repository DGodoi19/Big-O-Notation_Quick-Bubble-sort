#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                int aux = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = aux;
            }
        }
    }
}

void troca(int *a, int *b) {
    int t = *a; *a = *b; *b = t;
}

int particao(int arr[], int menor, int maior) {
    int pivor = arr[maior];
    int i = (menor - 1);
    for (int j = menor; j <= maior - 1; j++) {
        if (arr[j] < pivor) {
            i++;
            troca(&arr[i], &arr[j]);
        }
    }
    troca(&arr[i + 1], &arr[maior]);
    return (i + 1);
}

void quickSort(int arr[], int menor, int maior) {
    if (menor < maior) {
        int pi = particao(arr, menor, maior);
        quickSort(arr, menor, pi - 1);
        quickSort(arr, pi + 1, maior);
    }
}

int main() {
    int n;
    printf("Digite a quantidade de numeros para ordenar: ");
    scanf("%d", &n);

    int *vetorBubble = malloc(n * sizeof(int));
    int *vetorQuick  = malloc(n * sizeof(int));

    clock_t start, end;
    srand(time(NULL));

    for (int i = 0; i < n; i++) {
        int num = rand() % 100000;
        vetorBubble[i] = num;
        vetorQuick[i]  = num;
    }

    printf("\nIniciando ordenacao de %d elementos...\n", n);

    start = clock();
    bubbleSort(vetorBubble, n);
    end = clock();
    double tempoBubble = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Bubble Sort: %.4f segundos\n", tempoBubble);

    start = clock();
    quickSort(vetorQuick, 0, n - 1);
    end = clock();
    double tempoQuick = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Quick Sort:  %.4f segundos\n", tempoQuick);

    free(vetorBubble);
    free(vetorQuick);
    return 0;
}
