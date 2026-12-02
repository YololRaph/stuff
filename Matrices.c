#include <stdio.h>
#include <stdlib.h>
#include <string.h>


void printMatrix(float **matrix, int rows, int columns, bool type);
void SortMatrix(float **matrix, int rows, int columns, bool type);
int ReadMatrix(float **matrix, int rows, int columns, bool type);
int GaussJordanElimination(float **matrix, int rows, int columns, bool type);
void Determinant(float **matrix, int rows, int columns, bool type);
void InverseMatrix(float **matrix, int rows, int columns, bool type);
void Nabla(char ***matrix, int rows, int columns, bool type);
void MultiplyMatrices(float **matrix1, float **matrix2, int rows1, int columns1, int rows2, int columns2);
int main(int argc, char *argv[]){
    if (argc==1){
        printf("Type <./Matrices --help> for help\n");
        return 0;
    }
    for (int i=1;i<argc;i++){
        if (strcmp(argv[i], "--help")==0){
            printf( "Options: \n1. Sort matrix<./Matrices --sort augmented(leave blank for non-augmented)>\n2. Print matrix<./Matrices --print augmented(leave blank for non-augmented)>\n3. Perform Gauss-Jordan elimination<./Matrices --gaussjordan augmented(leave blank for non-augmented)>\n4. Help\n5. Determinant<./Matrices --determinant augmented(leave blank for non-augmented)>\n6. Inverse matrix<./Matrices --inverse augmented(leave blank for non-augmented)>\n7. Nabla<./Matrices --nabla augmented(leave blank for non-augmented)>\n,8. Mulyiplication of two matrices<./Matrices --multiply augmented(leave blank for non-augmented)>\n");
            return 0;
        }
    }
    bool type=0;
    for (int i=1;i<argc;i++){
        if (strcmp(argv[i], "augmented")==0){
            type=1;
        }
    }
    int rows, columns;
    char buffer[100];
    printf("Enter rows\n");
    if (fgets(buffer, sizeof(buffer), stdin) == NULL){
        return 1;
    }
    if (sscanf(buffer, "%d", &rows) != 1){
        printf("Invalid input for rows.\n");
        return 1;
    }
    if (fgets(buffer, sizeof(buffer), stdin) == NULL){
        printf("Enter columns\n");
        return 1;
    }
    if (sscanf(buffer, "%d", &columns) != 1){
        printf("Invalid input for columns.\n");
        return 1;
    }
    float **p=malloc(rows*sizeof(float *));
    for (int i=0;i<rows;i++){
        p[i]=malloc(columns*sizeof(float));
    }
    for (int i=1;i<argc;i++){
        if ((strcmp(argv[i], "--sort")==0)&&(argv[i+1]==NULL||strcmp(argv[i+1], "augmented")==0)){
            SortMatrix(p, rows, columns, type);
            return 0;
        }
        else if ((strcmp(argv[i], "--print")==0)&&(argv[i+1]==NULL||strcmp(argv[i+1], "augmented")==0)){
            printMatrix(p, rows, columns, type);
            return 0;
        }
        else if ((strcmp(argv[i], "--gaussjordan")==0)&&(argv[i+1]==NULL||strcmp(argv[i+1], "augmented")==0)){
            GaussJordanElimination(p, rows, columns, type);
            return 0;
        }
        else if ((strcmp(argv[i], "--determinant")==0)&&(argv[i+1]==NULL||strcmp(argv[i+1], "augmented")==0)){
            Determinant(p, rows, columns, type);
            return 0;
        }
        else if ((strcmp(argv[i], "--inverse")==0)&&(argv[i+1]==NULL||strcmp(argv[i+1], "augmented")==0)){
            InverseMatrix(p, rows, columns, type);
            return 0;
        }
        else if ((strcmp(argv[i], "--nabla")==0)&&(argv[i+1]==NULL||strcmp(argv[i+1], "augmented")==0)){
            char ***matrixnabla=malloc(rows*sizeof(char **));
            for (int j=0;j<rows;j++){
                matrixnabla[j]=malloc(columns*sizeof(char *));
                for (int k=0;k<columns;k++){
                    matrixnabla[j][k]=malloc(100*sizeof(char));
                }
            }
            Nabla(matrixnabla, rows, columns, type);
            return 0;
        }
        else if ((strcmp(argv[i], "--multiply")==0)&&(argv[i+1]==NULL||strcmp(argv[i+1], "augmented")==0)){
            ReadMatrix(p, rows, columns, type);
            int rows2, columns2;
            char buffer1[100];
            printf("Enter rows for second matrix\n");
            if (fgets(buffer1, sizeof(buffer1), stdin) == NULL){
                fprintf(stderr, "Input rows for second matrix\n");
                return 1;
            }
            if (sscanf(buffer1, "%d", &rows2) != 1){
                fprintf(stderr, "Invalid input for rows of second matrix\n");
                return 1;
            }
            printf("Enter columns for second matrix\n");
            if (fgets(buffer1, sizeof(buffer1), stdin) == NULL){
                fprintf(stderr, "Input columns for second matrix\n");
                return 1;
            }
            if (sscanf(buffer1, "%d", &columns2) != 1){
                fprintf(stderr, "Invalid input for columns of second matrix\n");
                return 1;
            }
            if (columns != rows2){
                fprintf(stderr, "Number of columns of first matrix must be equal to number of rows of second matrix for multiplication.\n");
                return 1;
            }
            float **b=malloc(rows*sizeof(float *));
            for (int i=0;i<rows;i++){
                b[i]=malloc(columns*sizeof(float));
            }
            MultiplyMatrices(p, b, rows, columns, rows2, columns2);
            for (int i=0;i<rows;i++){
                free(b[i]);
            }
            free(b);
            return 0;
        }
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

void printMatrix(float **matrix, int rows, int columns, bool type){
    ReadMatrix(matrix, rows, columns, type);
    for (int i=0;i<rows;i++){
        for (int j=0;j<columns;j++){
            printf("%f", matrix[i][j]);
        }
        printf("\n");
    }
}

void SortMatrix(float **matrix, int rows, int columns, bool type){
    ReadMatrix(matrix, rows, columns, type);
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
int ReadMatrix(float **matrix, int rows, int columns, bool type){
    char buffer[100];
    if (type==1){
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
    else {
        for (int i=0;i<rows;i++){
            for (int j=0;j<columns;j++){
                printf("Enter a%d%d", i, j);
                if (fgets(buffer, sizeof(buffer), stdin) != NULL){
                    fprintf(stderr,"Input a non-empty element ");
                    return 1;
                }
                if (sscanf(buffer, "%f", &matrix[i][j]) != 1){
                    fprintf(stderr,"Input a non-empty element ");
                    return 1;
                }
            }
        }
    }
}
int GaussJordanElimination(float **matrix, int rows, int columns, bool type){
    ReadMatrix(matrix, rows, columns, type);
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

void Determinant(float **matrix, int rows, int columns, bool type){
        ReadMatrix(matrix, rows, columns, type);
    if (rows != columns){
        fprintf(stderr, "Matrix must be square to calculate determinant.\n");
        return;
    }
    float det=1;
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
            det*=-1;
        }
        float pivot=matrix[k][k];
        det*=pivot;
        for (int j=0;j<columns;j++){
            matrix[k][j]/=pivot;
        }
        for (int i=0;i<rows;i++){
            if (i != k){
                float factor=matrix[i][k];
                for (int j=0;j<columns;j++){
                    matrix[i][j]-=factor*matrix[k][j];
                }
            }
        }
    }
    printf("Determinant: %f\n", det);
}

void InverseMatrix(float **matrix, int rows, int columns, bool type){
    ReadMatrix(matrix, rows, columns, type);
    if (rows != columns){
        fprintf(stderr, "Matrix must be square to calculate inverse.\n");
        return;
    }
    float **augmented=malloc(rows*sizeof(float *));
    for (int i=0;i<rows;i++){
        augmented[i]=malloc(2*columns*sizeof(float));
        for (int j=0;j<columns;j++){
            augmented[i][j]=matrix[i][j];
        }
        for (int j=columns;j<2*columns;j++){
            if (j-columns==i){
                augmented[i][j]=1;
            }
            else {
                augmented[i][j]=0;
            }
        }
    }
    GaussJordanElimination(augmented, rows, 2*columns, type);
    printf("Inverse matrix:\n");
    for (int i=0;i<rows;i++){
        for (int j=columns;j<2*columns;j++){
            printf("%f ", augmented[i][j]);
        }
        printf("\n");
    }
    for (int i=0;i<rows;i++){
        free(augmented[i]);
    }
    free(augmented);
}

void Nabla(char ***matrix, int rows, int columns, bool type){
    ReadMatrix(matrix, rows, columns, type);
    if (rows != columns){
        printf("Matrix must be square to calculate nabla.\n");
        return;
    }
    float **nabla=malloc(rows*sizeof(float *));
    for (int i=0;i<rows;i++){
        nabla[i]=malloc(columns*sizeof(float));
        for (int j=0;j<columns;j++){
            if (i==j){
                nabla[i][j]=1;
            }
            else {
                nabla[i][j]=0;
            }
        }
    }
    printf("Nabla matrix:\n");
    for (int i=0;i<rows;i++){
        for (int j=0;j<columns;j++){
            printf("%f ", nabla[i][j]);
        }
        printf("\n");
    }
    for (int i=0;i<rows;i++){
        free(nabla[i]);
    }
    free(nabla);
}

void MultiplyMatrices(float **matrix1, float **matrix2, int rows1, int columns1, int rows2, int columns2){
    if (columns1 != rows2){
        fprintf(stderr, "Number of columns of first matrix must be equal to number of rows of second matrix for multiplication.\n");
        return;
    }
    float **result=malloc(rows1*sizeof(float *));
    for (int i=0;i<rows1;i++){
        result[i]=malloc(columns2*sizeof(float));
        for (int j=0;j<columns2;j++){
            result[i][j]=0;
            for (int k=0;k<columns1;k++){
                result[i][j]+=matrix1[i][k]*matrix2[k][j];
            }
        }
    }
    printf("Result of multiplication:\n");
    for (int i=0;i<rows1;i++){
        for (int j=0;j<columns2;j++){
            printf("%f ", result[i][j]);
        }
        printf("\n");
    }
    for (int i=0;i<rows1;i++){
        free(result[i]);
    }
    free(result);
}

int partialDerivative(char ***matrix, int rows, int columns, char *buffer){
    /*double coefficient=1.0;
    for (int i=0;i<rows;i++){
        for (int j=0;j<columns;j++){
            if (matrix[i][j][0]=='-'){
                coefficient=-1.0;
            }
            for (int k=0;matrix[i][j][k]!='\0';k++){
                if (k==0){
                    while (matrix[i][j][k]!='\0'&&(matrix[i][j][k]>'0'&&matrix[i][j][k]<'9')&&matrix[i][j][k]!='x'){
                        coefficient*=matrix[i][j][k]-'0';
                        k++;
                    }
                    k--;
                }
                for (int l=0;matrix[i][j][l]!='\0';l++){
                    if (matrix[i][j][l]=='x'){
                        //check if the next character is a number
                        if (matrix[i][j][l+1]>='0'&&matrix[i][j][l+1]<='9'){
                            //group together
                            char temp[100];
                            int m=0;
                            while (matrix[i][j][l]!='\0'&&(matrix[i][j][l]!='+'&&matrix[i][j][l]!='-')){
                                temp[m]=matrix[i][j][l];
                                m++;
                                l++;
                            }
                            temp[m]='\0';
                            //replace the original string with the grouped string
                            strcpy(matrix[i][j], temp);
                        }
                    }
                    //take partial derivative of the grouped string with respect to x1 up to xn
                }
            }
        }
    }*/
    buffer[0] = '\0';

    // Find max variable n (from x1..xn)
    int max_var = 1;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            for (int k = 0; matrix[i][j][k] != '\0'; k++) {
                if (matrix[i][j][k] == 'x' && matrix[i][j][k + 1] >= '0' && matrix[i][j][k + 1] <= '9') {
                    int v = matrix[i][j][k + 1] - '0';
                    if (v > max_var) max_var = v;
                }
            }
        }
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            strcat(buffer, "(");

            // Take partial derivative with respect to x1 up to xn
            for (int var = 1; var <= max_var; var++) {
                double coefficient = 1.0;
                int k = 0;

                if (matrix[i][j][k] == '-') {
                    coefficient = -1.0;
                    k++;
                }

                // Read leading integer coefficient (including '0' and '9')
                if (matrix[i][j][k] >= '0' && matrix[i][j][k] <= '9') {
                    double num = 0.0;
                    while (matrix[i][j][k] >= '0' && matrix[i][j][k] <= '9') {
                        num = num * 10 + (matrix[i][j][k] - '0');
                        k++;
                    }
                    coefficient *= num;
                }

                // Scan variables in the grouped term without overwriting matrix[i][j]
                char temp[100] = "";
                int count = 0;
                for (int l = k; matrix[i][j][l] != '\0' && matrix[i][j][l] != '+' && matrix[i][j][l] != '-'; l++) {
                    if (matrix[i][j][l] == 'x' && matrix[i][j][l + 1] >= '0' && matrix[i][j][l + 1] <= '9') {
                        int v = matrix[i][j][l + 1] - '0';
                        if (v == var) {
                            count++;
                            if (count > 1) { // keep extra copies if x_var appears more than once
                                char vstr[10];
                                sprintf(vstr, "x%d", v);
                                strcat(temp, vstr);
                            }
                        } else {
                            char vstr[10];
                            sprintf(vstr, "x%d", v);
                            strcat(temp, vstr);
                        }
                        l++; // skip digit after 'x'
                    }
                }

                char part[120];
                if (count == 0) {
                    strcpy(part, "0");
                } else {
                    sprintf(part, "%.2g%s", coefficient * count, temp);
                }

                strcat(buffer, part);
                if (var < max_var) strcat(buffer, ", ");
            }

            strcat(buffer, ")\t");
        }
        strcat(buffer, "\n");
    }
    return 0;
}

