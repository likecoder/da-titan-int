#include "BigInteger.h"
#include <iostream>

int main() {
    std::cout << "===========================================" << std::endl;
    std::cout << "            BigInteger 演示程序            " << std::endl;
    std::cout << "===========================================" << std::endl;
    std::cout << std::endl;

    // 1. 加法运算演示
    std::cout << "1. 加法运算演示：" << std::endl;
    BigInteger a("12345678901234567890");
    BigInteger b("98765432109876543210");
    BigInteger sum = a + b;
    std::cout << "   " << a << " + " << b << " = " << sum << std::endl;
    std::cout << std::endl;

    // 2. 减法运算演示
    std::cout << "2. 减法运算演示：" << std::endl;
    BigInteger c("98765432109876543210");
    BigInteger d("12345678901234567890");
    BigInteger diff = c - d;
    std::cout << "   " << c << " - " << d << " = " << diff << std::endl;
    std::cout << std::endl;

    // 3. 乘法运算演示
    std::cout << "3. 乘法运算演示：" << std::endl;
    BigInteger e("123456789");
    BigInteger f("987654321");
    BigInteger product = e * f;
    std::cout << "   " << e << " * " << f << " = " << product << std::endl;
    std::cout << std::endl;

    // 4. 除法运算演示
    std::cout << "4. 除法运算演示：" << std::endl;
    BigInteger g("121932631112635269");
    BigInteger h("123456789");
    BigInteger quotient = g / h;
    std::cout << "   " << g << " / " << h << " = " << quotient << std::endl;
    std::cout << std::endl;

    // 5. 取模运算演示
    std::cout << "5. 取模运算演示：" << std::endl;
    BigInteger i("123456789");
    BigInteger j("100");
    BigInteger mod = i % j;
    std::cout << "   " << i << " % " << j << " = " << mod << std::endl;
    std::cout << std::endl;

    // 6. 比较运算演示
    std::cout << "6. 比较运算演示：" << std::endl;
    BigInteger k("123456789");
    BigInteger l("987654321");
    std::cout << "   " << k << " < " << l << " ? " << (k < l ? "是" : "否") << std::endl;
    std::cout << "   " << k << " > " << l << " ? " << (k > l ? "是" : "否") << std::endl;
    std::cout << "   " << k << " == " << l << " ? " << (k == l ? "是" : "否") << std::endl;
    std::cout << std::endl;

    // 7. 模幂运算演示
    std::cout << "7. 模幂运算演示：" << std::endl;
    BigInteger m("3");
    BigInteger n("10");
    BigInteger o("1000");
    BigInteger pow_mod_result = m.pow_mod(n, o);
    std::cout << "   " << m << "^" << n << " mod " << o << " = " << pow_mod_result << std::endl;
    std::cout << std::endl;

    // 8. 最大公约数演示
    std::cout << "8. 最大公约数演示：" << std::endl;
    BigInteger p("123456789");
    BigInteger q("987654321");
    BigInteger gcd_result = BigInteger::gcd(p, q);
    std::cout << "   gcd(" << p << ", " << q << ") = " << gcd_result << std::endl;
    std::cout << std::endl;

    // 9. 超大数乘法演示（Karatsuba算法）
    std::cout << "9. 超大数乘法演示（Karatsuba算法）：" << std::endl;
    std::string large_num1 = "1234567890123456789012345678901234567890";
    std::string large_num2 = "9876543210987654321098765432109876543210";
    BigInteger r(large_num1);
    BigInteger s(large_num2);
    BigInteger large_product = r * s;
    std::cout << "   乘数1: " << large_num1 << std::endl;
    std::cout << "   乘数2: " << large_num2 << std::endl;
    std::cout << "   乘积: " << large_product << std::endl;
    std::cout << std::endl;

    std::cout << "===========================================" << std::endl;
    std::cout << "            演示程序结束                    " << std::endl;
    std::cout << "===========================================" << std::endl;

    return 0;
}