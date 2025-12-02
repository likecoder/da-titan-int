#include "BigInteger.h"

// 静态常量定义（在头文件中已经定义）

// 辅助函数：去除前导零
void BigInteger::remove_leading_zeros() {
    while (digits.size() > 1 && digits.back() == 0) {
        digits.pop_back();
    }
    if (digits.empty()) {
        digits.push_back(0);
        is_negative_ = false;
    }
}

// 辅助函数：获取指定位置的数字
long long BigInteger::get_digit(size_t index) const {
    if (index >= digits.size()) {
        return 0;
    }
    return digits[index];
}

// 辅助函数：比较绝对值大小
bool BigInteger::abs_less_than(const BigInteger& other) const {
    if (digits.size() != other.digits.size()) {
        return digits.size() < other.digits.size();
    }
    for (int i = digits.size() - 1; i >= 0; --i) {
        if (digits[i] != other.digits[i]) {
            return digits[i] < other.digits[i];
        }
    }
    return false;
}

bool BigInteger::abs_greater_than(const BigInteger& other) const {
    return other.abs_less_than(*this);
}

bool BigInteger::abs_equal(const BigInteger& other) const {
    return digits == other.digits;
}

// 获取绝对值
BigInteger BigInteger::abs() const {
    BigInteger result = *this;
    result.is_negative_ = false;
    return result;
}

// 构造函数
BigInteger::BigInteger() : is_negative_(false) {
    digits.push_back(0);
}

BigInteger::BigInteger(long long value) : is_negative_(value < 0) {
    if (value == 0) {
        digits.push_back(0);
        is_negative_ = false;
        return;
    }
    if (is_negative_) {
        value = -value;
    }
    while (value > 0) {
        digits.push_back(value % BASE);
        value /= BASE;
    }
    remove_leading_zeros();
}

BigInteger::BigInteger(const std::string& str) : is_negative_(false) {
    if (str.empty()) {
        digits.push_back(0);
        return;
    }
    
    size_t start = 0;
    if (str[0] == '-') {
        is_negative_ = true;
        start = 1;
    } else if (str[0] == '+') {
        start = 1;
    }
    
    std::string num_str = str.substr(start);
    if (num_str.empty()) {
        digits.push_back(0);
        return;
    }
    
    // 处理前导零
    size_t first_non_zero = num_str.find_first_not_of('0');
    if (first_non_zero == std::string::npos) {
        digits.push_back(0);
        is_negative_ = false;
        return;
    }
    num_str = num_str.substr(first_non_zero);
    
    // 按BASE_DIGITS分组
    size_t len = num_str.length();
    for (size_t i = len; i > 0; i -= BASE_DIGITS) {
        size_t start_pos = i > BASE_DIGITS ? i - BASE_DIGITS : 0;
        std::string chunk = num_str.substr(start_pos, i - start_pos);
        long long value = std::stoll(chunk);
        digits.push_back(value);
    }
    
    remove_leading_zeros();
}

// 拷贝构造函数
BigInteger::BigInteger(const BigInteger& other) :
    digits(other.digits), is_negative_(other.is_negative_) {}

// 拷贝赋值运算符
BigInteger& BigInteger::operator=(const BigInteger& other) {
    if (this != &other) {
        digits = other.digits;
        is_negative_ = other.is_negative_;
    }
    return *this;
}

// 移动构造函数
BigInteger::BigInteger(BigInteger&& other) noexcept :
    digits(std::move(other.digits)), is_negative_(other.is_negative_) {
    other.digits.clear();
    other.is_negative_ = false;
}

// 移动赋值运算符
BigInteger& BigInteger::operator=(BigInteger&& other) noexcept {
    if (this != &other) {
        digits = std::move(other.digits);
        is_negative_ = other.is_negative_;
        other.digits.clear();
        other.is_negative_ = false;
    }
    return *this;
}

// 一元运算符
BigInteger BigInteger::operator-() const {
    BigInteger result = *this;
    if (!result.is_zero()) {
        result.is_negative_ = !result.is_negative_;
    }
    return result;
}

BigInteger BigInteger::operator+() const {
    return *this;
}

// 辅助函数：加法（假设this和other都是正数）
BigInteger BigInteger::add_positive(const BigInteger& other) const {
    BigInteger result;
    result.digits.clear();
    result.is_negative_ = false;
    
    long long carry = 0;
    size_t max_size = std::max(digits.size(), other.digits.size());
    
    for (size_t i = 0; i < max_size || carry; ++i) {
        long long sum = carry;
        if (i < digits.size()) sum += digits[i];
        if (i < other.digits.size()) sum += other.digits[i];
        
        result.digits.push_back(sum % BASE);
        carry = sum / BASE;
    }
    
    result.remove_leading_zeros();
    return result;
}

// 辅助函数：减法（假设this和other都是正数，且this >= other）
BigInteger BigInteger::subtract_positive(const BigInteger& other) const {
    BigInteger result;
    result.digits.clear();
    result.is_negative_ = false;
    
    long long borrow = 0;
    for (size_t i = 0; i < digits.size(); ++i) {
        long long sub = digits[i] - borrow - other.get_digit(i);
        if (sub < 0) {
            sub += BASE;
            borrow = 1;
        } else {
            borrow = 0;
        }
        result.digits.push_back(sub);
    }
    
    result.remove_leading_zeros();
    return result;
}

// 加法运算符
BigInteger BigInteger::operator+(const BigInteger& other) const {
    if (is_negative_ == other.is_negative_) {
        BigInteger result = add_positive(other);
        result.is_negative_ = is_negative_;
        return result;
    } else {
        if (abs_equal(other)) {
            return BigInteger(0);
        } else if (abs_greater_than(other)) {
            BigInteger result = subtract_positive(other);
            result.is_negative_ = is_negative_;
            return result;
        } else {
            BigInteger result = other.subtract_positive(*this);
            result.is_negative_ = other.is_negative_;
            return result;
        }
    }
}

// 减法运算符
BigInteger BigInteger::operator-(const BigInteger& other) const {
    if (is_negative_ != other.is_negative_) {
        BigInteger result = add_positive(other);
        result.is_negative_ = is_negative_;
        return result;
    } else {
        if (abs_equal(other)) {
            return BigInteger(0);
        } else if (abs_greater_than(other)) {
            BigInteger result = subtract_positive(other);
            result.is_negative_ = is_negative_;
            return result;
        } else {
            BigInteger result = other.subtract_positive(*this);
            result.is_negative_ = !is_negative_;
            return result;
        }
    }
}

// 辅助函数：乘法（假设this和other都是正数）
BigInteger BigInteger::multiply_positive(const BigInteger& other) const {
    // 对于较小的数，使用标准竖式乘法
    const int KARATSUBA_THRESHOLD = 100; // 可以根据性能调整
    if (digits.size() < KARATSUBA_THRESHOLD && other.digits.size() < KARATSUBA_THRESHOLD) {
        BigInteger result;
        result.digits.resize(digits.size() + other.digits.size(), 0);
        result.is_negative_ = false;
        
        for (size_t i = 0; i < digits.size(); ++i) {
            long long carry = 0;
            for (size_t j = 0; j < other.digits.size() || carry; ++j) {
                long long product = result.digits[i + j] + digits[i] * other.get_digit(j) + carry;
                result.digits[i + j] = product % BASE;
                carry = product / BASE;
            }
        }
        
        result.remove_leading_zeros();
        return result;
    } else {
        // 对于较大的数，使用Karatsuba算法
        return karatsuba(other);
    }
}

// Karatsuba算法实现
BigInteger BigInteger::karatsuba(const BigInteger& other) const {
    // 基本情况：使用标准乘法
    if (digits.size() <= 32 || other.digits.size() <= 32) {
        return multiply_positive(other);
    }
    
    size_t n = std::max(digits.size(), other.digits.size());
    size_t half = n / 2;
    
    // 分割数字
    BigInteger a, b, c, d;
    
    // this = a * BASE^half + b
    if (digits.size() > half) {
        a.digits = std::vector<long long>(digits.begin() + half, digits.end());
        b.digits = std::vector<long long>(digits.begin(), digits.begin() + half);
    } else {
        a = BigInteger(0);
        b = *this;
    }
    
    // other = c * BASE^half + d
    if (other.digits.size() > half) {
        c.digits = std::vector<long long>(other.digits.begin() + half, other.digits.end());
        d.digits = std::vector<long long>(other.digits.begin(), other.digits.begin() + half);
    } else {
        c = BigInteger(0);
        d = other;
    }
    
    // 计算ac, bd, (a+b)(c+d)
    BigInteger ac = a.karatsuba(c);
    BigInteger bd = b.karatsuba(d);
    BigInteger abcd = (a + b).karatsuba(c + d);
    
    // 计算中间项：(a+b)(c+d) - ac - bd
    BigInteger middle = abcd - ac - bd;
    
    // 结果 = ac * BASE^(2*half) + middle * BASE^half + bd
    BigInteger result;
    result.digits.resize(2 * n, 0);
    result.is_negative_ = false;
    
    // 计算 ac * BASE^(2*half)
    for (size_t i = 0; i < ac.digits.size(); ++i) {
        if (i + 2 * half < result.digits.size()) {
            result.digits[i + 2 * half] += ac.digits[i];
        }
    }
    
    // 计算 middle * BASE^half
    for (size_t i = 0; i < middle.digits.size(); ++i) {
        if (i + half < result.digits.size()) {
            result.digits[i + half] += middle.digits[i];
        }
    }
    
    // 计算 bd
    for (size_t i = 0; i < bd.digits.size(); ++i) {
        if (i < result.digits.size()) {
            result.digits[i] += bd.digits[i];
        }
    }
    
    // 处理进位
    long long carry = 0;
    for (size_t i = 0; i < result.digits.size(); ++i) {
        long long total = result.digits[i] + carry;
        result.digits[i] = total % BASE;
        carry = total / BASE;
    }
    
    if (carry > 0) {
        result.digits.push_back(carry);
    }
    
    result.remove_leading_zeros();
    return result;
}

// 乘法运算符
BigInteger BigInteger::operator*(const BigInteger& other) const {
    BigInteger result = multiply_positive(other);
    result.is_negative_ = is_negative_ != other.is_negative_;
    if (result.is_zero()) {
        result.is_negative_ = false;
    }
    return result;
}

// 辅助函数：除法（假设this和other都是正数）
void BigInteger::divide_positive(const BigInteger& other, BigInteger& quotient, BigInteger& remainder) const {
    if (other.is_zero()) {
        throw std::runtime_error("Division by zero");
    }
    
    if (abs_less_than(other)) {
        quotient = BigInteger(0);
        remainder = *this;
        return;
    }
    
    // 二分法试商
    BigInteger low(0), high = *this;
    while (low <= high) {
        BigInteger mid = (low + high) / 2;
        BigInteger product = mid * other;
        
        if (product <= *this) {
            quotient = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    
    remainder = *this - quotient * other;
}

// 除法运算符
BigInteger BigInteger::operator/(const BigInteger& other) const {
    if (other.is_zero()) {
        throw std::runtime_error("Division by zero");
    }
    
    BigInteger quotient, remainder;
    divide_positive(other.abs(), quotient, remainder);
    
    quotient.is_negative_ = is_negative_ != other.is_negative_;
    if (quotient.is_zero()) {
        quotient.is_negative_ = false;
    }
    
    return quotient;
}

// 取模运算符
BigInteger BigInteger::operator%(const BigInteger& other) const {
    if (other.is_zero()) {
        throw std::runtime_error("Modulo by zero");
    }
    
    BigInteger quotient, remainder;
    divide_positive(other.abs(), quotient, remainder);
    
    // 余数的符号与被除数相同
    remainder.is_negative_ = is_negative_;
    if (remainder.is_zero()) {
        remainder.is_negative_ = false;
    }
    
    return remainder;
}

// 复合赋值运算符
BigInteger& BigInteger::operator+=(const BigInteger& other) {
    *this = *this + other;
    return *this;
}

BigInteger& BigInteger::operator-=(const BigInteger& other) {
    *this = *this - other;
    return *this;
}

BigInteger& BigInteger::operator*=(const BigInteger& other) {
    *this = *this * other;
    return *this;
}

BigInteger& BigInteger::operator/=(const BigInteger& other) {
    *this = *this / other;
    return *this;
}

BigInteger& BigInteger::operator%=(const BigInteger& other) {
    *this = *this % other;
    return *this;
}

// 关系运算符
bool BigInteger::operator==(const BigInteger& other) const {
    return is_negative_ == other.is_negative_ && digits == other.digits;
}

bool BigInteger::operator!=(const BigInteger& other) const {
    return !(*this == other);
}

bool BigInteger::operator<(const BigInteger& other) const {
    if (is_negative_ != other.is_negative_) {
        return is_negative_;
    }
    
    if (is_negative_) {
        // 两个都是负数，绝对值大的反而小
        return abs_greater_than(other);
    } else {
        // 两个都是正数，绝对值小的小
        return abs_less_than(other);
    }
}

bool BigInteger::operator>(const BigInteger& other) const {
    return other < *this;
}

bool BigInteger::operator<=(const BigInteger& other) const {
    return !(*this > other);
}

bool BigInteger::operator>=(const BigInteger& other) const {
    return !(*this < other);
}

// 自增自减运算符
BigInteger& BigInteger::operator++() {
    *this += BigInteger(1);
    return *this;
}

BigInteger BigInteger::operator++(int) {
    BigInteger temp = *this;
    ++*this;
    return temp;
}

BigInteger& BigInteger::operator--() {
    *this -= BigInteger(1);
    return *this;
}

BigInteger BigInteger::operator--(int) {
    BigInteger temp = *this;
    --*this;
    return temp;
}

// 转换为字符串
std::string BigInteger::to_string() const {
    if (is_zero()) {
        return "0";
    }
    
    std::string result;
    if (is_negative_) {
        result += '-';
    }
    
    // 从高位到低位处理
    result += std::to_string(digits.back());
    for (int i = digits.size() - 2; i >= 0; --i) {
        // 补前导零
        std::string chunk = std::to_string(digits[i]);
        if (chunk.length() < BASE_DIGITS) {
            result += std::string(BASE_DIGITS - chunk.length(), '0');
        }
        result += chunk;
    }
    
    return result;
}

// 输入输出
std::ostream& operator<<(std::ostream& os, const BigInteger& num) {
    os << num.to_string();
    return os;
}

std::istream& operator>>(std::istream& is, BigInteger& num) {
    std::string str;
    is >> str;
    num = BigInteger(str);
    return is;
}

// 辅助函数：快速幂（内部实现）
BigInteger BigInteger::pow_mod(const BigInteger& exponent, const BigInteger& mod) const {
    if (mod.is_zero()) {
        throw std::runtime_error("Modulo by zero in pow_mod");
    }
    
    BigInteger result(1);
    BigInteger base = *this % mod;
    BigInteger exp = exponent;
    
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp /= 2;
    }
    
    return result;
}

// 快速幂
BigInteger BigInteger::pow(const BigInteger& exponent) const {
    if (exponent.is_negative()) {
        throw std::runtime_error("Exponent cannot be negative");
    }
    
    if (exponent.is_zero()) {
        return BigInteger(1);
    }
    
    BigInteger result(1);
    BigInteger base = *this;
    BigInteger exp = exponent;
    
    while (exp > 0) {
        if (exp % 2 == 1) {
            result *= base;
        }
        base *= base;
        exp /= 2;
    }
    
    return result;
}

// 最大公约数
BigInteger BigInteger::gcd(const BigInteger& a, const BigInteger& b) {
    BigInteger x = a.abs();
    BigInteger y = b.abs();
    
    while (!y.is_zero()) {
        BigInteger temp = y;
        y = x % y;
        x = temp;
    }
    
    return x;
}

// 最小公倍数
BigInteger BigInteger::lcm(const BigInteger& a, const BigInteger& b) {
    if (a.is_zero() || b.is_zero()) {
        return BigInteger(0);
    }
    
    BigInteger g = gcd(a, b);
    return (a.abs() / g) * b.abs();
}