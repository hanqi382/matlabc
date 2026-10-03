//
// Created by hanqi on 2026/9/10.
//

#ifndef MATLABC___MATLABC_PLUS_H
#define MATLABC___MATLABC_PLUS_H

#include <iostream>
#include <cstdio>

// ========== 行代理：mat[i] 返回它，然后 row_proxy[j] 返回元素 ==========
template<typename T>
struct row_proxy
{
    T* row_ptr;  // 这一行的起始地址
    int cols;    // 总列数

    T& operator[](int j)       { return row_ptr[j]; }
    T  operator[](int j) const { return row_ptr[j]; }
};

// ========== 独立矩阵结构体（类外，不依赖 Matlabc_plus）==========
template<typename T>
struct mat
{
    int rows;
    int cols;
    T* data;

    mat() : rows(0), cols(0), data(nullptr) {}
    mat(int r, int c) : rows(r), cols(c), data(new T[r * c]()) {}

    //double determinant;
    // mat[i] → 返回第 i 行的代理
    row_proxy<T> operator[](int i)
    {
        return row_proxy<T>{data + i * cols, cols};
    }
};

template<typename T>
struct list
{
    int Len;
    T* data;

    list() : Len(0), data(nullptr) {}
    list(int x) : Len(x), data(new T[x]()) {}

    // 下标访问：让 list 像数组一样用 list[i]
    T& operator[](int i)       { return data[i]; }
    T  operator[](int i) const { return data[i]; }

    // 与另一个 list 做内积（对应 C 版 sumlist 采集行/列后的点积）
    T dot(const list &other) const
    {
        T sum = 0;
        int n = (Len < other.Len) ? Len : other.Len;
        for (int i = 0; i < n; i++)
            sum += data[i] * other.data[i];
        return sum;
    }
};

// ========== 全局工具函数声明（实现写在 .cpp 里）==========

// 全局版 input_mat：从指针指针载入（对应 C 版 mat_input）
template<typename T>
mat<T> input_mat(T **data, int rows, int cols);

// 全局版 input_mat：从二维数组指针载入（自动推导行列，更方便）
template<typename T, int R, int C>
mat<T> input_mat(T (*data)[R][C]);

template<typename T>
void print_mat(const mat<T> &m);

// 行采集：从 mat 里取第 row 行，返回 list（对应 C 版 mat_daql）
template<typename T>
list<T> mat_daql(const mat<T> &m, int row);

// 列采集：从 mat 里取第 col 列，返回 list（对应 C 版 mat_daqh）
template<typename T>
list<T> mat_daqh(const mat<T> &m, int col);

// 全局版矩阵乘法：C = A × B，返回新分配的 mat（用 list 采集行/列再内积）
template<typename T>
mat<T> mul(const mat<T> &a, const mat<T> &b);



// ========== Matlabc_plus 类（封装层）==========
template<typename T>
class Matlabc_plus
{
    public:
        typedef mat<T> mat;  // 类内保留别名
        mat m;
        //构造函数
        Matlabc_plus()  // 无参构造函数
        {
            m.rows = 0;
            m.cols = 0;
            m.data = nullptr;
        }

        Matlabc_plus(int rows, int cols)  // 带参构造函数
        {
            m.rows = rows;
            m.cols = cols;
            m.data = new T[rows * cols];  // 动态分配内存
        }

        Matlabc_plus(mat m)  // 复制构造函数
        {
            this->m = m;
        }

        Matlabc_plus(T **data, int rows, int cols)
        {
            m.rows = rows;
            m.cols = cols;
            m.data = new T[rows * cols];

            for(int i = 0; i < rows; i++)
            {
                for(int j = 0; j < cols; j++)
                {
                    m.data[i * cols + j] = data[i][j];
                }
            }
        }

        template<int R, int C>
        Matlabc_plus(T (*data)[R][C])
        {
            m.rows = R;
            m.cols = C;
            m.data = new T[R * C];

            for(int i = 0; i < R; i++)
            {
                for(int j = 0; j < C; j++)
                {
                    m.data[i * C + j] = (*data)[i][j];
                }
            }
        }

        //函数
        mat input_mat(T **m,int rows,int cols);
        void print_mat() { ::print_mat(m); }  // 成员版转调全局版
        // 成员版乘法：obj.m = mul(a, b)，自动释放旧 m 的内存
        void mul(const mat &a, const mat &b);
    private:
};


#endif //MATLABC___MATLABC_PLUS_H