//
// Created by hanqi on 2025/1/15.
//

#include "Matrix.h"
#include "stdio.h"
#include <stdlib.h>

//cs

void mat_init(mat *m, int x, int y) {
    if (m == NULL || x <= 0 || y <= 0) {
        // Handle invalid input
        return;
    }

    m->x = x;
    m->y = y;

    m->mat = (float **)malloc(y * sizeof(float *));
    if (m->mat == NULL) {
        // Handle memory allocation failure
        return;
    }

    for (int i = 0; i < y; i++) {
        m->mat[i] = (float *)malloc(x * sizeof(float));
        if (m->mat[i] == NULL) {
            // Handle memory allocation failure for each row
            for (int j = 0; j < i; j++) {
                free(m->mat[j]);
            }
            free(m->mat);
            return;
        }
    }
}



list sublist(list list_a,list list_b){
    int i;
    list list_out;
    if (list_a.x<list_b.x){
        i=list_a.x;
    }else{
        i=list_b.x;
    }
    list_out.x=i;
    for(int ii=0;ii<i;ii++){
        list_out.list[ii]=list_a.list[ii]-list_b.list[ii];
    }

    return list_out;
}

list lsit_lod(float lsit[],int len){
    //printf("%f",lsit[1]);
    list out;
    out.x=len;
    for(int i=0;i<len;i++){
        out.list[i]=lsit[i];
    }
    return  out;
}


determinant mat_determinant(mat matx){
    list numl;
    determinant outdeter;
    float out;
    list Line[matx.y];
    mat out_mat;
    numl.x=matx.x;
    out_mat.x=matx.x;
    out_mat.y=matx.y;
    mat_init(&out_mat,matx.x,matx.y);
    float num0=0;//存储变1的倍（初等变换）
    float num1=0;//与被除行的除数变量
    for(int yi=0;yi<matx.x;yi++){
        Line[yi]=mat_daql(matx,yi);
    }
    for(int yi=0;yi<matx.x;yi++) {
        num0 = Line[yi].list[yi];
        for (int i = yi; i < Line[yi].x; i++) {
            Line[yi].list[i] = Line[yi].list[i] / num0;
        }
        for (int i=yi;i<matx.y-1;i++){
            num1=Line[i+1].list[yi]/Line[yi].list[yi];
            //下面准备高斯消元2025/1/24
            for(int ii=0;ii<Line[yi].x;ii++){
                Line[yi].list[ii]=Line[yi].list[ii]*num1;
            }
            Line[i+1] = sublist(Line[i+1],Line[yi]);
            for(int ii=0;ii<Line[yi].x;ii++){
                Line[yi].list[ii]=Line[yi].list[ii]/num1;
            }
        }
        for (int i = yi; i < Line[yi].x; i++) {
            Line[yi].list[i] = Line[yi].list[i] * num0;
        }
    }//结束下面进行组合成矩阵
    for(int y=0;y<matx.y;y++){
        for(int x=0;x<matx.x;x++){
            out_mat.mat[y][x]=Line[y].list[x];
        }
    }
    //mat_print(out_mat);
    for(int i=0;i<matx.x;i++){
        numl.list[i]=out_mat.mat[i][i];
    }
    out=mullist(numl);
    outdeter.determinant=out;
    outdeter.mat=out_mat;
    return outdeter;
}


mat list_mal(list listx,int x,int y){
    mat outmat;
    mat_init(&outmat,x,y);
    int ix=0;
    int iy=0;
    for(int i=0;i<listx.x;i++){
        outmat.mat[iy][ix]=listx.list[i];
        if(ix<x){
            ix++;
        }else{
            ix=0;
            iy++;
            i--;
        }
    }
    return outmat;
}


float mullist(list listx){
    float num=1;
    for(int i=0;i<listx.x;i++){
        num=listx.list[i]*num;
    }
    return num;
}

float sumlist(list listx){
    float num=0;
    for(int i=0;i<listx.x;i++){
        num=listx.list[i]+num;
    }
    return num;
}

void mat_print(mat mat_p){ //输出矩阵

    for(int yi=0;yi<mat_p.y;yi++){
        for(int xi=0;xi<mat_p.x;xi++){
            printf("%f ",mat_p.mat[yi][xi]);
        }
        printf("\n");
    }

}

list mat_daql(mat mat, int x){ //行采集
    //float mat_lout[mat.x];
    list mat_lout;
    int i=0;
    for(int xi=0;xi<mat.x;xi++){
        mat_lout.list[xi]=mat.mat[x][xi];
        i++;
    }
    mat_lout.x=i;
    return mat_lout;
}

list mat_daqh(mat mat,int x){ //列采集
    list mat_lout;
    int i=0;
    for(int yi=0;yi<mat.y;yi++){
        mat_lout.list[yi]=mat.mat[yi][x];
        i++;
    }
    mat_lout.x=i;
    return mat_lout;
}

mat mat_mul(mat mat_a,mat mat_b){
    mat mat_out;//输出矩阵

    mat_init(&mat_out,mat_b.x,mat_a.y);
    list sumlistnum;
    sumlistnum.x=mat_a.x;
    list mat_al;//A矩阵的行列表
    list mat_bl;//B矩阵的列列表
    for(int yi=0;yi<mat_a.y;yi++){
        for(int xi=0;xi<mat_b.x;xi++){
            mat_al= mat_daql(mat_a,yi);
            mat_bl= mat_daqh(mat_b,xi);
            for(int c=0;c<mat_al.x;c++){
                sumlistnum.list[c]=mat_al.list[c]*mat_bl.list[c];
            }
            mat_out.mat[yi][xi]=sumlist(sumlistnum);
        }
    }
    return mat_out;
}

mat mat_input(float **num, int x, int y) {
    mat out_mat;

    // 添加参数检查
    if (!num || x <= 0 || y <= 0) {
        // 处理错误情况
        return out_mat;
    }

    mat_init(&out_mat, x, y);

    for(int yi = 0; yi < y; yi++) {
        for(int xi = 0; xi < x; xi++) {
            // 添加边界检查
            if (num[yi] && xi < x) {
                out_mat.mat[yi][xi] = num[yi][xi];
            }
        }
    }

    return out_mat;
}


mat mat_inverse(mat matx) {
    // 首先检查矩阵是否为方阵
    if (matx.x != matx.y) {
        printf("Error: Matrix must be square for inversion\n");
        return matx;
    }

    // 计算行列式
    determinant det = mat_determinant(matx);
    if (det.determinant == 0) {
        printf("Error: Matrix is singular (determinant = 0)\n");
        return matx;
    }

    // 创建增广矩阵 [A|I]
    mat augmented;
    mat_init(&augmented, matx.x * 2, matx.y);

    // 复制原矩阵到左边
    for (int i = 0; i < matx.y; i++) {
        for (int j = 0; j < matx.x; j++) {
            augmented.mat[i][j] = matx.mat[i][j];
        }
        // 添加单位矩阵到右边
        for (int j = 0; j < matx.x; j++) {
            augmented.mat[i][j + matx.x] = (i == j) ? 1.0f : 0.0f;
        }
    }

    // 高斯-约旦消元
    for (int i = 0; i < matx.y; i++) {
        // 将主元归一化
        float pivot = augmented.mat[i][i];
        for (int j = 0; j < matx.x * 2; j++) {
            augmented.mat[i][j] /= pivot;
        }

        // 消去其他行的当前列
        for (int k = 0; k < matx.y; k++) {
            if (k != i) {
                float factor = augmented.mat[k][i];
                for (int j = 0; j < matx.x * 2; j++) {
                    augmented.mat[k][j] -= factor * augmented.mat[i][j];
                }
            }
        }
    }

    // 提取逆矩阵（增广矩阵的右半部分）
    mat inverse;
    mat_init(&inverse, matx.x, matx.y);
    for (int i = 0; i < matx.y; i++) {
        for (int j = 0; j < matx.x; j++) {
            inverse.mat[i][j] = augmented.mat[i][j + matx.x];
        }
    }

    // 释放增广矩阵内存

    return inverse;
}


float mat_sumsqr(mat mat_in) {
    float sum = 0.0f;
    for (int i = 0; i < mat_in.y; i++) {
        for (int j = 0; j < mat_in.x; j++) {
            sum += mat_in.mat[i][j] * mat_in.mat[i][j];
        }
    }
    return sum;
}
