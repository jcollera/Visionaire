#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "encrypter.h"

char* remove_dupes(char* s){
    int index = 0;
    int i, j;
    int len = strlen(s);

    // Traverse through all characters
    for (i = 0; i < len; i++) {
        // Check if s[i] is present before it  
        for (j = 0; j < i; j++)
            if (s[i] == s[j])
                break;
        // If not present, then add it to result
        if (j == i)
            s[index++] = s[i];
    }
    // Resize the string to remove extra characters
    s[index] = '\0';
    return s;
}

void print_table(char** table){
    printf("File content saved into the array:\n");

    for (int i = 0; i < 26; i++) {
        for (int j = 0; j < 26; j++) {
            printf("%c ", table[i][j]);  // Printing the elements of the array.
        }
        printf("\n");
    }
}

int fill_row(char* row, char* str){
    for (int i = 0; i < 26; i++){
        row[i] = str[i];
    }
    return 0;
}

int fill_vigenere_table(char* key, char** table){
    const char alphabet[26] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    char *row = strcat(key, alphabet);
    row = remove_dupes(row);
    //adds the row into the table
    for (int i = 0; i < 26; i++){
        int result0 = fill_row(table[i], row);
        //shifts everything one space over
        char first_char = row[0];
        for (int j = 1; j < 26; j++){
            row[j-1] = row[j];
        }
        row[25] = first_char;
    }
    return 0;
}

char* sanitize_inputs(char* input, int max_size){
    //not currently working sizeof to strlen
    // if (sizeof(input) > max_size){
    //     printf("String is too big!");
    //     return "err";
    // }
    //but this is, but only once
    char *s = input;
    while (*s){
        if ((isalpha(*s) == 0)){
            printf("Only alphabet characters!");
            return "err"; 
        }
        *s = toupper((unsigned char) *s);
        s++;
    }
    return input;
}

char* create_keystream(char* plaintext, char* secret){
    /*
    Creates a keysteam var with the same length as the message.
    Then goes through and assigns i (looping through the message) to the secret (count)
    count will reset when it grows longer than the lenght of the secret. This may be able to be optimizes with %
    Spaces are ignored and kept in place
    */

    printf("Message: %s.  Size: %d\n", plaintext, strlen(plaintext));
    printf("Secret: %s  Size: %d\n", secret, strlen(secret));
    char *keystream = (char*) calloc(strlen(plaintext), sizeof(char)+1);
    int count = 0;
    for (int i = 0; i < strlen(plaintext); i++){
        if (isalpha(plaintext[i])){
            if (count == strlen(secret)){
                count = 0;
            }
            keystream[i] = secret[count];
            printf("Setting keystream char at position: %d to the value: %c\n", i, secret[count]);
            count++;
        }
        else{
            keystream[i] = plaintext[i];
        }
        
    }
    // printf("keystream: %s\n  Size: %d\n", keystream, strlen(keystream));
    return keystream;
}

char get_decrypted_char(char** table, char a, char b){
    /*
    char a is the char of the keystream
    char b is the char of the code
    */
    int index_x;
    int index_y;
    //Finds the correct column
    for(int i = 0; i < 26; i++){
        if (table[0][i] == a){
            index_x = i;
            break;
        }
    }

    //finds the correct row
    for(int j = 0; j < 26; j++){
        if (table[j][index_x] == b){
            index_y = j;
            break;
        }
    }
    //printf("index y is %d\n", index_y);
    return(table[index_y][0]);
}

char* decrypt_message(char** table, char* code, char* keystream){
    char *main_message = (char*) calloc(strlen(code), sizeof(char)+1);
    printf("code %s\n", code);
    printf("keystream %s\n", keystream);
    for (int i = 0; i < strlen(code); i++){
        //printf("main message: %c\n", code[i]);
        if (isalpha(code[i]) && isalpha(keystream[i])){
            main_message[i] = get_decrypted_char(table, keystream[i], code[i]);
        }
        else{
            main_message[i] = code[i];
        }
    }
    
    printf("final message: %s\n", main_message);
    return main_message;
}

int run_encrypter(char* key, char* message, char* secret, bool encrypt){
    //Creates the table and allocates memory
    char** vigenere_table;
    vigenere_table = (char**) calloc(26, sizeof(char*));
    if (vigenere_table == NULL) {  // Checking for unsuccessful memory allocation.
        printf("Memory allocation failed.\n");
        return -1;
    }
    for (int i = 0; i < 26; i++) {
        vigenere_table[i] = (char*) calloc(26, sizeof(char));  // Allocating memory for the columns.

        if (vigenere_table[i] == NULL) {  // Checking for unsuccessful memory allocation.
            printf("Memory allocation failed.\n");
            return -1;
        }
    }
    //Converts the key to upper and verifies the size
    key = sanitize_inputs(key, 6);
    key = remove_dupes(key);
    char* keystream = create_keystream(message, secret);
    int result = fill_vigenere_table(key, vigenere_table);
    print_table(vigenere_table);

    if (encrypt==true){
        char* encrypted_message = encrypt_message(vigenere_table, message, keystream);
    }
    else{
        char* decrypted_message = decrypt_message(vigenere_table, message, keystream);
    }
    
    printf("finished!");
    return 0;
}
