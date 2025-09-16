#include <stdio.h>
#include <stdlib.h>
#include <string.h>


// Represents a binary matrix (bitmap)
struct Matrix{
    int height;     // Number of rows
    int width;      // Number of columns
    int **pixels;   // 2D array storing 0 (white) and 1 (black)
};


// Represents a line within the matrix
struct Line{
    int x_start;    // Starting column
    int y_start;    // Starting row
    int x_end;      // Ending column
    int y_end;      // Ending row
    int length;     // Length of the line    
};


// Validates the input file format and reads matrix dimensions

int check_file(FILE *file, struct Matrix *matrix){
    
    if (fscanf(file, "%d %d", &matrix->height, &matrix->width) != 2 ||
     (matrix->height <= 0 || matrix->width <= 0)){

        return 0;
     }
    
    int pixel_counter = 0; 
    int expected_pixels = matrix->height * matrix->width; 

    // Verify that all pixels are either 0 or 1
    for (int row_index = 0; row_index < matrix->height; row_index++){
        for (int column_index = 0; column_index < matrix->width; column_index++){

            int pixel;
            if(fscanf(file, "%d", &pixel) != 1 || (pixel != 0 && pixel != 1)){
                
                return 0;
            }
            pixel_counter++;   
        }
    }

    // Ensure that file has exactly the expected number of pixels
    if (pixel_counter != expected_pixels){

        return 0;
    }

    // Rewind file and skip the first line with dimensions
    rewind(file);
    fscanf(file, "%d %d", &matrix->height, &matrix->width);
    
    return 1;
    
}


// Allocates memory for the matrix pixels

int memory_allocation(struct Matrix *matrix){

    matrix->pixels = (int**)malloc(matrix->height * sizeof(int*));

    if(matrix->pixels == NULL){
        fprintf(stderr, "Memory allocation failed.\n");
        return 0;
    }

    for (int row_index = 0; row_index < matrix->height; row_index++){
        matrix->pixels[row_index] = (int*)malloc(matrix->width * sizeof(int));

        if(matrix->pixels[row_index] == NULL){
            fprintf(stderr, "Memory allocation failed.\n");

            for(int i = 0; i < row_index; i++){
                free(matrix->pixels[i]);
            }
            free(matrix->pixels);
            return 0;
        }
    }
    return 1;
}


// Fills the matrix with pixel values from the file 

int fill_matrix_pixels (FILE *file, struct Matrix *matrix){

    for (int row_index = 0; row_index < matrix->height; row_index++){
        for (int column_index = 0; column_index < matrix->width; column_index++){
            int pixel_check = fscanf(file, "%d", &matrix->pixels[row_index][column_index]);

            if(pixel_check != 1){

                return 0;
            }
        }
    }
    return 1;

}


// Closes the file

void close_file(FILE *file){
    fclose(file);
}


// Finds the longest horizontal line of 1s in the matrix

struct Line find_hline(struct Matrix *matrix){

    struct Line current_line = {0,0,0,0,0};     
    struct Line longest_line = {0,0,0,0,0};     

    for (int row_index = 0; row_index < matrix->height; row_index++){     
        current_line.length = 0;   

        for (int column_index = 0; column_index < matrix->width; column_index++){       

            if (matrix->pixels[row_index][column_index] == 1){  

                if (current_line.length == 0){
                    current_line.x_start = column_index;
                    current_line.y_start = row_index;
                }

                current_line.length++;
                current_line.x_end = column_index;
                current_line.y_end = row_index;

                if (current_line.length > longest_line.length){
                    longest_line = current_line;
                }
            }
            else{
                current_line.length = 0;
            }
        }
    }
    return longest_line;
}


// Finds the longest vertical line of 1s in the matrix

struct Line find_vline (struct Matrix *matrix){
    
    struct Line current_line = {0, 0, 0, 0, 0}; 
    struct Line longest_line = {0, 0, 0, 0, 0}; 

    for (int column_index = 0; column_index < matrix->width; column_index++) {
        current_line.length = 0;    

        for (int row_index = 0; row_index < matrix->height; row_index++) {
            if (matrix->pixels[row_index][column_index] == 1) {  

                if (current_line.length == 0) {  
                    current_line.x_start = column_index;
                    current_line.y_start = row_index;
                }

                current_line.length++;
                current_line.x_end = column_index;
                current_line.y_end = row_index;

                if (current_line.length > longest_line.length || 
                    (current_line.length == longest_line.length && current_line.y_start 
                    < longest_line.y_start) ||
                    (current_line.length == longest_line.length && current_line.y_start == 
                    longest_line.y_start &&
                     current_line.x_start < longest_line.x_start)) {
                    longest_line = current_line;
                }
            } else {
                current_line.length = 0;
            }
        }
    }
    return longest_line;
}


// Prints the user manual

void print_help(){
    printf("Open a text file with matrix that consists of 0s and 1s.\n");
    printf("First line of the text file should contain two numbers: height and width of matrix.\n");
    printf("Use one of the commands bellow:");
    printf("\n");
    printf("--help : to print out the manual\n");
    printf("test : to test whether the format of text file and matrix is valid\n");
    printf("hline : to print the coordinates of the longest horizontal line in matrix\n");
    printf("vline : to print the coordinates of the longest vertical line in matrix\n");
    printf("square : to print the coordinates of the biggest square in the matrix\n");

}


// Frees dynamically allocated memory for the matrix

void free_memory (struct Matrix *matrix){
    
    for (int row_index = 0; row_index < matrix->height; row_index++){
        free(matrix->pixels[row_index]);
    }

    free(matrix->pixels);
}


// Main program

int main (int argc, char *argv[]){


    if (strcmp(argv[1], "--help") == 0 && (argc == 2)){
        
        print_help();
        return 0;
    }

    if (argc != 3){
        fprintf(stderr, "Unexpected number of arguments provided.");
        return 1;
    }
  
    FILE* file = fopen(argv[2], "r");

    if (file == NULL){
        fprintf(stderr, "Invalid\n");
        return 1;
    }
    
    struct Matrix matrix;

    if (strcmp(argv[1], "test") == 0){

        if (check_file(file, &matrix) != 1){
            fprintf(stderr,"Invalid\n");
            return 1;
        }
        else{
            printf("Valid\n");
            return 0;
        }

    }

    if (check_file(file, &matrix) == 0){
        fprintf(stderr,"Invalid\n");
        return 1;
    }


    if (memory_allocation(&matrix) == 0){
        fprintf(stderr, "Memory allocation failed.\n");
        return 1;
    }

    fill_matrix_pixels(file, &matrix);

    close_file(file);


    if (strcmp(argv[1], "hline") == 0){

        struct Line horizontal_line = find_hline(&matrix);

        if (horizontal_line.length != 0){
            printf("%d %d %d %d\n", horizontal_line.y_start, horizontal_line.x_start,
            horizontal_line.y_end, horizontal_line.x_end);
        }
        else{
            printf("Not found\n");
        }
        free_memory(&matrix);
        return 0;


    }

    else if (strcmp(argv[1], "vline") == 0){

        struct Line vertical_line = find_vline(&matrix);

        if (vertical_line.length != 0){
            printf("%d %d %d %d\n", vertical_line.y_start, vertical_line.x_start,
            vertical_line.y_end, vertical_line.x_end);
        }
        else{
            printf("Not found\n");
        }
        free_memory(&matrix);
        return 0;

    }

    return 0;
    }