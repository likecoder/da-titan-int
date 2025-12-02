#ifndef BIGINTEGER_H
#define BIGINTEGER_H

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>
#include <stdexcept>

class BigInteger {
private:
    // 十亿进制存储，每个元素存储9位十进制数字
    std::vector<long long> digits;
    bool is_negative_;
    static const long long BASE = 1000000000LL; // 10^9
    static const int BASE_DIGITS = 9;
    
    // 辅助函数：比较绝对值大小
    bool abs_less_than(const BigInteger& other) const;
    bool abs_greater_than(const BigInteger& other) const;
    bool abs_equal(const BigInteger& other) const;
    
    // 辅助函数：加法和减法（假设this和other都是正数）
    BigInteger add_positive(const BigInteger& other) const;
    BigInteger subtract_positive(const BigInteger& other) const;
    
    // 辅助函数：乘法（假设this和other都是正数）
    BigInteger multiply_positive(const BigInteger& other) const;
    BigInteger karatsuba(const BigInteger& other) const;
    
    // 辅助函数：除法（假设this和other都是正数）
    void divide_positive(const BigInteger& other, BigInteger& quotient, BigInteger& remainder) const;
    
    // 辅助函数：去除前导零
    void remove_leading_zeros();
    
    // 辅助函数：获取指定位置的数字（处理超出范围的情况）
    long long get_digit(size_t index) const;
    
public:
    // 构造函数
    BigInteger();
    BigInteger(long long value);
    BigInteger(const std::string& str);
    
    // 拷贝构造函数和赋值运算符
    BigInteger(const BigInteger& other);
    BigInteger& operator=(const BigInteger& other);
    
    // 移动构造函数和移动赋值运算符
    BigInteger(BigInteger&& other) noexcept;
    BigInteger& operator=(BigInteger&& other) noexcept;
    
    // 析构函数
    ~BigInteger() = default;
    
    // 访问器
    bool is_negative() const { return is_negative_; }
    size_t size() const { return digits.size(); }
    bool is_zero() const { return digits.empty() || (digits.size() == 1 && digits[0] == 0); }
    
    // 获取绝对值
    BigInteger abs() const;
    
    // 一元运算符
    BigInteger operator-() const;
    BigInteger operator+() const;
    
    // 二元运算符
    BigInteger operator+(const BigInteger& other) const;
    BigInteger operator-(const BigInteger& other) const;
    BigInteger operator*(const BigInteger& other) const;
    BigInteger operator/(const BigInteger& other) const;
    BigInteger operator%(const BigInteger& other) const;
    
    // 复合赋值运算符
    BigInteger& operator+=(const BigInteger& other);
    BigInteger& operator-=(const BigInteger& other);
    BigInteger& operator*=(const BigInteger& other);
    BigInteger& operator/=(const BigInteger& other);
    BigInteger& operator%=(const BigInteger& other);
    
    // 关系运算符
    bool operator==(const BigInteger& other) const;
    bool operator!=(const BigInteger& other) const;
    bool operator<(const BigInteger& other) const;
    bool operator>(const BigInteger& other) const;
    bool operator<=(const BigInteger& other) const;
    bool operator>=(const BigInteger& other) const;
    
    // 自增自减运算符
    BigInteger& operator++();
    BigInteger operator++(int);
    BigInteger& operator--();
    BigInteger operator--(int);
    
    // 输入输出
    friend std::ostream& operator<<(std::ostream& os, const BigInteger& num);
    friend std::istream& operator>>(std::istream& is, BigInteger& num);
    
    // 转换为字符串
    std::string to_string() const;
    
    // 数论工具函数
    static BigInteger gcd(const BigInteger& a, const BigInteger& b);
    static BigInteger lcm(const BigInteger& a, const BigInteger& b);
    BigInteger pow(const BigInteger& exponent) const;
    BigInteger pow_mod(const BigInteger& exponent, const BigInteger& mod) const;
    
    // 静态方法
    static BigInteger zero() { return BigInteger(0); }
    static BigInteger one() { return BigInteger(1); }
    static BigInteger ten() { return BigInteger(10); }
};

#endif // BIGINTEGER_H