//
// Created by hanqi on 26-2-1.
//

#ifndef MATLABC_MALLOC_MATRIX_TRANSFORM_H
#define MATLABC_MALLOC_MATRIX_TRANSFORM_H
#include "Matrix.h"
#include "math.h"
mat Ttrans(float Tx,float Ty,float Tz);
mat Rx(float theta);
mat Ry(float theta);
mat Rz(float theta);

#endif //MATLABC_MALLOC_MATRIX_TRANSFORM_H
