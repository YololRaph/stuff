#include <stdio.h>
#include <stdlib.h>
#include <string.h>


void printMatrix(float **matrix, int rows, int columns);
void SortMatrix(float **matrix, int rows, int columns);
int ReadMatrix(float **matrix, int rows, int columns);
int GaussJordanElimination(float **matrix, int rows, int columns);
int main(int argc, char *argv[]){
    if (argc==1){
        printf("Type <./Matrices --help> for help\n");
        return 0;
    }
    for (int i=1;i<argc;i++){
        if (strcmp(argv[i], "--help")==0){
            printf("Options: \n1. Read matrix from user input<./Matrices --read>\n2. Sort matrix<./Matrices --sort>\n3. Print matrix<./Matrices --print>\n4. Perform Gauss-Jordan elimination<./Matrices --gaussjordan>\n5. Help\n");
            return 0;
        }
    }
    printf("Enter number of rows: \n");
    int rows;
    scanf("%d", &rows);
    printf("Enter number of columns: \n");
    int columns;
    scanf("%d", &columns);
    float **p=malloc(rows*sizeof(float *));
    for (int i=1;i<argc;i++){
        if (strcmp(argv[i], "--read")==0){
            ReadMatrix(p, rows, columns);
        }
    }
    for (int i=0;i<rows;i++){
        p[i]=malloc(columns*sizeof(float));
    }
    for (int i=0;i<rows;i++){
        for (int j=0;j<columns;j++){
            printf("Enter value for row %d column %d: \n", i, j);
            scanf("%f", &p[i][j]);
        }
    }
    for (int i=0;i<rows;i++){
        free(p[i]);
    }
    free(p);
}

void printMatrix(float **matrix, int rows, int columns){
    for (int i=0;i<rows;i++){
        for (int j=0;j<columns;j++){
            printf("%f", matrix[i][j]);
        }
        printf("\n");
    }
}

void SortMatrix(float **matrix, int rows, int columns){
    for (int i=0; i<rows;i++){
        for (int j=0;j<columns;j++){
            for (int k=columns-2;k>=j;k--){
                if (matrix[i][j]>matrix[i][k+1]){
                    float temp=matrix[i][j];
                    matrix[i][j]=matrix[i][k+1];
                    matrix[i][k+1]=temp;
                }
            }
        }
    }
}
int ReadMatrix(float **matrix, int rows, int columns){
    char buffer[100];
    for (int i=0;i<rows;i++){
        for (int j=0;j<columns;j++){
            if (j==columns-1){
                printf("Enter c for row %d \n", i);
                if (fgets(buffer, sizeof(buffer), stdin) != NULL)return 1;
                if (sscanf(buffer, "%f", &matrix[i][j]) != 1)return 1;
            }
            else {
                printf("Enter a%d%d", i, j);
                if (fgets(buffer, sizeof(buffer), stdin) !=NULL)return 1;
                if (sscanf(buffer, "%f", &matrix[i][j]) != 1)return 1;
            }
        }
    }
}
int GaussJordanElimination(float **matrix, int rows, int columns){
    for (int k=0;k<rows;k++){
        int MaxRow=k;
        for (int i=k+1;i<rows;i++){
            if (matrix[i][k]>matrix[MaxRow][k]){
                MaxRow=i;
            }
        }
        if (MaxRow != k){
            for (int j=0;j<columns;j++){
                float temp=matrix[k][j];
                matrix[k][j]=matrix[MaxRow][j];
                matrix[MaxRow][j]=temp;
            }
        }
        float pivot=matrix[k][k];
        for (int j=0;j<columns;j++){
            matrix[k][j]/=pivot;
        }
        for (int i=0;i<rows;i++){
            if (i != k){
                float factor=matrix[i][k];
                for (int j=0;j<columns;j++){
                    matrix[i][j]-=factor*matrix[k][j];
                }
                int counter=0;
                for (int j=0;j<columns;j++){
                    if (matrix[i][j]==0){
                        counter++;  
                    }
                }
                if (counter==columns){
                    printf("The system has infinitely many solutions.\n");
                    for (int i=0;i<columns;i++){
                        if(matrix[k][i]!=1){
                            printf("x%d is a free variable.\n", i);
                        }
                    }
                    return 1;
                }
            }
        }
    }
    printf("The system has a unique solution.\n");
    for (int i=0;i<rows;i++){
        for (int j=0; j<columns;j++){
            printf("%f", matrix[i][j]);
        }
        printf("\n");
    }
}