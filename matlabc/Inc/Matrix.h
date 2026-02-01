#ifndef MATLABC_MATRIX_H
#define MATLABC_MATRIX_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdlib.h>
#include <stdio.h>

extern int mat_num;


typedef struct mat_grop{

    float **mat;
    int x;
    int y;


}mat;

typedef struct list_grop{
    float list[36];
    //float *list;
    int x;
}list;

typedef struct determinant{
    mat mat;
    float determinant;
}determinant;

// 函数声明：计算列表中所有元素的乘积
float mullist(list listx);
float sumlist(list listx);
void mat_print(mat mat_p);
// 初始化矩阵
void mat_init(mat *m, int x, int y);
list mat_daql(mat mat, int x);list mat_daqh(mat mat,int x);
list lsit_lod(float lsit[],int len);
// 函数声明：矩阵乘法
mat mat_mul(mat mat_a,mat mat_b);
// 函数声明：list_mal
// 功能：将listx中的第x个元素赋值给y
// 参数：listx：list类型，表示要操作的链表
//       x：int类型，表示要赋值的元素的位置
//       y：int类型，表示要赋值的元素
mat list_mal(list listx,int x,int y);
// 计算矩阵的行列式
determinant mat_determinant(mat matx);
// 定义一个函数，名为array_list，参数为一个float类型的数组listx
list array_list(float listx[]);
mat mat_input(float **num, int x, int y);//二维载入
mat mat_inverse(mat matx);
float mat_sumsqr(mat mat_in);

#ifdef __cplusplus
}
#endif
#endif //MATLABC_MATRIX_H