
#include <stdio.h>
#include <math.h>
#include "matrix_op.h"

Matrix3x3 mat_create(double elems[SIZE][SIZE]) {
    Matrix3x3 A;
    for (int i=0;i<SIZE;i++)
        for (int j=0;j<SIZE;j++)
            A.m[i][j] = elems[i][j];
    return A;
}

Matrix3x3 mat_zero() {
    Matrix3x3 A = {0};
    return A;
}

Matrix3x3 mat_identity() {
    Matrix3x3 I = {0};
    for (int i=0;i<SIZE;i++) I.m[i][i] = 1.0;
    return I;
}

// --- Basic ---
Matrix3x3 mat_add(const Matrix3x3* A, const Matrix3x3* B) {
    Matrix3x3 C = {0};
    for (int i=0;i<SIZE;i++)
        for (int j=0;j<SIZE;j++)
            C.m[i][j] = A->m[i][j] + B->m[i][j];
    return C;
}

Matrix3x3 mat_sub(const Matrix3x3* A, const Matrix3x3* B) {
    Matrix3x3 C = {0};
    for (int i=0;i<SIZE;i++)
        for (int j=0;j<SIZE;j++)
            C.m[i][j] = A->m[i][j] - B->m[i][j];
    return C;
}

Matrix3x3 mat_elem_mul(const Matrix3x3* A, const Matrix3x3* B) {
    Matrix3x3 C = {0};
    for (int i=0;i<SIZE;i++)
        for (int j=0;j<SIZE;j++)
            C.m[i][j] = A->m[i][j] * B->m[i][j];
    return C;
}

// --- Linear ---
Matrix3x3 mat_mul(const Matrix3x3* A, const Matrix3x3* B) {
    Matrix3x3 C = {0};
    for (int i=0;i<SIZE;i++) {
        for (int j=0;j<SIZE;j++) {
            double sum = 0.0;
            for (int k=0;k<SIZE;k++) {
                sum += A->m[i][k] * B->m[k][j];
            }
            C.m[i][j] = sum;
        }
    }
    return C;
}

Matrix3x3 mat_transpose(const Matrix3x3* A) {
    Matrix3x3 T = {0};
    for (int i=0;i<SIZE;i++)
        for (int j=0;j<SIZE;j++)
            T.m[j][i] = A->m[i][j];
    return T;
}

// --- Advanced ---
double mat_det2x2(double a11, double a12, double a21, double a22) {
    return a11*a22 - a12*a21;
}

double mat_det(const Matrix3x3* A) {
    
    // det(A) = a11*(a22*a33 - a23*a32) - a12*(a21*a33 - a23*a31) + a13*(a21*a32 - a22*a31)
    double a11 = A->m[0][0], a12 = A->m[0][1], a13 = A->m[0][2];
    double a21 = A->m[1][0], a22 = A->m[1][1], a23 = A->m[1][2];
    double a31 = A->m[2][0], a32 = A->m[2][1], a33 = A->m[2][2];

    double term1 = a11 * (a22*a33 - a23*a32);
    double term2 = a12 * (a21*a33 - a23*a31);
    double term3 = a13 * (a21*a32 - a22*a31);

    return term1 - term2 + term3;
}

// adjoint(A) = transpose(cofactor(A))
Matrix3x3 mat_adjoint(const Matrix3x3* A) {
    Matrix3x3 C; // cofactor matrix
   
    C.m[0][0] =  mat_det2x2(A->m[1][1], A->m[1][2], A->m[2][1], A->m[2][2]);
    C.m[0][1] = -mat_det2x2(A->m[1][0], A->m[1][2], A->m[2][0], A->m[2][2]);
    C.m[0][2] =  mat_det2x2(A->m[1][0], A->m[1][1], A->m[2][0], A->m[2][1]);

    C.m[1][0] = -mat_det2x2(A->m[0][1], A->m[0][2], A->m[2][1], A->m[2][2]);
    C.m[1][1] =  mat_det2x2(A->m[0][0], A->m[0][2], A->m[2][0], A->m[2][2]);
    C.m[1][2] = -mat_det2x2(A->m[0][0], A->m[0][1], A->m[2][0], A->m[2][1]);

    C.m[2][0] =  mat_det2x2(A->m[0][1], A->m[0][2], A->m[1][1], A->m[1][2]);
    C.m[2][1] = -mat_det2x2(A->m[0][0], A->m[0][2], A->m[1][0], A->m[1][2]);
    C.m[2][2] =  mat_det2x2(A->m[0][0], A->m[0][1], A->m[1][0], A->m[1][1]);

   
    Matrix3x3 adj = mat_transpose(&C);
    return adj;
}


int mat_inverse(const Matrix3x3* A, Matrix3x3* outInv) {
    double detA = mat_det(A);
    if (fabs(detA) < 1e-12) {
        return -1; 
    }
    Matrix3x3 adj = mat_adjoint(A);
    for (int i=0;i<SIZE;i++)
        for (int j=0;j<SIZE;j++)
            outInv->m[i][j] = adj.m[i][j] / detA;
    return 0;
}


void mat_print(const Matrix3x3* A) {
    for (int i=0;i<SIZE;i++) {
        for (int j=0;j<SIZE;j++) {
            printf("%10.4f ", A->m[i][j]);
        }
        printf("\n");
    }
}

