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
    float *Rx_ptrs={Rx[0],Rx[1],Rx[2]};
    //mat_init(&Rx,3,3);

    return mat_input(Rx_ptrs,3,3);
}

mat Ry(float theta)
{
    float Rx[3][3]={
            {cos(theta),0,sin(theta)},
            {0, 1,0},
            {-sin(theta),0,cos(theta)}
    };
    float *Ry_ptrs={Rx[0],Rx[1],Rx[2]};
    //mat_init(&Rx,3,3);

    return mat_input(Ry_ptrs,3,3);
}

mat Rz(float theta)
{
    float Rx[3][3]={
            {cos(theta),-sin(theta),0},
            {sin(theta), cos(theta),0},
            {0,0,1}
    };
    float *Rz_ptrs={Rx[0],Rx[1],Rx[2]};
    //mat_init(&Rx,3,3);

    return mat_input(Rz_ptrs,3,3);
}

mat Ttrans(float X,float Y,float Z)
{

}

