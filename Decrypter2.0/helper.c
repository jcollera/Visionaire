#include<stdio.h>
#include <stdlib.h>
#include <string.h>

int readFileIntoArray(const char* filename, char** word_tracker, int rows, int cols){
    FILE *file;
    file = fopen(filename, "r");
    if (file == NULL) {  // Checking if the file could not be opened.
        printf("Failed to open the file.\n");
        return -1;
    }

    for (int i = 0; i < rows; i++) {
        int j = 0;
        while (j < cols) {
            int c = fgetc(file);  // Reading a character from the file.
            if (c == EOF) {  // Checking if the end of the file has been reached.
                printf("End of file reached before reading all the elements.\n");
                fclose(file);  // Closing the file.
                return 0;
            }
            
            if ((char) c == '\n'){ //if we reach the end of the line we shift down and reset the counters
                j = 0;
                i++;
            }
            else{
               // printf("i: %d  j: %d  c: %c\n", i,j,c);
                word_tracker[i][j] = (char) c;  // Storing the character in the array.
                j++;
            }
        }
    }
    fclose(file);  // Closing the file.

    return 0;
}

int run_helper(){
    printf("running helper");
    //File names
    const char* dict_filename = "dictionary.txt";
    const char* raw_text_file = "raw_text";

    //size decleration and allocations
    int dict_rows = 439;
    int dict_cols = 7;
    char** dict_word_tracker;
    //allocate_2d_array(dict_word_tracker, dict_rows, dict_cols);
    dict_word_tracker = (char**) calloc(dict_rows, sizeof(char*));
    if (dict_word_tracker == NULL) {  // Checking for unsuccessful memory allocation.
        printf("Memory allocation failed.\n");
        return -1;
    }
    for (int i = 0; i < dict_rows; i++) {
        dict_word_tracker[i] = (char*) calloc(dict_cols, sizeof(char));  // Allocating memory for the columns.

        if (dict_word_tracker[i] == NULL) {  // Checking for unsuccessful memory allocation.
            printf("Memory allocation failed.\n");
            return -1;
        }
    }

    int result = readFileIntoArray(dict_filename, dict_word_tracker, dict_rows, dict_cols);

    //prints the array
    if (result == 0) {
        printf("File content saved into the array:\n");

        for (int i = 0; i < dict_rows; i++) {
            for (int j = 0; j < dict_cols; j++) {
                printf("%c ", dict_word_tracker[i][j]);  // Printing the elements of the array.
            }
            printf("\n");
        }
    }


    for (int i = 0; i < dict_rows; i++) {
        free(dict_word_tracker[i]);
    }
    free(dict_word_tracker);
    return 0;
}