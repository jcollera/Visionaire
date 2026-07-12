#include<stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "helper.h"
#include "runner.h"


int allocate_2d_array(char** array, int rows, int cols){
    array = (char**) calloc(rows, sizeof(char*));
    if (array == NULL) {  // Checking for unsuccessful memory allocation.
        printf("Memory allocation failed.\n");
        return -1;
    }
    for (int i = 0; i < rows; i++) {
        array[i] = (char*) calloc(cols, sizeof(char));  // Allocating memory for the columns.

        if (array[i] == NULL) {  // Checking for unsuccessful memory allocation.
            printf("Memory allocation failed.\n");
            return -1;
        }
    }
    return 0;
}

char* get_message(char* message){
    FILE *file;
    file = fopen("plaintext.txt", "r");
    if (file == NULL) {  // Checking if the file could not be opened.
        printf("Failed to open the file.\n");
        return "err";
    }
    char input_word[300];
    while (fgets(input_word, 300, file)) {
        printf("input word: %s\n", input_word);
    }
    fclose(file);
    message = input_word;
    return message;
}

int main()
{
    printf("running...\n");
    /**
     * Reads the content of a text file and saves it into a 2D array.
     *
     * @param main function{
     *  1) Encrypt
     *      @param Key: The key needed to encrypt
     * }
     * @param array: A pointer to the 2D array to store the content.
     * @param rows: The number of rows in the array.
     * @param cols: The number of columns in the array.
     * @return: 0 if the file was successfully read and the content was saved into the array, -1 otherwise.
     */
    int option;
    printf("Please enter option:\n 1 - Encrypter\n 2 - Decrypter\n 3 - Helper\n  ");
    scanf("%d", &option);
    int result;
    char *message = "WHEN MAKING A PI YOU NEED TO DECIDE WHAT KIND TO MAKE. ELEVEN THRITY TWO SEVEN FIVE SIX TWO";
    char *code = "OIYY GJELBH M RX IUX BFYF JF NHGJTG DUZB RJWF JF SDRF. YQSATA CIJKJI WMA UYXSG YLMF KKE HPY";
    char *secret_key = "YOUNGEST";
    char table_shift_key[10];
    switch (option){
        case 1:
            printf("running encrypter\nPlease enter a 6 letter key:");
            // char *message = "YOUR DEDICATION TO DECRYPT THIS MESSAGE IS ADMERABLE. BUT YOU ARE NOT DONE YET.";
            // char *secret_key = "AVALANCE";
            // char key[6];
            scanf("%s", &table_shift_key);
            result = run_encrypter(table_shift_key, message, secret_key, true);
            free(message);
            break;
        case 2:
            printf("decrypting message\nPlease enter a 6 letter key:");

            scanf("%s", &table_shift_key);
            printf("code %s\n", code);
            result = run_encrypter(table_shift_key, code, secret_key, false);
            free(message);
            break;
        case 3:
            printf("running Helper:");
            result = run_helper();
            printf("result: %d", result);
            break;
    }

    return 0;
}