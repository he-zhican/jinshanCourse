#ifndef __MATH_DYNAMIC_LIBRARY_H_
#define __MATH_DYNAMIC_LIBRARY_H_

#ifdef MATHLIBRARY_EXPORTS
    #define MATH_API __declspec(dllexport)
#else
    #define MATH_API __declspec(dllimport)
#endif

extern  "C" MATH_API int add(int a, int b);

class MATH_API Calculator 
{
public:
    static int multiply(int a, int b); // 静态成员函数
    int subtract(int a, int b);        // 普通成员函数
};
#endif