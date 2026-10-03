//
// Created by hanqi on 2026/9/10.
//

#include "Matlabc_plus.h"

// ============ 全局工具函数实现 ============

// 全局版 input_mat：T** 指针指针（对应 C 版 mat_input）
template<typename T>
mat<T> input_mat(T **data, int rows, int cols)
{
    mat<T> m;
    m.rows = rows;
    m.cols = cols;
    m.data = new T[rows * cols];
    for(int i = 0; i < rows; i++)
        for(int j = 0; j < cols; j++)
            m.data[i * cols + j] = data[i][j];
    return m;
}

// 全局版 input_mat：二维数组指针（自动推导 R/C，最方便！）
// 用法：mat<float> a = input_mat(&my3x3Array);
template<typename T, int R, int C>
mat<T> input_mat(T (*data)[R][C])
{
    mat<T> m;
    m.rows = R;
    m.cols = C;
    m.data = new T[R * C];
    for(int i = 0; i < R; i++)
        for(int j = 0; j < C; j++)
            m.data[i * C + j] = (*data)[i][j];
    return m;
}

template<typename T>
void print_mat(const mat<T> &m)
{
    for(int i = 0; i < m.rows; i++)
    {
        for(int j = 0; j < m.cols; j++)
            std::cout << m.data[i * m.cols + j] << " ";
        std::cout << std::endl;
    }
}

// ============ mat_daql / mat_daqh 实现（对应 C 版的行/列采集）============

// 行采集：从 mat 里取第 row 行，返回一个 list
template<typename T>
list<T> mat_daql(const mat<T> &m, int row)
{
    list<T> row_list(m.cols);  // 自动 new T[cols]
    for (int j = 0; j < m.cols; j++)
        row_list[j] = m.data[row * m.cols + j];
    return row_list;
}

// 列采集：从 mat 里取第 col 列，返回一个 list
template<typename T>
list<T> mat_daqh(const mat<T> &m, int col)
{
    list<T> col_list(m.rows);  // 自动 new T[rows]
    for (int i = 0; i < m.rows; i++)
        col_list[i] = m.data[i * m.cols + col];
    return col_list;
}

// ============ 全局 mul（用 list 采集行/列 + dot 内积，和 C 版 mat_mul 对齐）============
template<typename T>
mat<T> mul(const mat<T> &a, const mat<T> &b)
{
    // 维度检查：A.cols == B.rows
    if (a.cols != b.rows)
    {
        std::cerr << "[mul] Dimension mismatch: A.cols(" << a.cols
                  << ") != B.rows(" << b.rows << ")" << std::endl;
        return mat<T>();
    }
    // 结果矩阵
    mat<T> c(a.rows, b.cols);

    // 对应 C 版 mat_mul：mat_al = mat_daql(A, yi)，mat_bl = mat_daqh(B, xi)
    for (int i = 0; i < c.rows; i++)              // 结果的行
    {
        list<T> row = mat_daql(a, i);             // 采集 A 的第 i 行
        for (int j = 0; j < c.cols; j++)          // 结果的列
        {
            list<T> col = mat_daqh(b, j);         // 采集 B 的第 j 列
            // 用 list::dot() 做点积（对应 C 版 sumlist）
            c.data[i * c.cols + j] = row.dot(col);
            delete[] col.data;                    // 释放临时列 list 内存
        }
        delete[] row.data;                        // 释放临时行 list 内存
    }
    return c;
}


// input_mat（注意：原 bug m[i][j] → data[i][j]）
template<typename T>
typename Matlabc_plus<T>::mat Matlabc_plus<T>::input_mat(T **data, int rows, int cols)
{
    mat m;
    m.rows = rows;
    m.cols = cols;
    m.data = new T[rows * cols];
    for(int i = 0; i < rows; i++)
        for(int j = 0; j < cols; j++)
            m.data[i * cols + j] = data[i][j];  // 修复：原先是 m[i][j]
    return m;
}

// 成员版 mul：obj.m = mul(a, b)，必须释放旧 m 的内存防泄漏
// 加 :: 强制调全局版，防止无限递归（类里有同名成员函数）
template<typename T>
void Matlabc_plus<T>::mul(const mat &a, const mat &b)
{
    mat result = ::mul(a, b);  // 调全局版拿结果
    if (result.data == nullptr)
        return;  // 维度不匹配，全局版返回空，不覆盖自己的 m

    // 关键！释放旧 m 的内存，防止泄漏（构造函数里 new 过的）
    delete[] m.data;
    // 结构体赋值：rows/cols/data 指针一起拷过去
    m = result;
}

//determinant

// ============ 显式实例化 ============
// 类的实例化
template class Matlabc_plus<int>;
template class Matlabc_plus<float>;
template class Matlabc_plus<double>;

// 全局函数的实例化（放 .cpp 必须写！）
template void print_mat<int>(const mat<int> &);
template void print_mat<float>(const mat<float> &);
template void print_mat<double>(const mat<double> &);

template mat<int> mul<int>(const mat<int> &, const mat<int> &);
template mat<float> mul<float>(const mat<float> &, const mat<float> &);
template mat<double> mul<double>(const mat<double> &, const mat<double> &);

// mat_daql / mat_daqh 的显式实例化
template list<int> mat_daql<int>(const mat<int> &, int);
template list<float> mat_daql<float>(const mat<float> &, int);
template list<double> mat_daql<double>(const mat<double> &, int);

template list<int> mat_daqh<int>(const mat<int> &, int);
template list<float> mat_daqh<float>(const mat<float> &, int);
template list<double> mat_daqh<double>(const mat<double> &, int);

// ============ input_mat 全局版显式实例化 ============
// T** 版
template mat<int> input_mat<int>(int**, int, int);
template mat<float> input_mat<float>(float**, int, int);
template mat<double> input_mat<double>(double**, int, int);

// 二维数组指针版（每个不同的 R×C 组合都要实例化）
template mat<int> input_mat<int, 3, 3>(int (*)[3][3]);
template mat<float> input_mat<float, 3, 3>(float (*)[3][3]);
template mat<float> input_mat<float, 4, 4>(float (*)[4][4]);
template mat<double> input_mat<double, 3, 3>(double (*)[3][3]);