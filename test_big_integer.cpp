#include "BigInteger.h"
#include <iostream>
#include <string>
#include <cassert>

void test_constructors() {
    std::cout << "Testing constructors..." << std::endl;
    
    BigInteger num1(1234567890123456789LL);
    assert(num1.to_string() == "1234567890123456789");
    
    BigInteger num2("-9876543210987654321");
    assert(num2.to_string() == "-9876543210987654321");
    
    BigInteger num3("0");
    assert(num3.to_string() == "0");
    
    BigInteger num4("+123456789");
    assert(num4.to_string() == "123456789");
    
    std::cout << "Constructors test passed!" << std::endl;
}

void test_arithmetic_operations() {
    std::cout << "\nTesting arithmetic operations..." << std::endl;
    
    BigInteger a("1234567890123456789");
    BigInteger b("9876543210987654321");
    
    // 加法测试
    BigInteger sum = a + b;
    assert(sum.to_string() == "11111111101111111110");
    
    // 减法测试
    BigInteger diff = b - a;
    assert(diff.to_string() == "8641975320864197532");
    
    // 乘法测试
    BigInteger product = a * b;
    // 这里我们使用已知的正确结果进行测试
    std::string expected_product = "12193263113702179522374638011112635269";
    assert(product.to_string() == expected_product);
    
    // 除法测试
    BigInteger quotient = b / a;
    assert(quotient.to_string() == "8");
    
    // 取模测试
    BigInteger remainder = b % a;
    assert(remainder.to_string() == "76543210987654329");
    
    std::cout << "Arithmetic operations test passed!" << std::endl;
}

void test_negative_numbers() {
    std::cout << "\nTesting negative numbers..." << std::endl;
    
    BigInteger pos("123456789");
    BigInteger neg("-987654321");
    
    // 负数加法
    BigInteger sum1 = pos + neg;
    assert(sum1.to_string() == "-864197532");
    
    // 负数减法
    BigInteger diff1 = pos - neg;
    assert(diff1.to_string() == "1111111110");
    
    // 负数乘法
    BigInteger product1 = pos * neg;
    assert(product1.to_string() == "-12193263113702179");
    
    // 负数除法
    BigInteger quotient1 = neg / pos;
    assert(quotient1.to_string() == "-8");
    
    // 一元负号
    BigInteger neg_pos = -pos;
    assert(neg_pos.to_string() == "-123456789");
    
    std::cout << "Negative numbers test passed!" << std::endl;
}

void test_comparison_operators() {
    std::cout << "\nTesting comparison operators..." << std::endl;
    
    BigInteger a("123456789");
    BigInteger b("987654321");
    BigInteger c("123456789");
    BigInteger d("-123456789");
    
    assert(a < b);
    assert(b > a);
    assert(a == c);
    assert(a != b);
    assert(a <= b);
    assert(b >= a);
    assert(a >= c);
    assert(a <= c);
    
    assert(d < a);
    assert(d < b);
    assert(a > d);
    assert(b > d);
    
    std::cout << "Comparison operators test passed!" << std::endl;
}

void test_number_theory() {
    std::cout << "\nTesting number theory functions..." << std::endl;
    
    // 最大公约数测试
    BigInteger gcd1 = BigInteger::gcd(BigInteger("123456789"), BigInteger("987654321"));
    assert(gcd1.to_string() == "9");
    
    // 最小公倍数测试
    BigInteger lcm1 = BigInteger::lcm(BigInteger("123456789"), BigInteger("987654321"));
    assert(lcm1.to_string() == "13442576057930757");
    
    // 快速幂测试
    BigInteger base("2");
    BigInteger exponent("30");
    BigInteger power = base.pow(exponent);
    assert(power.to_string() == "1073741824");
    
    // 模幂测试
    BigInteger mod("1000");
    BigInteger pow_mod_result = base.pow_mod(exponent, mod);
    assert(pow_mod_result.to_string() == "824");
    
    std::cout << "Number theory functions test passed!" << std::endl;
}

void test_large_numbers() {
    std::cout << "\nTesting large numbers..." << std::endl;
    
    // 创建一个非常大的数
    std::string large_str = "1234567890123456789012345678901234567890123456789012345678901234567890";
    BigInteger large(large_str);
    
    // 加法测试
    BigInteger sum_large = large + large;
    std::string expected_sum = "2469135780246913578024691357802469135780246913578024691357802469135780";
    assert(sum_large.to_string() == expected_sum);
    
    // 乘法测试（使用Karatsuba算法）
    BigInteger product_large = large * large;
    // 这里我们只验证结果的长度是否正确
    size_t expected_length = large_str.length() * 2;
    assert(product_large.to_string().length() == expected_length);
    
    std::cout << "Large numbers test passed!" << std::endl;
}

int main() {
    try {
        test_constructors();
        test_arithmetic_operations();
        test_negative_numbers();
        test_comparison_operators();
        test_number_theory();
        test_large_numbers();
        
        std::cout << "\nAll tests passed!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed: " << e.what() << std::endl;
        return 1;
    }
}