#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdint>
#include <cmath>

class BigInteger {
private:
    // 十亿进制存储，每个元素存储0~999,999,999的九位十进制数
    std::vector<uint32_t> digits;
    // 符号位：true表示负数，false表示正数或零
    bool is_negative;

    // 移除前导零
    void trim_leading_zeros();
    // 绝对值比较：this < other 返回true
    bool abs_less_than(const BigInteger& other) const;
    // 绝对值相等
    bool abs_equal(const BigInteger& other) const;
    // 绝对值加法
    BigInteger abs_add(const BigInteger& other) const;
    // 绝对值减法：this >= other
    BigInteger abs_subtract(const BigInteger& other) const;
    // 竖式乘法（小规模）
    BigInteger naive_multiply(const BigInteger& other) const;
    // Karatsuba乘法
    BigInteger karatsuba_multiply(const BigInteger& other) const;
    // 二分试商：返回商和余数
    std::pair<BigInteger, BigInteger> binary_divide(const BigInteger& divisor) const;

public:
    // 构造函数
    BigInteger();
    BigInteger(long long value);
    BigInteger(const std::string& str);

    // 拷贝构造与赋值
    BigInteger(const BigInteger& other) = default;
    BigInteger& operator=(const BigInteger& other) = default;

    // 移动构造与赋值
    BigInteger(BigInteger&& other) = default;
    BigInteger& operator=(BigInteger&& other) = default;

    // 析构函数
    ~BigInteger() = default;

    // 一元运算符
    BigInteger operator+() const;
    BigInteger operator-() const;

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

    // 数论工具函数
    BigInteger pow_mod(const BigInteger& exponent, const BigInteger& mod) const;
    static BigInteger gcd(const BigInteger& a, const BigInteger& b);

    // 输出
    friend std::ostream& operator<<(std::ostream& os, const BigInteger& num);
};
