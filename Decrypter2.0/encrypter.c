#include<stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

char get_encrypted_char(char** table, char a, char b){
    int index_a;
    int index_b;
    for (int i = 0; i < 26; i++){
        if (table[i][0] == a){
            index_a = i;
            break;
        }
    }
    for (int i = 0; i < 26; i++){
        if (table[0][i] == b){
            index_b = i;
            break;
        }
    }
    //printf("encrypted char for %c and %c is: %c", a,b,table[index_a][index_b]);
    return table[index_a][index_b];
}

char* encrypt_message(char** table, char* plaintext, char* keystream){
    char *encrypted_message = (char*) calloc(strlen(plaintext), sizeof(char)+1);
    printf("%s\n", plaintext);
    printf("%s\n", keystream);
    for (int i = 0; i < strlen(plaintext); i++){
        if (isalpha(plaintext[i]) && isalpha(keystream[i])){
            encrypted_message[i] = get_encrypted_char(table, plaintext[i], keystream[i]);
        }
        else{
            encrypted_message[i] = plaintext[i];
        }
    }
    printf("%s\n", encrypted_message);
    return encrypted_message;
}

