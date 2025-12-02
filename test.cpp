#include "BigInteger.h"
#include <iostream>
#include <cassert>

void test_constructor() {
    BigInteger num1(1234567890123456789LL);
    BigInteger num2("-98765432109876543210987654321");
    BigInteger num3(0);
    
    std::cout << "测试构造函数:" << std::endl;
    std::cout << "num1: " << num1 << std::endl;
    std::cout << "num2: " << num2 << std::endl;
    std::cout << "num3: " << num3 << std::endl;
    std::cout << std::endl;
}

void test_arithmetic() {
    BigInteger a("123456789012345678901234567890");
    BigInteger b("98765432109876543210987654321");
    
    std::cout << "测试算术运算:" << std::endl;
    std::cout << "a = " << a << std::endl;
    std::cout << "b = " << b << std::endl;
    std::cout << "a + b = " << a + b << std::endl;
    std::cout << "a - b = " << a - b << std::endl;
    std::cout << "a * b = " << a * b << std::endl;
    
    BigInteger c = a / b;
    BigInteger d = a % b;
    std::cout << "a / b = " << c << std::endl;
    std::cout << "a % b = " << d << std::endl;
    std::cout << "验证: b * c + d = " << b * c + d << std::endl;
    
    // 添加更直观的除法测试
    BigInteger e("1000000000000000000000");
    BigInteger f("3");
    std::cout << "\n额外测试: 1000000000000000000000 / 3 = " << e / f << std::endl;
    std::cout << "1000000000000000000000 % 3 = " << e % f << std::endl;
    std::cout << std::endl;
}

void test_comparison() {
    BigInteger a("123456789");
    BigInteger b("987654321");
    BigInteger c("123456789");
    
    std::cout << "测试比较运算符:" << std::endl;
    std::cout << "a < b: " << (a < b) << std::endl;
    std::cout << "a > b: " << (a > b) << std::endl;
    std::cout << "a == c: " << (a == c) << std::endl;
    std::cout << "a != b: " << (a != b) << std::endl;
    std::cout << "a >= c: " << (a >= c) << std::endl;
    std::cout << "b <= a: " << (b <= a) << std::endl;
    std::cout << std::endl;
}

void test_number_theory() {
    BigInteger a("123456789");
    BigInteger b("987654321");
    BigInteger g = BigInteger::gcd(a, b);
    
    std::cout << "测试数论函数:" << std::endl;
    std::cout << "gcd(123456789, 987654321) = " << g << std::endl;
    
    BigInteger base("2");
    BigInteger exponent("100");
    BigInteger mod("1000000007");
    BigInteger pow_result = base.pow_mod(exponent, mod);
    std::cout << "2^100 mod 1000000007 = " << pow_result << std::endl;
    std::cout << std::endl;
}

void test_karatsuba() {
    BigInteger a("1234567890123456789012345678901234567890");
    BigInteger b("987654321098765432109876543210987654321");
    
    std::cout << "测试Karatsuba乘法:" << std::endl;
    std::cout << "a * b = " << a * b << std::endl;
    std::cout << std::endl;
}

void test_negative_numbers() {
    BigInteger a("-123456789");
    BigInteger b("987654321");
    BigInteger c("-987654321");
    
    std::cout << "测试负数运算:" << std::endl;
    std::cout << "a + b = " << a + b << std::endl;
    std::cout << "a + c = " << a + c << std::endl;
    std::cout << "a * b = " << a * b << std::endl;
    std::cout << "a * c = " << a * c << std::endl;
    std::cout << "-a = " << -a << std::endl;
    std::cout << std::endl;
}

int main() {
    std::cout << "=== C++ 大数运算库测试 ===" << std::endl << std::endl;
    
    test_constructor();
    test_arithmetic();
    test_comparison();
    test_negative_numbers();
    test_number_theory();
    test_karatsuba();
    
    std::cout << "=== 所有测试完成 ===" << std::endl;
    return 0;
}
