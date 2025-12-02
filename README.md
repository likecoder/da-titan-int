# 高性能大数运算库 (BigInteger Library)

一个用C++编写的高性能大数运算库，支持处理具有成千上万位数字的超大整数。

## 特性

1. **高效存储结构**：采用十亿进制（每个整数元素存储9位十进制数字）的压位策略，优化内存利用率和计算速度
2. **面向对象设计**：通过类封装大数的存储和操作
3. **运算符重载**：提供符合数学直觉的调用接口
4. **多种构造方式**：支持从普通长整型数值和字符串初始化大数对象
5. **完整的算术运算**：支持加法、减法、乘法、除法和取模运算
6. **高性能乘法**：对于较小规模的数使用标准竖式乘法，对于达到一定位数的超大整数自动切换至Karatsuba算法
7. **关系比较**：支持全套关系比较运算符
8. **数论工具**：内置快速幂算法和欧几里得算法，支持模幂运算和最大公约数计算

## 核心技术

### 压位存储技术

库采用十亿进制存储，每个`long long`元素存储9位十进制数字。这种策略相比一位存一个数字的方式，具有以下优势：

- 内存利用率提高9倍
- 减少数组元素数量，提高缓存命中率
- 减少循环次数，提高计算速度

### Karatsuba算法

对于大规模数值的乘法运算，库自动切换至Karatsuba算法。该算法通过分治策略将时间复杂度从O(n²)降低到O(n^log2(3)) ≈ O(n^1.585)，显著提升大规模数值乘法的执行效率。

## 使用方法

### 基本用法

```cpp
#include "BigInteger.h"
#include <iostream>

int main() {
    // 从长整型创建
    BigInteger num1(123456789);
    
    // 从字符串创建
    BigInteger num2("9876543210987654321");
    
    // 算术运算
    BigInteger sum = num1 + num2;
    BigInteger product = num1 * num2;
    BigInteger quotient = num2 / num1;
    BigInteger remainder = num2 % num1;
    
    // 输出结果
    std::cout << "Sum: " << sum << std::endl;
    std::cout << "Product: " << product << std::endl;
    std::cout << "Quotient: " << quotient << std::endl;
    std::cout << "Remainder: " << remainder << std::endl;
    
    // 关系比较
    if (num1 < num2) {
        std::cout << "num1 is less than num2" << std::endl;
    }
    
    // 数论运算
    BigInteger gcd = BigInteger::gcd(num1, num2);
    BigInteger pow_result = num1.pow(num2);
    BigInteger pow_mod_result = num1.pow_mod(num2, BigInteger(1000));
    
    return 0;
}
```

### 构造函数

```cpp
// 默认构造函数（初始化为0）
BigInteger();

// 从长整型构造
BigInteger(long long value);

// 从字符串构造
BigInteger(const std::string& str);
```

### 算术运算符

- `+`：加法
- `-`：减法
- `*`：乘法
- `/`：除法
- `%`：取模
- `+=`、`-=`、`*=`、`/=`、`%=`：复合赋值运算符

### 关系运算符

- `==`：等于
- `!=`：不等于
- `<`：小于
- `>`：大于
- `<=`：小于等于
- `>=`：大于等于

### 一元运算符

- `+`：正号
- `-`：负号

### 自增自减运算符

- `++`：自增
- `--`：自减

### 数论工具函数

```cpp
// 计算最大公约数
static BigInteger gcd(const BigInteger& a, const BigInteger& b);

// 计算最小公倍数
static BigInteger lcm(const BigInteger& a, const BigInteger& b);

// 快速幂运算
BigInteger pow(const BigInteger& exponent) const;

// 模幂运算
BigInteger pow_mod(const BigInteger& exponent, const BigInteger& mod) const;
```

## 构建和测试

### 使用CMake构建

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### 运行测试

```bash
./test_big_integer
```

### 安装库

```bash
cmake --install .
```

## 性能特性

1. **内存优化**：采用十亿进制存储，相比传统的十进制存储节省约90%的内存
2. **计算优化**：
   - 加法和减法：O(n)时间复杂度
   - 乘法：对于小数使用O(n²)的竖式乘法，对于大数使用O(n^1.585)的Karatsuba算法
   - 除法：使用二分试商法，O(n²)时间复杂度
3. **缓存友好**：连续的内存访问模式提高缓存命中率

## 应用场景

1. **密码学**：RSA加密算法中的大素数运算
2. **数学计算**：高精度数学计算和科学计算
3. **金融计算**：需要高精度的金融计算
4. **数据处理**：处理非常大的数值数据
5. **算法竞赛**：解决需要处理超大整数的算法问题

## 示例

### 大数乘法

```cpp
BigInteger a("123456789012345678901234567890");
BigInteger b("987654321098765432109876543210");
BigInteger product = a * b;
std::cout << "Product: " << product << std::endl;
```

### 模幂运算（RSA加密核心）

```cpp
BigInteger base("123456789");
BigInteger exponent("987654321");
BigInteger mod("1000000007");
BigInteger result = base.pow_mod(exponent, mod);
std::cout << "Result: " << result << std::endl;
```

### 最大公约数计算

```cpp
BigInteger a("1234567890123456789");
BigInteger b("9876543210987654321");
BigInteger gcd_result = BigInteger::gcd(a, b);
std::cout << "GCD: " << gcd_result << std::endl;
```

## 许可证

MIT License

## 贡献

欢迎提交Issue和Pull Request来改进这个库。