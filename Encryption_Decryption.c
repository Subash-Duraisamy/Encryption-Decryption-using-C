#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT 1000
#define MAX_KEY 100

// XOR Encryption/Decryption function
void xorEncryptDecrypt(char *input, char *key, char *output) {
    int inputLen = strlen(input);
    int keyLen = strlen(key);

    for (int i = 0; i < inputLen; i++) {
        output[i] = input[i] ^ key[i % keyLen]; // XOR each character
    }
    output[inputLen] = '\0'; // Null-terminate
}

// Function to read text from a file
int readFile(const char *filename, char *buffer) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Error: Could not open file %s\n", filename);
        return 0;
    }
    fread(buffer, sizeof(char), MAX_TEXT - 1, fp);
    buffer[MAX_TEXT - 1] = '\0';
    fclose(fp);
    return 1;
}

// Function to write text to a file
void writeFile(const char *filename, char *buffer) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        printf("Error: Could not write to file %s\n", filename);
        return;
    }
    fwrite(buffer, sizeof(char), strlen(buffer), fp);
    fclose(fp);
    printf("Output saved to %s\n", filename);
}

int main() {
    int choice, mode;
    char input[MAX_TEXT];
    char output[MAX_TEXT];
    char key[MAX_KEY];
    char filename[MAX_TEXT];

    printf("=== Advanced Encryption/Decryption Tool ===\n");

    while (1) {
        printf("\nMenu:\n");
        printf("1. Encrypt Text\n2. Decrypt Text\n3. Encrypt File\n4. Decrypt File\n5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear newline

        if (choice == 5) {
            printf("Exiting tool...\n");
            break;
        }

        switch (choice) {
            case 1: // Encrypt Text
            case 2: // Decrypt Text
                printf("Enter text: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = '\0';

                printf("Enter key: ");
                fgets(key, sizeof(key), stdin);
                key[strcspn(key, "\n")] = '\0';

                xorEncryptDecrypt(input, key, output);

                if (choice == 1)
                    printf("Encrypted Text: %s\n", output);
                else
                    printf("Decrypted Text: %s\n", output);
                break;

            case 3: // Encrypt File
            case 4: // Decrypt File
                printf("Enter file name: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = '\0';

                if (!readFile(filename, input)) break;

                printf("Enter key: ");
                fgets(key, sizeof(key), stdin);
                key[strcspn(key, "\n")] = '\0';

                xorEncryptDecrypt(input, key, output);

                char outFile[MAX_TEXT];
                if (choice == 3)
                    sprintf(outFile, "encrypted_%s", filename);
                else
                    sprintf(outFile, "decrypted_%s", filename);

                writeFile(outFile, output);
                break;

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
