//
// Created by hanqi on 26-2-1.
//
#include "Matrix_Transform.h"

mat Rx(float theta)
{
    float Rx[3][3]={
            {1,0,0},
            {0, cos(theta),-sin(theta)},
            {0,sin(theta),cos(theta)}
    };
    float *Rx_ptrs[3]={Rx[0],Rx[1],Rx[2]};
    //mat_init(&Rx,3,3);

    return mat_input(Rx_ptrs,3,3);
}

mat Ry(float theta)
{
    float Ry[3][3]={
            {cos(theta),0,sin(theta)},
            {0, 1,0},
            {-sin(theta),0,cos(theta)}
    };
    float *Ry_ptrs[3]={Ry[0],Ry[1],Ry[2]};
    //mat_init(&Rx,3,3);

    return mat_input(Ry_ptrs,3,3);
}

mat Rz(float theta)
{
    float Rz[3][3]={
            {cos(theta),-sin(theta),0},
            {sin(theta), cos(theta),0},
            {0,0,1}
    };
    float *Rz_ptrs[3]={Rz[0],Rz[1],Rz[2]};
    //mat_init(&Rx,3,3);

    return mat_input(Rz_ptrs,3,3);
}

mat Ttrans(float Tx,float Ty,float Tz)
{
    float Ttrans[4][4]={
            {1,0,0,Tx},
            {0,1,0,Ty},
            {0,0,1,Tz},
            {0,0,0,1}
    };
    float *Ttrans_ptrs[4]={Ttrans[0],Ttrans[1],Ttrans[2],Ttrans[3]};
    return  mat_input(Ttrans_ptrs,4,4);

}

mat Uniform4_Rxyz(mat Rxyz)
{
    mat BF;
    mat_init(&BF,4,4);
    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            BF.mat[i][j]=Rxyz.mat[i][j];
        }

    }
    BF.mat[0][3]=0;
    BF.mat[1][3]=0;
    BF.mat[2][3]=0;
    BF.mat[3][3]=1;

    BF.mat[3][0]=0;
    BF.mat[3][1]=0;
    BF.mat[3][2]=0;
    return BF;
}

mat Uniform_transformation(float Tx,float Ty,float Tz,float Rx_theta,float Ty_theta,float Ry_theta)
{
    mat mat_Rx,mat_Ry,mat_Rz,mat_Ttrans,out_mat;
    mat_Rx=Uniform4_Rxyz(Rx(Rx_theta));
    mat_Ry=Uniform4_Rxyz(Ry(Ry_theta));
    mat_Rz=Uniform4_Rxyz(Rz(Ty_theta));
    mat_Ttrans=Ttrans(Tx,Ty,Tz);
    out_mat=mat_mul(mat_Rx,mat_Ry);
    out_mat=mat_mul(out_mat,mat_Rz);
    out_mat=mat_mul(out_mat,mat_Ttrans);
    return out_mat;
}