#include <iostream>
#include "Matlabc_plus.h"

int main()
{
    // 1. 原始二维数组

    float ma[3][3] = {{1.12, 2, 3},
                    {4, 5, 6},
                    {7, 8, 9}};

    float mb[3][3] = {{1.12, 2, 3},
                    {4, 5, 6},
                    {7, 8, 8}};


    // 3. 直接创建对象，构造函数内部自动填充 m
    Matlabc_plus<float> obj(&ma);
    Matlabc_plus<float>::mat a;
    // 4. 打印内部矩阵
    printf("%f\r\n\r\n",obj.m[1][1]);


    a=input_mat(&mb);
    printf("a\r\n");
    print_mat(a);
    printf("\r\n\r\n");
    printf("obj\r\n");
    obj.print_mat();
    printf("\r\n\r\n");
    obj.mul(a,obj.m);
    printf("obja\r\n");
    obj.print_mat();
    // 5. 释放内存
    delete[] obj.m.data;

    return 0;
}