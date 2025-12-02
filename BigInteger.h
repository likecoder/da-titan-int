#ifndef BIGINTEGER_H
#define BIGINTEGER_H

#include <vector>
#include <string>
#include <iostream>

class BigInteger {
private:
    std::vector<long long> digits; // 存储大数的每一位（9位十进制数）
    bool is_negative; // 符号位，true表示负数
    static const long long BASE = 1000000000; // 十亿进制
    static const int BASE_DIGITS = 9; // 每个元素存储的十进制位数

    // 辅助函数
    void trim_leading_zeros(); // 去除前导零
    int compare_abs(const BigInteger& other) const; // 绝对值比较

public:
    // 构造函数
    BigInteger();
    BigInteger(long long num);
    BigInteger(const std::string& str);

    // 赋值运算符
    BigInteger& operator=(const BigInteger& other);
    BigInteger& operator=(long long num);
    BigInteger& operator=(const std::string& str);

    // 一元运算符
    BigInteger operator-() const;
    bool operator!() const;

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
    bool operator<(const BigInteger& other) const;
    bool operator>(const BigInteger& other) const;
    bool operator<=(const BigInteger& other) const;
    bool operator>=(const BigInteger& other) const;
    bool operator==(const BigInteger& other) const;
    bool operator!=(const BigInteger& other) const;

    // 数论函数
    BigInteger pow_mod(const BigInteger& exponent, const BigInteger& modulus) const;
    static BigInteger gcd(const BigInteger& a, const BigInteger& b);

    // 转换函数
    std::string to_string() const;
    long long to_long_long() const;

    // 输入输出运算符重载
    friend std::istream& operator>>(std::istream& is, BigInteger& num);
    friend std::ostream& operator<<(std::ostream& os, const BigInteger& num);

    // Karatsuba乘法
    BigInteger karatsuba_multiply(const BigInteger& other) const;
};

#endif // BIGINTEGER_H