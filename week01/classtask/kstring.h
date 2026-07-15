#ifndef _KSTRING_H
#define _KSTRING_H

#include <iostream>
#include <cstring>

class KString {
public:
    // 默认构造函数
    KString();

    // 从C字符串构造
    KString(const char* str);

    // 拷贝构造函数
    KString(const KString& other);

    // 析构函数
    ~KString();

    // 拷贝赋值运算符
    KString& operator=(const KString& other);

    // 获取字符串长度
    size_t size() const;

    // 获取C风格字符串
    const char* c_str() const;

    // 重载运算符+
    KString operator+(const char* str) const;

    // 重载运算符==
    bool operator==(const char* str) const;

    // 重载运算符[]
    char& operator[](size_t index);

    // 重载运算符<<
    friend std::ostream& operator<<(std::ostream& os, const KString& kstr);

private:
    char* m_data;  // 存储字符串数据
    size_t m_length;  // 字符串长度
};

#endif // _KSTRING_H
