#include "BigInteger.h"
#include <iostream>
#include <cassert>

void test_constructors() {
    std::cout << "Testing constructors..." << std::endl;

    // 默认构造函数
    BigInteger a;
    assert(a == BigInteger(0));

    // 长整型构造函数
    BigInteger b(123456789);
    assert(b.to_string() == "123456789");

    BigInteger c(-987654321);
    assert(c.to_string() == "-987654321");

    // 字符串构造函数
    BigInteger d("123456789012345678901234567890");
    assert(d.to_string() == "123456789012345678901234567890");

    BigInteger e("-987654321098765432109876543210");
    assert(e.to_string() == "-987654321098765432109876543210");

    std::cout << "Constructors test passed!" << std::endl;
}

void test_arithmetic_operators() {
    std::cout << "Testing arithmetic operators..." << std::endl;

    BigInteger a("123456789");
    BigInteger b("987654321");

    // 加法
    BigInteger sum = a + b;
    assert(sum.to_string() == "1111111110");

    // 减法
    BigInteger diff = b - a;
    assert(diff.to_string() == "864197532");

    // 乘法
    BigInteger product = a * b;
    assert(product.to_string() == "121932631112635269");

    // 除法
    BigInteger quotient = product / a;
    assert(quotient == b);

    // 取模
    BigInteger mod = product % a;
    assert(mod == BigInteger(0));

    // 负数运算
    BigInteger c("-123456789");
    BigInteger d("-987654321");

    assert(c + d == BigInteger("-1111111110"));
    assert(c - d == BigInteger("864197532"));
    assert(c * d == BigInteger("121932631112635269"));

    std::cout << "Arithmetic operators test passed!" << std::endl;
}

void test_comparison_operators() {
    std::cout << "Testing comparison operators..." << std::endl;

    BigInteger a("123456789");
    BigInteger b("987654321");
    BigInteger c("123456789");
    BigInteger d("-123456789");

    assert(a < b);
    assert(b > a);
    assert(a == c);
    assert(a != b);
    assert(d < a);
    assert(a >= c);
    assert(b >= a);

    std::cout << "Comparison operators test passed!" << std::endl;
}

void test_number_theory_functions() {
    std::cout << "Testing number theory functions..." << std::endl;

    // 测试最大公约数
    BigInteger a("123456789");
    BigInteger b("987654321");
    BigInteger g = BigInteger::gcd(a, b);
    assert(g.to_string() == "9");

    // 测试模幂运算
    BigInteger base("3");
    BigInteger exponent("10");
    BigInteger modulus("1000");
    BigInteger pow_result = base.pow_mod(exponent, modulus);
    assert(pow_result.to_string() == "49"); // 3^10 mod 1000 = 49

    // 测试大指数模幂
    BigInteger large_base("123456789");
    BigInteger large_exponent("987654321");
    BigInteger large_modulus("1000000007");
    BigInteger large_pow_result = large_base.pow_mod(large_exponent, large_modulus);
    // 这个结果可以通过其他方式验证，这里只是测试函数是否能运行
    assert(large_pow_result > BigInteger(0));

    std::cout << "Number theory functions test passed!" << std::endl;
}

void test_large_numbers() {
    std::cout << "Testing large numbers..." << std::endl;

    // 测试非常大的数字乘法
    std::string large_num1 = "1234567890123456789012345678901234567890";
    std::string large_num2 = "9876543210987654321098765432109876543210";
    BigInteger a(large_num1);
    BigInteger b(large_num2);
    BigInteger product = a * b;

    // 验证乘法结果的长度是否正确
    assert(product.to_string().size() == large_num1.size() + large_num2.size());

    // 测试Karatsuba乘法是否工作
    assert(product == a.karatsuba_multiply(b));

    std::cout << "Large numbers test passed!" << std::endl;
}

int main() {
    try {
        test_constructors();
        test_arithmetic_operators();
        test_comparison_operators();
        test_number_theory_functions();
        test_large_numbers();

        std::cout << "\nAll tests passed! The BigInteger library is working correctly." << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "\nTest failed: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}