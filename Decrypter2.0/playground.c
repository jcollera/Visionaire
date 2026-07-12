#include <stdio.h>  // Including the standard input-output header file for functions like printf.
#include <stdlib.h> // Including the standard library header for functions like malloc and exit.
 
/**
 * Reads the content of a text file and saves it into a 2D array.
 *
 * @param filename: The name of the text file.
 * @param array: A pointer to the 2D array to store the content.
 * @param rows: The number of rows in the array.
 * @param cols: The number of columns in the array.
 * @return: 0 if the file was successfully read and the content was saved into the array, -1 otherwise.
 */
int readFile(const char* filename, char** array, int rows, int cols) {
    FILE* file = fopen(filename, "r");  // Opening the file in read mode.
 
    if (file == NULL) {  // Checking if the file could not be opened.
        printf("Failed to open the file.\n");
        return -1;
    }
 
    // Reading the content of the file and saving it into the array.
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int c = fgetc(file);  // Reading a character from the file.
 
            if (c == EOF) {  // Checking if the end of the file has been reached.
                printf("End of file reached before reading all the elements.\n");
                fclose(file);  // Closing the file.
                return -1;
            }
 
            array[i][j] = (char) c;  // Storing the character in the array.
        }
    }
 
    fclose(file);  // Closing the file.
    return 0;
}
 
// Usage example for readFile
 
int main() {
    const int rows = 3;
    const int cols = 5;
    char** array = (char**) malloc(rows * sizeof(char*));  // Allocating memory for the rows.
    printf(sizeof(char*));
    if (array == NULL) {  // Checking for unsuccessful memory allocation.
        printf("Memory allocation failed.\n");
        return -1;
    }
 
    for (int i = 0; i < rows; i++) {
        array[i] = (char*) malloc(cols * sizeof(char));  // Allocating memory for the columns.
 
        if (array[i] == NULL) {  // Checking for unsuccessful memory allocation.
            printf("Memory allocation failed.\n");
            return -1;
        }
    }
 
    const char* filename = "encrypted_text.txt";
    int result = readFile(filename, array, rows, cols);
 
    if (result == 0) {
        printf("File content saved into the array:\n");
 
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                printf("%c ", array[i][j]);  // Printing the elements of the array.
            }
            printf("\n");
        }
    }
 
    // Freeing allocated memory to avoid memory leaks
    for (int i = 0; i < rows; i++) {
        free(array[i]);
    }
    free(array);
 
    return 0;
}





    // if (fh != NULL){
    //     char input_word[100]; //Variable where the word read in is immediately stored 
    //     int count = 0;
    //     //reads values in from a file and adds them to an array
    //     while (fgets(input_word, 100, fh)) {
    //         int size = strlen(input_word) - 1; //to remove null char
    //         printf("Input Word: %c", input_word);
    //         strncpy(word_tracker[count], input_word, size);
    //         if (strlen(word_tracker[count]) > 7){ //handles memory overflow. Adjust for adding longer words to the file
    //             printf("Memory overflow error");
    //             return 0;
    //         }
    //         count++;
    //     }
    //     int dictionary_array_size = sizeof(word_tracker) / sizeof(word_tracker[0]);

    //     // SORTING ALGORITHM
    //     // printf("Sorted array of strings:\n");
    //     // char temp[100];
    //     // for (int i = 0; i < n-1; i++) {
    //     //     // printf("%s\n", word_tracker[i]);
    //     //     int j_min = i;
    //     //     for (int j = i + 1; j < n; j++)
    //     //         if (strcmp(word_tracker[j], word_tracker[j_min]) < 0)
    //     //             j_min = j;
    //     //     if (j_min != i){
    //     //         printf("flipping");
    //     //         strcpy(temp, word_tracker[i]);
    //     //         strcpy(word_tracker[i], word_tracker[j_min]);
    //     //         strcpy(word_tracker[j_min], temp);
    //     //     }
    //     // }

/*
E D W A R B C F G H I J K L M N O P Q S T U V X Y Z
D W A R B C F G H I J K L M N O P Q S T U V X Y Z E
W A R B C F G H I J K L M N O P Q S T U V X Y Z E D
A R B C F G H I J K L M N O P Q S T U V X Y Z E D W
R B C F G H I J K L M N O P Q S T U V X Y Z E D W A
B C F G H I J K L M N O P Q S T U V X Y Z E D W A R
C F G H I J K L M N O P Q S T U V X Y Z E D W A R B 
F G H I J K L M N O P Q S T U V X Y Z E D W A R B C
G H I J K L M N O P Q S T U V X Y Z E D W A R B C F
H I J K L M N O P Q S T U V X Y Z E D W A R B C F G
I J K L M N O P Q S T U V X Y Z E D W A R B C F G H
J K L M N O P Q S T U V X Y Z E D W A R B C F G H I
K L M N O P Q S T U V X Y Z E D W A R B C F G H I J 
L M N O P Q S T U V X Y Z E D W A R B C F G H I J K
M N O P Q S T U V X Y Z E D W A R B C F G H I J K L
N O P Q S T U V X Y Z E D W A R B C F G H I J K L M
O P Q S T U V X Y Z E D W A R B C F G H I J K L M N
P Q S T U V X Y Z E D W A R B C F G H I J K L M N O
Q S T U V X Y Z E D W A R B C F G H I J K L M N O P
S T U V X Y Z E D W A R B C F G H I J K L M N O P Q 
T U V X Y Z E D W A R B C F G H I J K L M N O P Q S
U V X Y Z E D W A R B C F G H I J K L M N O P Q S T
V X Y Z E D W A R B C F G H I J K L M N O P Q S T U
X Y Z E D W A R B C F G H I J K L M N O P Q S T U V
Y Z E D W A R B C F G H I J K L M N O P Q S T U V X
Z E D W A R B C F G H I J K L M N O P Q S T U V X Y 
REALLY IMPRESSIVE. OBVIOUSLY MY BROTHER HAS OBTAINED VICTORY TO THIS INIGMA I CREATED, ALSO SUBRACT THREE - 78A998A5AC 72A79BA5 64A6A7 767B94A5
KARATE KARATEKARA. TEKARATEK AR ATEKARA TEK ARATEKAR ATEKARA TE KARA TEKARA T EKARATEK ARAT EKARATE KARAT E KARATEKARA TEKARATE KARATE KARATEKA
OAFOFY VPUFTSBLEA. IBGLTYLLI PW GYOCKRF AAB SHXXIDAB ZRCCSGD MO CKMV RNVJQC R COAFXTD, CPVI SFGGCET CKGAT - 78F998N5FH 72N79GX5 64F6X7 767G94N5
*/