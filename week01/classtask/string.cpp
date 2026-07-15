#include "kstring.h"
#include<cstring>

// 默认构造函数
KString::KString() : m_data(nullptr), m_length(0)
{
    m_data = new char[1];
    m_data[0] = '\0';
}

// 从C字符串构造
KString::KString(const char* str)
{
    if (str!=nullptr) {
        m_length = std::strlen(str);
        m_data = new char[m_length + 1];
        std::memcpy(m_data, str, m_length + 1);
    }
    else {
        m_data = new char[1];
        m_data[0] = '\0';
        m_length = 0;
    }
}

// 拷贝构造函数
KString::KString(const KString& other)
{
    m_length = other.m_length;
    m_data = new char[m_length + 1];
    std::memcpy(m_data, other.m_data, other.m_length + 1);
}

// 析构函数
KString::~KString()
{
    delete[] m_data;
    m_data = nullptr;
}

// 拷贝赋值运算符
KString& KString::operator=(const KString& other)
{
    if (this == &other) {
        return *this;
    }

    delete[] m_data;
    m_length = other.m_length;
    m_data = new char[m_length + 1];
    std::memcpy(m_data, other.m_data, m_length + 1);
    return *this;
}

// 获取字符串长度
size_t KString::size() const
{
    return m_length;
}

// 获取C风格字符串
const char* KString::c_str() const
{
    return m_data;
}

// 重载运算符+
KString KString::operator+(const char* str) const
{
    KString newString;
    newString.m_length = m_length + std::strlen(str);
    newString.m_data = new char[newString.m_length + 1];
    std::memcpy(newString.m_data, m_data, m_length + 1);
    strcat_s(newString.m_data, newString.m_length + 1, str);
    return newString;
}

// 重载运算符==
bool KString::operator==(const char* str) const {
    return std::strcmp(m_data, str) == 0;
}

// 重载运算符[]
char& KString::operator[](size_t index) {
    if (index >= m_length) {
        throw std::out_of_range("Index out of range");
    }
    return m_data[index];
}

// 重载运算符<<
std::ostream& operator<<(std::ostream& os, const KString& kstr) {
    os << kstr.m_data;
    return os;
}