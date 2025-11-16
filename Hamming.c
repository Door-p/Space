#include <stdio.h>
#include <math.h>

// Function to calculate parity bits
void calculateParityBits(int data[], int n, int parity[]) {
    int i, j, parityIndex = 0;
    for (i = 0; i < n; i++) {
        if ((i & (i + 1)) == 0) { // Check if position is a power of 2
            int parityValue = 0;
            for (j = i; j < n; j++) {
                if ((j + 1) & (i + 1)) {
                    parityValue ^= data[j];
                }
            }
            parity[parityIndex++] = parityValue;
            data[i] = parityValue;
        }
    }
}

// Function to detect and correct errors
int detectAndCorrectError(int data[], int n) {
    int errorPosition = 0, i;
    for (i = 0; i < n; i++) {
        if ((i & (i + 1)) == 0) { // Check if position is a power of 2
            int parityValue = 0, j;
            for (j = i; j < n; j++) {
                if ((j + 1) & (i + 1)) {
                    parityValue ^= data[j];
                }
            }
            if (parityValue != 0) {
                errorPosition += (i + 1);
            }
        }
    }
    if (errorPosition > 0) {
        printf("Error detected at position: %d\n", errorPosition);
        data[errorPosition - 1] ^= 1; // Correct the error
    } else {
        printf("No error detected.\n");
    }
    return errorPosition;
}

int main() {
    int data[20], parity[10], n, i, m, totalBits;

    printf("Enter the number of data bits: ");
    scanf("%d", &m);

    printf("Enter the data bits: ");
    for (i = 0; i < m; i++) {
        scanf("%d", &data[i]);
    }

    // Calculate total bits (data + parity)
    n = m;
    for (i = 0; (1 << i) < (m + i + 1); i++) {
        n++;
    }

    // Insert parity bits at positions that are powers of 2
    for (i = n - 1; i >= 0; i--) {
        if ((i & (i + 1)) == 0) {
            data[i] = 0; // Placeholder for parity bits
        } else {
            data[i] = data[--m];
        }
    }

    calculateParityBits(data, n, parity);

    printf("Hamming Code: ");
    for (i = 0; i < n; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    // Simulate an error
    printf("Enter the position to introduce an error (0 for no error): ");
    int errorPosition;
    scanf("%d", &errorPosition);
    if (errorPosition > 0) {
        data[errorPosition - 1] ^= 1; // Introduce error
    }

    printf("Data after introducing error: ");
    for (i = 0; i < n; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    // Detect and correct error
    detectAndCorrectError(data, n);

    printf("Corrected Data: ");
    for (i = 0; i < n; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    return 0;
}
