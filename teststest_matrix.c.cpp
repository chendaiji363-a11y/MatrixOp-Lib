
#ifndef MATRIX_OP_H
#define MATRIX_OP_H

#define SIZE 3


typedef struct {
    double m[SIZE][SIZE];
} Matrix3x3;


Matrix3x3 mat_create(double elems[SIZE][SIZE]);
Matrix3x3 mat_zero();
Matrix3x3 mat_identity();


Matrix3x3 mat_add(const Matrix3x3* A, const Matrix3x3* B);
Matrix3x3 mat_sub(const Matrix3x3* A, const Matrix3x3* B);
Matrix3x3 mat_elem_mul(const Matrix3x3* A, const Matrix3x3* B); // element-wise


Matrix3x3 mat_mul(const Matrix3x3* A, const Matrix3x3* B);      // matrix multiplication
Matrix3x3 mat_transpose(const Matrix3x3* A);


double    mat_det2x2(double a11, double a12, double a21, double a22);
double    mat_det(const Matrix3x3* A);
Matrix3x3 mat_adjoint(const Matrix3x3* A);


int       mat_inverse(const Matrix3x3* A, Matrix3x3* outInv);   

void      mat_print(const Matrix3x3* A);

#endif // MATRIX_OP_H

