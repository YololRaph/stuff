#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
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
int partialDerivative(char ***matrix, int rows, int columns, char *buffer);
int partialDerivativeN(char ***matrix, int rows, int columns, char *buffer, size_t buf_size);
#ifndef UNIT_TEST
int main(int argc, char *argv[]){
    if (argc==1){
        printf("Type <./Matrices --help> for help\n");
        return 0;
    }
    for (int i=1;i<argc;i++){
        if (strcmp(argv[i], "--help")==0){
            printf( "Options: \n1. Sort matrix<./Matrices --sort augmented(leave blank for non-augmented)>\n2. Print matrix<./Matrices --print augmented(leave blank for non-augmented)>\n3. Perform Gauss-Jordan elimination<./Matrices --gaussjordan augmented(leave blank for non-augmented)>\n4. Help\n5. Determinant<./Matrices --determinant augmented(leave blank for non-augmented)>\n6. Inverse matrix<./Matrices --inverse augmented(leave blank for non-augmented)>\n7. Nabla<./Matrices --nabla augmented(leave blank for non-augmented)>\n8. Mulyiplication of two matrices<./Matrices --multiply augmented(leave blank for non-augmented)>\n");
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
    printf("Enter columns\n");
    if (fgets(buffer, sizeof(buffer), stdin) == NULL){
        printf("Enter columns\n");
        return 1;
    }
    if (sscanf(buffer, "%d", &columns) != 1){
        printf("Invalid input for columns.\n");
        return 1;
    }
    if (rows <= 0 || columns <= 0){
        fprintf(stderr, "Rows and columns must be positive.\n");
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
            for (int j=0;j<rows;j++){
                free(p[j]);
            }
            free(p);
            char ***matrixnabla=malloc((size_t)rows*sizeof(char **));
            if (!matrixnabla) return 1;
            for (int j=0;j<rows;j++){
                matrixnabla[j]=malloc((size_t)columns*sizeof(char *));
                if (!matrixnabla[j]) return 1;
                for (int k=0;k<columns;k++){
                    matrixnabla[j][k]=malloc(100*sizeof(char));
                    if (!matrixnabla[j][k]) return 1;
                }
            }
            Nabla(matrixnabla, rows, columns, type);
            for (int j=0;j<rows;j++){
                for (int k=0;k<columns;k++){
                    free(matrixnabla[j][k]);
                }
                free(matrixnabla[j]);
            }
            free(matrixnabla);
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
#endif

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
    return 0;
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
    return 0;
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
    (void)type;
    if (!matrix || rows <= 0 || columns <= 0){
        fprintf(stderr, "Invalid matrix dimensions for nabla.\n");
        return;
    }
    for (int i=0;i<rows;i++){
        if (!matrix[i]){
            fprintf(stderr, "Invalid matrix row for nabla.\n");
            return;
        }
        for (int j=0;j<columns;j++){
            if (!matrix[i][j]){
                fprintf(stderr, "Invalid matrix cell for nabla.\n");
                return;
            }
            if (fgets(matrix[i][j], 100, stdin) == NULL){
                fprintf(stderr, "Failed to read expression for [%d][%d].\n", i, j);
                return;
            }
            size_t len = strlen(matrix[i][j]);
            while (len > 0 && (matrix[i][j][len - 1] == '\n' || matrix[i][j][len - 1] == '\r')){
                matrix[i][j][--len] = '\0';
            }
        }
    }
    size_t cells = (size_t)rows * (size_t)columns;
    size_t buf_size = 65536;
    if (cells <= (SIZE_MAX - 4096) / 1024){
        size_t scaled = cells * 1024 + 4096;
        if (scaled > buf_size) buf_size = scaled;
    }
    char *out = (char *)malloc(buf_size);
    if (!out){
        fprintf(stderr, "Memory allocation failed in nabla.\n");
        return;
    }
    if (partialDerivativeN(matrix, rows, columns, out, buf_size) != 0){
        fprintf(stderr, "Failed to compute partial derivatives.\n");
        free(out);
        return;
    }
    printf("Nabla matrix:\n%s", out);
    free(out);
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

typedef enum {
    EXPR_NUM,
    EXPR_VAR,
    EXPR_NEG,
    EXPR_ADD,
    EXPR_SUB,
    EXPR_MUL,
    EXPR_DIV,
    EXPR_POW,
    EXPR_SIN,
    EXPR_COS,
    EXPR_TAN,
    EXPR_EXP,
    EXPR_LN,
    EXPR_SQRT
} ExprType;

typedef struct ExprNode {
    ExprType type;
    double value;
    int var_index;
    struct ExprNode *left;
    struct ExprNode *right;
} ExprNode;

void freeExpr(ExprNode *node) {
    if (!node) return;
    freeExpr(node->left);
    freeExpr(node->right);
    free(node);
}

static ExprNode *makeNum(double v) {
    ExprNode *node = (ExprNode *)malloc(sizeof(ExprNode));
    if (!node) return NULL;
    node->type = EXPR_NUM;
    node->value = v;
    node->var_index = 0;
    node->left = NULL;
    node->right = NULL;
    return node;
}

static ExprNode *makeVar(int idx) {
    ExprNode *node = (ExprNode *)malloc(sizeof(ExprNode));
    if (!node) return NULL;
    node->type = EXPR_VAR;
    node->value = 0.0;
    node->var_index = idx;
    node->left = NULL;
    node->right = NULL;
    return node;
}

static ExprNode *makeUnary(ExprType t, ExprNode *child) {
    if (!child) return NULL;
    ExprNode *node = (ExprNode *)malloc(sizeof(ExprNode));
    if (!node) {
        freeExpr(child);
        return NULL;
    }
    node->type = t;
    node->value = 0.0;
    node->var_index = 0;
    node->left = child;
    node->right = NULL;
    return node;
}

static ExprNode *makeBinary(ExprType t, ExprNode *l, ExprNode *r) {
    if (!l || !r) {
        freeExpr(l);
        freeExpr(r);
        return NULL;
    }
    ExprNode *node = (ExprNode *)malloc(sizeof(ExprNode));
    if (!node) {
        freeExpr(l);
        freeExpr(r);
        return NULL;
    }
    node->type = t;
    node->value = 0.0;
    node->var_index = 0;
    node->left = l;
    node->right = r;
    return node;
}

ExprNode *cloneExpr(const ExprNode *node) {
    if (!node) return NULL;
    ExprNode *l = node->left ? cloneExpr(node->left) : NULL;
    if (node->left && !l) return NULL;
    ExprNode *r = node->right ? cloneExpr(node->right) : NULL;
    if (node->right && !r) {
        freeExpr(l);
        return NULL;
    }
    ExprNode *copy = (ExprNode *)malloc(sizeof(ExprNode));
    if (!copy) {
        freeExpr(l);
        freeExpr(r);
        return NULL;
    }
    *copy = *node;
    copy->left = l;
    copy->right = r;
    return copy;
}

#define MAX_EXPR_DEPTH 256

typedef struct {
    const char *p;
    int depth;
} Parser;

static void skipSpace(Parser *ps) {
    while (*ps->p != '\0' && isspace((unsigned char)*ps->p)) {
        ps->p++;
    }
}

static bool matchFunc(const char *s, ExprType *out_type, const char **after_paren) {
    static const struct {
        const char *name;
        size_t len;
        ExprType type;
    } funcs[] = {
        { "sin",  3, EXPR_SIN  },
        { "cos",  3, EXPR_COS  },
        { "tan",  3, EXPR_TAN  },
        { "exp",  3, EXPR_EXP  },
        { "ln",   2, EXPR_LN   },
        { "sqrt", 4, EXPR_SQRT }
    };

    for (size_t i = 0; i < sizeof(funcs) / sizeof(funcs[0]); i++) {
        if (strncmp(s, funcs[i].name, funcs[i].len) == 0) {
            const char *q = s + funcs[i].len;
            while (*q != '\0' && isspace((unsigned char)*q)) {
                q++;
            }
            if (*q == '(') {
                if (out_type) *out_type = funcs[i].type;
                if (after_paren) *after_paren = q + 1;
                return true;
            }
        }
    }
    return false;
}

static bool isImplicitMulNext(const char *p) {
    if (*p == '(') return true;
    if (*p == 'x' && isdigit((unsigned char)p[1])) return true;
    return matchFunc(p, NULL, NULL);
}

static ExprNode *parseExpr(Parser *ps);
static ExprNode *parseUnary(Parser *ps);

static ExprNode *parsePrimary(Parser *ps) {
    if (ps->depth >= MAX_EXPR_DEPTH) return NULL;
    ps->depth++;

    ExprNode *res = NULL;
    skipSpace(ps);
    if (*ps->p == '(') {
        ps->p++;
        ExprNode *inner = parseExpr(ps);
        if (inner) {
            skipSpace(ps);
            if (*ps->p == ')') {
                ps->p++;
                res = inner;
            } else {
                freeExpr(inner);
            }
        }
        ps->depth--;
        return res;
    }

    ExprType func_type = EXPR_SIN;
    const char *after_paren = NULL;
    if (matchFunc(ps->p, &func_type, &after_paren)) {
        ps->p = after_paren;
        ExprNode *arg = parseExpr(ps);
        if (arg) {
            skipSpace(ps);
            if (*ps->p == ')') {
                ps->p++;
                res = makeUnary(func_type, arg);
            } else {
                freeExpr(arg);
            }
        }
        ps->depth--;
        return res;
    }

    if (*ps->p == 'x') {
        if (isdigit((unsigned char)ps->p[1])) {
            errno = 0;
            char *end = NULL;
            long idx = strtol(ps->p + 1, &end, 10);
            if (errno != ERANGE && end != ps->p + 1 && idx >= 1 && idx <= INT_MAX) {
                ps->p = end;
                res = makeVar((int)idx);
            }
        }
        ps->depth--;
        return res;
    }

    if (isdigit((unsigned char)*ps->p) || (*ps->p == '.' && isdigit((unsigned char)ps->p[1]))) {
        /* Do not let strtod consume 0x... as hexadecimal; treat leading 0 as 0 followed by x<digits>. */
        if (ps->p[0] == '0' && (ps->p[1] == 'x' || ps->p[1] == 'X')) {
            ps->p += 1;
            res = makeNum(0.0);
            ps->depth--;
            return res;
        }
        char *end = NULL;
        double val = strtod(ps->p, &end);
        if (end != ps->p && isfinite(val)) {
            ps->p = end;
            res = makeNum(val);
        }
        ps->depth--;
        return res;
    }

    ps->depth--;
    return NULL;
}

static ExprNode *parsePower(Parser *ps) {
    if (ps->depth >= MAX_EXPR_DEPTH) return NULL;
    ps->depth++;

    ExprNode *base = parsePrimary(ps);
    if (!base) {
        ps->depth--;
        return NULL;
    }
    skipSpace(ps);
    if (*ps->p == '^') {
        ps->p++;
        ExprNode *exp_node = parseUnary(ps);
        if (!exp_node) {
            freeExpr(base);
            ps->depth--;
            return NULL;
        }
        base = makeBinary(EXPR_POW, base, exp_node);
    }
    ps->depth--;
    return base;
}

static ExprNode *parseUnary(Parser *ps) {
    if (ps->depth >= MAX_EXPR_DEPTH) return NULL;
    ps->depth++;

    ExprNode *res = NULL;
    skipSpace(ps);
    if (*ps->p == '+') {
        ps->p++;
        res = parseUnary(ps);
    } else if (*ps->p == '-') {
        ps->p++;
        ExprNode *operand = parseUnary(ps);
        res = makeUnary(EXPR_NEG, operand);
    } else {
        res = parsePower(ps);
    }
    ps->depth--;
    return res;
}

static ExprNode *parseTerm(Parser *ps) {
    ExprNode *lhs = parseUnary(ps);
    if (!lhs) return NULL;
    while (1) {
        skipSpace(ps);
        if (*ps->p == '*' || *ps->p == '/') {
            char op = *ps->p++;
            ExprNode *rhs = parseUnary(ps);
            if (!rhs) {
                freeExpr(lhs);
                return NULL;
            }
            lhs = makeBinary(op == '*' ? EXPR_MUL : EXPR_DIV, lhs, rhs);
            if (!lhs) return NULL;
        } else if (isImplicitMulNext(ps->p)) {
            ExprNode *rhs = parseUnary(ps);
            if (!rhs) {
                freeExpr(lhs);
                return NULL;
            }
            lhs = makeBinary(EXPR_MUL, lhs, rhs);
            if (!lhs) return NULL;
        } else {
            break;
        }
    }
    return lhs;
}

static ExprNode *parseExpr(Parser *ps) {
    if (ps->depth >= MAX_EXPR_DEPTH) return NULL;
    ps->depth++;

    ExprNode *lhs = parseTerm(ps);
    if (!lhs) {
        ps->depth--;
        return NULL;
    }
    while (1) {
        skipSpace(ps);
        if (*ps->p == '+' || *ps->p == '-') {
            char op = *ps->p++;
            ExprNode *rhs = parseTerm(ps);
            if (!rhs) {
                freeExpr(lhs);
                ps->depth--;
                return NULL;
            }
            lhs = makeBinary(op == '+' ? EXPR_ADD : EXPR_SUB, lhs, rhs);
            if (!lhs) {
                ps->depth--;
                return NULL;
            }
        } else {
            break;
        }
    }
    ps->depth--;
    return lhs;
}

ExprNode *parseExpression(const char *input) {
    if (!input) return NULL;
    Parser ps = { input, 0 };
    skipSpace(&ps);
    if (*ps.p == '\0') return NULL;
    ExprNode *root = parseExpr(&ps);
    if (!root) return NULL;
    skipSpace(&ps);
    if (*ps.p != '\0') {
        freeExpr(root);
        return NULL;
    }
    return root;
}

int maxVarInExpr(const ExprNode *node) {
    if (!node) return 0;
    if (node->type == EXPR_VAR) return node->var_index;
    int l = maxVarInExpr(node->left);
    int r = maxVarInExpr(node->right);
    return l > r ? l : r;
}

bool dependsOnVar(const ExprNode *node, int var) {
    if (!node) return false;
    if (node->type == EXPR_VAR) return node->var_index == var;
    return dependsOnVar(node->left, var) || dependsOnVar(node->right, var);
}

double evalExpr(const ExprNode *node, const double *vars, int num_vars) {
    if (!node) return NAN;
    switch (node->type) {
        case EXPR_NUM:
            return node->value;
        case EXPR_VAR:
            if (!vars || node->var_index < 1 || node->var_index > num_vars) {
                return NAN;
            }
            return vars[node->var_index - 1];
        case EXPR_NEG: {
            double a = evalExpr(node->left, vars, num_vars);
            return isnan(a) ? NAN : -a;
        }
        case EXPR_ADD: {
            double l = evalExpr(node->left, vars, num_vars);
            double r = evalExpr(node->right, vars, num_vars);
            if (isnan(l) || isnan(r)) return NAN;
            double res = l + r;
            return isfinite(res) ? res : NAN;
        }
        case EXPR_SUB: {
            double l = evalExpr(node->left, vars, num_vars);
            double r = evalExpr(node->right, vars, num_vars);
            if (isnan(l) || isnan(r)) return NAN;
            double res = l - r;
            return isfinite(res) ? res : NAN;
        }
        case EXPR_MUL: {
            double l = evalExpr(node->left, vars, num_vars);
            double r = evalExpr(node->right, vars, num_vars);
            if (isnan(l) || isnan(r)) return NAN;
            double res = l * r;
            return isfinite(res) ? res : NAN;
        }
        case EXPR_DIV: {
            double l = evalExpr(node->left, vars, num_vars);
            double r = evalExpr(node->right, vars, num_vars);
            if (isnan(l) || isnan(r) || r == 0.0) return NAN;
            double res = l / r;
            return isfinite(res) ? res : NAN;
        }
        case EXPR_POW: {
            double l = evalExpr(node->left, vars, num_vars);
            double r = evalExpr(node->right, vars, num_vars);
            if (isnan(l) || isnan(r)) return NAN;
            if (l == 0.0 && r < 0.0) return NAN;
            double res = pow(l, r);
            return isfinite(res) ? res : NAN;
        }
        case EXPR_SIN: {
            double a = evalExpr(node->left, vars, num_vars);
            return isnan(a) ? NAN : sin(a);
        }
        case EXPR_COS: {
            double a = evalExpr(node->left, vars, num_vars);
            return isnan(a) ? NAN : cos(a);
        }
        case EXPR_TAN: {
            double a = evalExpr(node->left, vars, num_vars);
            if (isnan(a)) return NAN;
            double res = tan(a);
            return isfinite(res) ? res : NAN;
        }
        case EXPR_EXP: {
            double a = evalExpr(node->left, vars, num_vars);
            if (isnan(a)) return NAN;
            double res = exp(a);
            return isfinite(res) ? res : NAN;
        }
        case EXPR_LN: {
            double a = evalExpr(node->left, vars, num_vars);
            if (isnan(a) || a <= 0.0) return NAN;
            return log(a);
        }
        case EXPR_SQRT: {
            double a = evalExpr(node->left, vars, num_vars);
            if (isnan(a) || a < 0.0) return NAN;
            return sqrt(a);
        }
        default:
            return NAN;
    }
}

ExprNode *diffExpr(const ExprNode *node, int var) {
    if (!node) return NULL;
    switch (node->type) {
        case EXPR_NUM:
            return makeNum(0.0);
        case EXPR_VAR:
            return makeNum(node->var_index == var ? 1.0 : 0.0);
        case EXPR_NEG:
            return makeUnary(EXPR_NEG, diffExpr(node->left, var));
        case EXPR_ADD:
        case EXPR_SUB:
            return makeBinary(node->type, diffExpr(node->left, var), diffExpr(node->right, var));
        case EXPR_MUL: {
            ExprNode *du = diffExpr(node->left, var);
            ExprNode *v = cloneExpr(node->right);
            ExprNode *u = cloneExpr(node->left);
            ExprNode *dv = diffExpr(node->right, var);
            return makeBinary(EXPR_ADD,
                              makeBinary(EXPR_MUL, du, v),
                              makeBinary(EXPR_MUL, u, dv));
        }
        case EXPR_DIV: {
            ExprNode *du = diffExpr(node->left, var);
            ExprNode *v1 = cloneExpr(node->right);
            ExprNode *u = cloneExpr(node->left);
            ExprNode *dv = diffExpr(node->right, var);
            ExprNode *v2 = cloneExpr(node->right);
            ExprNode *num = makeBinary(EXPR_SUB,
                                       makeBinary(EXPR_MUL, du, v1),
                                       makeBinary(EXPR_MUL, u, dv));
            ExprNode *den = makeBinary(EXPR_POW, v2, makeNum(2.0));
            return makeBinary(EXPR_DIV, num, den);
        }
        case EXPR_POW: {
            const ExprNode *u = node->left;
            const ExprNode *v = node->right;
            if (!dependsOnVar(v, var)) {
                ExprNode *v_minus_1 = makeBinary(EXPR_SUB, cloneExpr(v), makeNum(1.0));
                ExprNode *pow_part = makeBinary(EXPR_POW, cloneExpr(u), v_minus_1);
                ExprNode *coeff_pow = makeBinary(EXPR_MUL, cloneExpr(v), pow_part);
                return makeBinary(EXPR_MUL, coeff_pow, diffExpr(u, var));
            } else {
                ExprNode *u_pow_v = makeBinary(EXPR_POW, cloneExpr(u), cloneExpr(v));
                ExprNode *t1 = makeBinary(EXPR_MUL,
                                          diffExpr(v, var),
                                          makeUnary(EXPR_LN, cloneExpr(u)));
                ExprNode *t2 = makeBinary(EXPR_DIV,
                                          makeBinary(EXPR_MUL, cloneExpr(v), diffExpr(u, var)),
                                          cloneExpr(u));
                return makeBinary(EXPR_MUL, u_pow_v, makeBinary(EXPR_ADD, t1, t2));
            }
        }
        case EXPR_SIN:
            return makeBinary(EXPR_MUL,
                              makeUnary(EXPR_COS, cloneExpr(node->left)),
                              diffExpr(node->left, var));
        case EXPR_COS:
            return makeBinary(EXPR_MUL,
                              makeUnary(EXPR_NEG, makeUnary(EXPR_SIN, cloneExpr(node->left))),
                              diffExpr(node->left, var));
        case EXPR_TAN:
            return makeBinary(EXPR_DIV,
                              diffExpr(node->left, var),
                              makeBinary(EXPR_POW,
                                         makeUnary(EXPR_COS, cloneExpr(node->left)),
                                         makeNum(2.0)));
        case EXPR_EXP:
            return makeBinary(EXPR_MUL,
                              makeUnary(EXPR_EXP, cloneExpr(node->left)),
                              diffExpr(node->left, var));
        case EXPR_LN:
            return makeBinary(EXPR_DIV, diffExpr(node->left, var), cloneExpr(node->left));
        case EXPR_SQRT:
            return makeBinary(EXPR_DIV,
                              diffExpr(node->left, var),
                              makeBinary(EXPR_MUL,
                                         makeNum(2.0),
                                         makeUnary(EXPR_SQRT, cloneExpr(node->left))));
        default:
            return NULL;
    }
}

static double normalizeZero(double v) {
    return (v == 0.0) ? 0.0 : v;
}

static bool isZeroNode(const ExprNode *n) {
    return n != NULL && n->type == EXPR_NUM && n->value == 0.0;
}

static bool isOneNode(const ExprNode *n) {
    return n != NULL && n->type == EXPR_NUM && n->value == 1.0;
}

static bool isNegOneNode(const ExprNode *n) {
    return n != NULL && n->type == EXPR_NUM && n->value == -1.0;
}

ExprNode *simplifyExpr(ExprNode *node);

static ExprNode *simplifyMul(ExprNode *node) {
    ExprNode *l = node->left;
    ExprNode *r = node->right;

    if (l->type == EXPR_NUM && r->type == EXPR_NUM) {
        double prod = l->value * r->value;
        if (isfinite(prod)) {
            node->type = EXPR_NUM;
            node->value = normalizeZero(prod);
            node->left = NULL;
            node->right = NULL;
            freeExpr(l);
            freeExpr(r);
            return node;
        }
    }

    if (isZeroNode(l) || isZeroNode(r)) {
        node->type = EXPR_NUM;
        node->value = 0.0;
        node->left = NULL;
        node->right = NULL;
        freeExpr(l);
        freeExpr(r);
        return node;
    }

    /* Canonicalize u * NUM(c) -> NUM(c) * u */
    if (l->type != EXPR_NUM && r->type == EXPR_NUM) {
        node->left = r;
        node->right = l;
        l = node->left;
        r = node->right;
    }

    /* Fold unary negation on right factor into numeric left factor */
    if (l->type == EXPR_NUM && r->type == EXPR_NEG) {
        l->value = normalizeZero(-l->value);
        ExprNode *inner = r->left;
        r->left = NULL;
        freeExpr(r);
        node->right = inner;
        r = inner;
    }

    /* Merge numeric coefficients across nested MUL */
    if (l->type == EXPR_NUM && r->type == EXPR_MUL && r->left->type == EXPR_NUM) {
        double prod = l->value * r->left->value;
        if (isfinite(prod)) {
            l->value = normalizeZero(prod);
            ExprNode *u = r->right;
            r->right = NULL;
            freeExpr(r);
            node->right = u;
            r = u;
        }
    } else if (l->type == EXPR_MUL && l->left->type == EXPR_NUM &&
               r->type == EXPR_MUL && r->left->type == EXPR_NUM) {
        double prod = l->left->value * r->left->value;
        if (isfinite(prod)) {
            ExprNode *num = l->left;
            num->value = normalizeZero(prod);
            ExprNode *u = l->right;
            ExprNode *v = r->right;
            freeExpr(r->left);
            r->left = u;
            r->right = v;
            l->left = NULL;
            l->right = NULL;
            free(l);
            node->left = num;
            node->right = simplifyExpr(r);
            l = node->left;
            r = node->right;
        }
    } else if (l->type != EXPR_NUM && r->type == EXPR_MUL && r->left->type == EXPR_NUM) {
        ExprNode *num = r->left;
        r->left = l;
        node->left = num;
        node->right = simplifyExpr(r);
        l = node->left;
        r = node->right;
    } else if (l->type == EXPR_MUL && l->left->type == EXPR_NUM && r->type != EXPR_NUM) {
        ExprNode *num = l->left;
        l->left = l->right;
        l->right = r;
        node->left = num;
        node->right = simplifyExpr(l);
        l = node->left;
        r = node->right;
    }

    /* Re-merge/fold if recursive simplification produced a numeric factor */
    if (l->type == EXPR_NUM && r->type == EXPR_NUM) {
        double prod = l->value * r->value;
        if (isfinite(prod)) {
            node->type = EXPR_NUM;
            node->value = normalizeZero(prod);
            node->left = NULL;
            node->right = NULL;
            freeExpr(l);
            freeExpr(r);
            return node;
        }
    }
    if (l->type == EXPR_NUM && r->type == EXPR_MUL && r->left->type == EXPR_NUM) {
        double prod = l->value * r->left->value;
        if (isfinite(prod)) {
            l->value = normalizeZero(prod);
            ExprNode *u = r->right;
            r->right = NULL;
            freeExpr(r);
            node->right = u;
            r = u;
        }
    }

    if (isZeroNode(l) || isZeroNode(r)) {
        node->type = EXPR_NUM;
        node->value = 0.0;
        node->left = NULL;
        node->right = NULL;
        freeExpr(l);
        freeExpr(r);
        return node;
    }
    if (isOneNode(l)) {
        node->left = NULL;
        node->right = NULL;
        freeExpr(l);
        free(node);
        return r;
    }
    if (isOneNode(r)) {
        node->left = NULL;
        node->right = NULL;
        freeExpr(r);
        free(node);
        return l;
    }
    if (isNegOneNode(l)) {
        freeExpr(l);
        node->type = EXPR_NEG;
        node->left = r;
        node->right = NULL;
        return simplifyExpr(node);
    }
    if (isNegOneNode(r)) {
        freeExpr(r);
        node->type = EXPR_NEG;
        node->left = l;
        node->right = NULL;
        return simplifyExpr(node);
    }

    return node;
}

ExprNode *simplifyExpr(ExprNode *node) {
    if (!node) return NULL;
    if (node->left) {
        node->left = simplifyExpr(node->left);
    }
    if (node->right) {
        node->right = simplifyExpr(node->right);
    }

    switch (node->type) {
        case EXPR_NUM:
            node->value = normalizeZero(node->value);
            return node;

        case EXPR_NEG: {
            ExprNode *u = node->left;
            if (u->type == EXPR_NUM) {
                node->type = EXPR_NUM;
                node->value = normalizeZero(-u->value);
                node->left = NULL;
                freeExpr(u);
                return node;
            }
            if (u->type == EXPR_NEG) {
                ExprNode *inner = u->left;
                u->left = NULL;
                freeExpr(u);
                node->left = NULL;
                free(node);
                return inner;
            }
            return node;
        }

        case EXPR_ADD: {
            ExprNode *l = node->left;
            ExprNode *r = node->right;
            if (l->type == EXPR_NUM && r->type == EXPR_NUM) {
                double res = l->value + r->value;
                if (isfinite(res)) {
                    node->type = EXPR_NUM;
                    node->value = normalizeZero(res);
                    node->left = NULL;
                    node->right = NULL;
                    freeExpr(l);
                    freeExpr(r);
                    return node;
                }
            }
            if (isZeroNode(l)) {
                node->left = NULL;
                node->right = NULL;
                freeExpr(l);
                free(node);
                return r;
            }
            if (isZeroNode(r)) {
                node->left = NULL;
                node->right = NULL;
                freeExpr(r);
                free(node);
                return l;
            }
            if (r->type == EXPR_NEG) {
                ExprNode *inner = r->left;
                r->left = NULL;
                freeExpr(r);
                node->type = EXPR_SUB;
                node->right = inner;
                return node;
            }
            if (r->type == EXPR_NUM && r->value < 0.0) {
                r->value = normalizeZero(-r->value);
                node->type = EXPR_SUB;
                return node;
            }
            return node;
        }

        case EXPR_SUB: {
            ExprNode *l = node->left;
            ExprNode *r = node->right;
            if (l->type == EXPR_NUM && r->type == EXPR_NUM) {
                double res = l->value - r->value;
                if (isfinite(res)) {
                    node->type = EXPR_NUM;
                    node->value = normalizeZero(res);
                    node->left = NULL;
                    node->right = NULL;
                    freeExpr(l);
                    freeExpr(r);
                    return node;
                }
            }
            if (isZeroNode(r)) {
                node->left = NULL;
                node->right = NULL;
                freeExpr(r);
                free(node);
                return l;
            }
            if (isZeroNode(l)) {
                freeExpr(l);
                node->type = EXPR_NEG;
                node->left = r;
                node->right = NULL;
                return simplifyExpr(node);
            }
            if (r->type == EXPR_NEG) {
                ExprNode *inner = r->left;
                r->left = NULL;
                freeExpr(r);
                node->type = EXPR_ADD;
                node->right = inner;
                return node;
            }
            if (r->type == EXPR_NUM && r->value < 0.0) {
                r->value = normalizeZero(-r->value);
                node->type = EXPR_ADD;
                return node;
            }
            return node;
        }

        case EXPR_MUL:
            return simplifyMul(node);

        case EXPR_DIV: {
            ExprNode *l = node->left;
            ExprNode *r = node->right;
            if (l->type == EXPR_NUM && r->type == EXPR_NUM && !isZeroNode(r)) {
                double res = l->value / r->value;
                if (isfinite(res)) {
                    node->type = EXPR_NUM;
                    node->value = normalizeZero(res);
                    node->left = NULL;
                    node->right = NULL;
                    freeExpr(l);
                    freeExpr(r);
                    return node;
                }
            }
            if (isZeroNode(l) && !isZeroNode(r)) {
                node->type = EXPR_NUM;
                node->value = 0.0;
                node->left = NULL;
                node->right = NULL;
                freeExpr(l);
                freeExpr(r);
                return node;
            }
            if (isOneNode(r)) {
                node->left = NULL;
                node->right = NULL;
                freeExpr(r);
                free(node);
                return l;
            }
            return node;
        }

        case EXPR_POW: {
            ExprNode *l = node->left;
            ExprNode *r = node->right;
            if (l->type == EXPR_NUM && r->type == EXPR_NUM) {
                if (!(isZeroNode(l) && r->value < 0.0)) {
                    double res = pow(l->value, r->value);
                    if (isfinite(res)) {
                        node->type = EXPR_NUM;
                        node->value = normalizeZero(res);
                        node->left = NULL;
                        node->right = NULL;
                        freeExpr(l);
                        freeExpr(r);
                        return node;
                    }
                }
            }
            if (isZeroNode(r)) {
                node->type = EXPR_NUM;
                node->value = 1.0;
                node->left = NULL;
                node->right = NULL;
                freeExpr(l);
                freeExpr(r);
                return node;
            }
            if (isOneNode(r)) {
                node->left = NULL;
                node->right = NULL;
                freeExpr(r);
                free(node);
                return l;
            }
            if (isOneNode(l)) {
                node->type = EXPR_NUM;
                node->value = 1.0;
                node->left = NULL;
                node->right = NULL;
                freeExpr(l);
                freeExpr(r);
                return node;
            }
            if (isZeroNode(l) && r->type == EXPR_NUM && r->value > 0.0) {
                node->type = EXPR_NUM;
                node->value = 0.0;
                node->left = NULL;
                node->right = NULL;
                freeExpr(l);
                freeExpr(r);
                return node;
            }
            return node;
        }

        default:
            return node;
    }
}

typedef struct {
    char *data;
    size_t len;
    size_t cap;
    bool oom;
} StrBuf;

static void sbInit(StrBuf *sb) {
    sb->data = NULL;
    sb->len = 0;
    sb->cap = 0;
    sb->oom = false;
}

static void sbFree(StrBuf *sb) {
    free(sb->data);
    sb->data = NULL;
    sb->len = 0;
    sb->cap = 0;
}

static bool sbReserve(StrBuf *sb, size_t extra) {
    if (sb->oom) return false;
    if (extra > SIZE_MAX - sb->len - 1) {
        sb->oom = true;
        return false;
    }
    size_t needed = sb->len + extra + 1;
    if (needed <= sb->cap) return true;
    size_t new_cap = sb->cap ? sb->cap : 64;
    while (new_cap < needed) {
        if (new_cap > SIZE_MAX / 2) {
            new_cap = needed;
            break;
        }
        new_cap *= 2;
    }
    char *new_data = (char *)realloc(sb->data, new_cap);
    if (!new_data) {
        sb->oom = true;
        return false;
    }
    sb->data = new_data;
    sb->cap = new_cap;
    return true;
}

static void sbAppendN(StrBuf *sb, const char *s, size_t n) {
    if (!sbReserve(sb, n)) return;
    if (n > 0) memcpy(sb->data + sb->len, s, n);
    sb->len += n;
    sb->data[sb->len] = '\0';
}

static void sbAppend(StrBuf *sb, const char *s) {
    sbAppendN(sb, s, strlen(s));
}

static void sbAppendChar(StrBuf *sb, char c) {
    sbAppendN(sb, &c, 1);
}

typedef enum {
    PREC_ADD = 1,
    PREC_MUL = 2,
    PREC_NEG = 3,
    PREC_POW = 4,
    PREC_ATOM = 5
} ExprPrec;

static int exprPrec(const ExprNode *node) {
    switch (node->type) {
        case EXPR_ADD:
        case EXPR_SUB:
            return PREC_ADD;
        case EXPR_MUL:
        case EXPR_DIV:
            return PREC_MUL;
        case EXPR_NEG:
            return PREC_NEG;
        case EXPR_NUM:
            return (node->value < 0.0) ? PREC_NEG : PREC_ATOM;
        case EXPR_POW:
            return PREC_POW;
        default:
            return PREC_ATOM;
    }
}

static bool startsWithMinus(const ExprNode *node) {
    if (!node) return false;
    if (node->type == EXPR_NEG) return true;
    if (node->type == EXPR_NUM && node->value < 0.0) return true;
    if (node->type == EXPR_ADD || node->type == EXPR_SUB) {
        return startsWithMinus(node->left);
    }
    if (node->type == EXPR_MUL || node->type == EXPR_DIV) {
        if (exprPrec(node->left) >= PREC_MUL) {
            return startsWithMinus(node->left);
        }
    }
    return false;
}

static void formatExpr(const ExprNode *node, StrBuf *sb);

static void formatChild(const ExprNode *child, bool wrap, StrBuf *sb) {
    if (wrap) sbAppendChar(sb, '(');
    formatExpr(child, sb);
    if (wrap) sbAppendChar(sb, ')');
}

static void formatExpr(const ExprNode *node, StrBuf *sb) {
    if (!node || sb->oom) return;
    char buf[64];
    switch (node->type) {
        case EXPR_NUM: {
            double v = normalizeZero(node->value);
            int n = snprintf(buf, sizeof(buf), "%.10g", v);
            if (n < 0 || (size_t)n >= sizeof(buf)) {
                sb->oom = true;
                return;
            }
            sbAppendN(sb, buf, (size_t)n);
            break;
        }
        case EXPR_VAR: {
            int n = snprintf(buf, sizeof(buf), "x%d", node->var_index);
            if (n < 0 || (size_t)n >= sizeof(buf)) {
                sb->oom = true;
                return;
            }
            sbAppendN(sb, buf, (size_t)n);
            break;
        }
        case EXPR_NEG: {
            const ExprNode *u = node->left;
            bool wrap = (u->type == EXPR_ADD || u->type == EXPR_SUB || startsWithMinus(u));
            sbAppendChar(sb, '-');
            formatChild(u, wrap, sb);
            break;
        }
        case EXPR_ADD: {
            bool wrap_l = exprPrec(node->left) < PREC_ADD;
            bool wrap_r = exprPrec(node->right) < PREC_ADD || startsWithMinus(node->right);
            formatChild(node->left, wrap_l, sb);
            sbAppendChar(sb, '+');
            formatChild(node->right, wrap_r, sb);
            break;
        }
        case EXPR_SUB: {
            bool wrap_l = exprPrec(node->left) < PREC_ADD;
            bool wrap_r = exprPrec(node->right) <= PREC_ADD || startsWithMinus(node->right);
            formatChild(node->left, wrap_l, sb);
            sbAppendChar(sb, '-');
            formatChild(node->right, wrap_r, sb);
            break;
        }
        case EXPR_MUL: {
            bool wrap_l = exprPrec(node->left) < PREC_MUL;
            bool wrap_r = exprPrec(node->right) < PREC_MUL || startsWithMinus(node->right);
            formatChild(node->left, wrap_l, sb);
            sbAppendChar(sb, '*');
            formatChild(node->right, wrap_r, sb);
            break;
        }
        case EXPR_DIV: {
            bool wrap_l = exprPrec(node->left) < PREC_MUL;
            bool wrap_r = exprPrec(node->right) <= PREC_MUL || startsWithMinus(node->right);
            formatChild(node->left, wrap_l, sb);
            sbAppendChar(sb, '/');
            formatChild(node->right, wrap_r, sb);
            break;
        }
        case EXPR_POW: {
            bool wrap_l = exprPrec(node->left) <= PREC_POW;
            bool wrap_r = exprPrec(node->right) < PREC_POW;
            formatChild(node->left, wrap_l, sb);
            sbAppendChar(sb, '^');
            formatChild(node->right, wrap_r, sb);
            break;
        }
        case EXPR_SIN:
            sbAppend(sb, "sin(");
            formatExpr(node->left, sb);
            sbAppendChar(sb, ')');
            break;
        case EXPR_COS:
            sbAppend(sb, "cos(");
            formatExpr(node->left, sb);
            sbAppendChar(sb, ')');
            break;
        case EXPR_TAN:
            sbAppend(sb, "tan(");
            formatExpr(node->left, sb);
            sbAppendChar(sb, ')');
            break;
        case EXPR_EXP:
            sbAppend(sb, "exp(");
            formatExpr(node->left, sb);
            sbAppendChar(sb, ')');
            break;
        case EXPR_LN:
            sbAppend(sb, "ln(");
            formatExpr(node->left, sb);
            sbAppendChar(sb, ')');
            break;
        case EXPR_SQRT:
            sbAppend(sb, "sqrt(");
            formatExpr(node->left, sb);
            sbAppendChar(sb, ')');
            break;
        default:
            break;
    }
}

static int partialDerivativeBuf(char ***matrix, int rows, int columns, StrBuf *out) {
    if (!out) return -1;
    sbInit(out);
    if (!matrix || rows <= 0 || columns <= 0) return -1;
    if ((size_t)rows > SIZE_MAX / (size_t)columns) return -1;

    size_t total = (size_t)rows * (size_t)columns;
    if (total > SIZE_MAX / sizeof(ExprNode *)) return -1;

    for (int i = 0; i < rows; i++) {
        if (!matrix[i]) return -1;
        for (int j = 0; j < columns; j++) {
            if (!matrix[i][j]) return -1;
        }
    }

    ExprNode **asts = (ExprNode **)calloc(total, sizeof(ExprNode *));
    if (!asts) return -1;

    int max_var = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            size_t idx = (size_t)i * (size_t)columns + (size_t)j;
            asts[idx] = parseExpression(matrix[i][j]);
            if (!asts[idx]) {
                for (size_t k = 0; k < idx; k++) freeExpr(asts[k]);
                free(asts);
                return -1;
            }
            int mv = maxVarInExpr(asts[idx]);
            if (mv > max_var) max_var = mv;
        }
    }
    if (max_var < 1) max_var = 1;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            size_t idx = (size_t)i * (size_t)columns + (size_t)j;
            sbAppendChar(out, '(');
            for (int var = 1; var <= max_var; var++) {
                ExprNode *raw = diffExpr(asts[idx], var);
                ExprNode *simp = simplifyExpr(raw);
                if (!simp) {
                    for (size_t k = 0; k < total; k++) freeExpr(asts[k]);
                    free(asts);
                    sbFree(out);
                    return -1;
                }
                formatExpr(simp, out);
                freeExpr(simp);
                if (out->oom) break;
                if (var < max_var) {
                    sbAppend(out, ", ");
                }
            }
            sbAppend(out, ")\t");
            if (out->oom) {
                for (size_t k = 0; k < total; k++) freeExpr(asts[k]);
                free(asts);
                sbFree(out);
                return -1;
            }
        }
        sbAppendChar(out, '\n');
        if (out->oom) {
            for (size_t k = 0; k < total; k++) freeExpr(asts[k]);
            free(asts);
            sbFree(out);
            return -1;
        }
    }

    for (size_t k = 0; k < total; k++) freeExpr(asts[k]);
    free(asts);
    if (!out->data) {
        sbAppend(out, "");
        if (out->oom) {
            sbFree(out);
            return -1;
        }
    }
    return 0;
}

int partialDerivative(char ***matrix, int rows, int columns, char *buffer) {
    if (!buffer) return -1;
    buffer[0] = '\0';
    StrBuf out;
    if (partialDerivativeBuf(matrix, rows, columns, &out) != 0) {
        return -1;
    }
    memcpy(buffer, out.data, out.len + 1);
    sbFree(&out);
    return 0;
}

int partialDerivativeN(char ***matrix, int rows, int columns, char *buffer, size_t buf_size) {
    if (!buffer || buf_size == 0) return -1;
    buffer[0] = '\0';
    StrBuf out;
    if (partialDerivativeBuf(matrix, rows, columns, &out) != 0) {
        return -1;
    }
    if (out.len + 1 > buf_size) {
        sbFree(&out);
        return -1;
    }
    memcpy(buffer, out.data, out.len + 1);
    sbFree(&out);
    return 0;
}

