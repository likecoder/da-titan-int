#include "BigInteger.h"
#include <algorithm>
#include <stdexcept>
#include <sstream>

// 构造函数
BigInteger::BigInteger() : is_negative(false) {
    digits.push_back(0);
}

BigInteger::BigInteger(long long num) : is_negative(false) {
    if (num < 0) {
        is_negative = true;
        num = -num;
    }
    if (num == 0) {
        digits.push_back(0);
    } else {
        while (num > 0) {
            digits.push_back(num % BASE);
            num /= BASE;
        }
    }
}

BigInteger::BigInteger(const std::string& str) : is_negative(false) {
    if (str.empty()) {
        digits.push_back(0);
        return;
    }

    size_t start = 0;
    if (str[0] == '-') {
        is_negative = true;
        start = 1;
    } else if (str[0] == '+') {
        start = 1;
    }

    // 从字符串末尾开始，每9位一组处理
    size_t len = str.size();
    for (size_t i = len; i > start; ) {
        size_t from = (i >= BASE_DIGITS) ? (i - BASE_DIGITS) : start;
        if (from < start) {
            from = start;
        }
        std::string part = str.substr(from, i - from);
        digits.push_back(std::stoll(part));
        i = from;
    }

    trim_leading_zeros();
}

// 赋值运算符
BigInteger& BigInteger::operator=(const BigInteger& other) {
    if (this != &other) {
        digits = other.digits;
        is_negative = other.is_negative;
    }
    return *this;
}

BigInteger& BigInteger::operator=(long long num) {
    *this = BigInteger(num);
    return *this;
}

BigInteger& BigInteger::operator=(const std::string& str) {
    *this = BigInteger(str);
    return *this;
}

// 辅助函数
void BigInteger::trim_leading_zeros() {
    while (digits.size() > 1 && digits.back() == 0) {
        digits.pop_back();
    }
    if (digits.size() == 1 && digits[0] == 0) {
        is_negative = false;
    }
}

int BigInteger::compare_abs(const BigInteger& other) const {
    if (digits.size() != other.digits.size()) {
        return digits.size() > other.digits.size() ? 1 : -1;
    }
    for (int i = digits.size() - 1; i >= 0; --i) {
        if (digits[i] != other.digits[i]) {
            return digits[i] > other.digits[i] ? 1 : -1;
        }
    }
    return 0;
}

// 一元运算符
BigInteger BigInteger::operator-() const {
    BigInteger result = *this;
    if (!(result.digits.size() == 1 && result.digits[0] == 0)) {
        result.is_negative = !result.is_negative;
    }
    return result;
}

bool BigInteger::operator!() const {
    return digits.size() == 1 && digits[0] == 0;
}

// 二元运算符
BigInteger BigInteger::operator+(const BigInteger& other) const {
    if (!is_negative && !other.is_negative) {
        // 两个正数相加
        BigInteger result;
        result.digits.clear();
        long long carry = 0;
        for (int i = 0; i < digits.size() || i < other.digits.size() || carry; ++i) {
            long long sum = carry;
            if (i < digits.size()) sum += digits[i];
            if (i < other.digits.size()) sum += other.digits[i];
            result.digits.push_back(sum % BASE);
            carry = sum / BASE;
        }
        result.trim_leading_zeros();
        return result;
    } else if (is_negative && other.is_negative) {
        // 两个负数相加
        BigInteger result = -(*this) + -other;
        result.is_negative = true;
        return result;
    } else if (is_negative && !other.is_negative) {
        // 负数加正数 = 正数减负数的绝对值
        return other - (-(*this));
    } else {
        // 正数加负数 = 正数减负数的绝对值
        return *this - (-other);
    }
}

BigInteger BigInteger::operator-(const BigInteger& other) const {
    if (!is_negative && !other.is_negative) {
        // 正数减正数
        int cmp = compare_abs(other);
        if (cmp < 0) {
            return -(other - *this);
        } else if (cmp == 0) {
            return BigInteger(0);
        }

        BigInteger result;
        result.digits.clear();
        long long borrow = 0;
        for (int i = 0; i < digits.size() || borrow; ++i) {
            long long sub = digits[i] - borrow;
            if (i < other.digits.size()) sub -= other.digits[i];
            if (sub < 0) {
                sub += BASE;
                borrow = 1;
            } else {
                borrow = 0;
            }
            result.digits.push_back(sub);
        }
        result.trim_leading_zeros();
        return result;
    } else if (is_negative && other.is_negative) {
        // 负数减负数 = 负数加正数
        return *this + (-other);
    } else if (is_negative && !other.is_negative) {
        // 负数减正数 = 负数加负数
        BigInteger result = -(*this) + other;
        result.is_negative = true;
        return result;
    } else {
        // 正数减负数 = 正数加正数
        return *this + (-other);
    }
}

BigInteger BigInteger::operator*(const BigInteger& other) const {
    // 处理零的情况
    if ((digits.size() == 1 && digits[0] == 0) || 
        (other.digits.size() == 1 && other.digits[0] == 0)) {
        return BigInteger(0);
    }

    // 决定使用普通乘法还是Karatsuba乘法
    const int KARATSUBA_THRESHOLD = 100; // 可调整的阈值
    if (digits.size() < KARATSUBA_THRESHOLD || other.digits.size() < KARATSUBA_THRESHOLD) {
        // 普通乘法
        BigInteger result;
        result.digits.resize(digits.size() + other.digits.size(), 0);
        result.is_negative = is_negative != other.is_negative;

        for (int i = 0; i < digits.size(); ++i) {
            long long carry = 0;
            for (int j = 0; j < other.digits.size() || carry; ++j) {
                long long product = result.digits[i + j] + carry;
                if (j < other.digits.size()) product += digits[i] * other.digits[j];
                result.digits[i + j] = product % BASE;
                carry = product / BASE;
            }
        }

        result.trim_leading_zeros();
        return result;
    } else {
        // Karatsuba乘法
        BigInteger result = karatsuba_multiply(other);
        result.is_negative = is_negative != other.is_negative;
        return result;
    }
}

BigInteger BigInteger::operator/(const BigInteger& other) const {
    if (other.digits.size() == 1 && other.digits[0] == 0) {
        throw std::invalid_argument("Division by zero");
    }

    int cmp = compare_abs(other);
    if (cmp < 0) {
        return BigInteger(0);
    } else if (cmp == 0) {
        return BigInteger(1);
    }

    BigInteger quotient;
    BigInteger remainder;
    quotient.digits.resize(digits.size(), 0);
    quotient.is_negative = is_negative != other.is_negative;

    // 从高位到低位逐位试商
    for (int i = digits.size() - 1; i >= 0; --i) {
        remainder.digits.insert(remainder.digits.begin(), digits[i]);
        remainder.trim_leading_zeros();

        // 二分查找商的每一位
        long long low = 0;
        long long high = BASE - 1;
        long long best = 0;

        while (low <= high) {
            long long mid = (low + high) / 2;
            BigInteger temp = other * BigInteger(mid);
            if (temp.compare_abs(remainder) <= 0) {
                best = mid;
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }

        quotient.digits[i] = best;
        remainder = remainder - other * BigInteger(best);
    }

    quotient.trim_leading_zeros();
    return quotient;
}

BigInteger BigInteger::operator%(const BigInteger& other) const {
    if (other.digits.size() == 1 && other.digits[0] == 0) {
        throw std::invalid_argument("Modulo by zero");
    }

    int cmp = compare_abs(other);
    if (cmp < 0) {
        return *this;
    } else if (cmp == 0) {
        return BigInteger(0);
    }

    BigInteger remainder;

    // 从高位到低位逐位计算余数
    for (int i = digits.size() - 1; i >= 0; --i) {
        remainder.digits.insert(remainder.digits.begin(), digits[i]);
        remainder.trim_leading_zeros();

        // 二分查找最大的商
        long long low = 0;
        long long high = BASE - 1;
        long long best = 0;

        while (low <= high) {
            long long mid = (low + high) / 2;
            BigInteger temp = other * BigInteger(mid);
            if (temp.compare_abs(remainder) <= 0) {
                best = mid;
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }

        remainder = remainder - other * BigInteger(best);
    }

    remainder.trim_leading_zeros();
    remainder.is_negative = is_negative;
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
bool BigInteger::operator<(const BigInteger& other) const {
    if (is_negative != other.is_negative) {
        return is_negative;
    }

    if (is_negative) {
        // 两个负数比较，绝对值大的反而小
        return compare_abs(other) > 0;
    } else {
        // 两个正数比较
        return compare_abs(other) < 0;
    }
}

bool BigInteger::operator>(const BigInteger& other) const {
    return other < *this;
}

bool BigInteger::operator<=(const BigInteger& other) const {
    return !(other < *this);
}

bool BigInteger::operator>=(const BigInteger& other) const {
    return !(*this < other);
}

bool BigInteger::operator==(const BigInteger& other) const {
    if (is_negative != other.is_negative) {
        return false;
    }
    if (digits.size() != other.digits.size()) {
        return false;
    }
    for (int i = 0; i < digits.size(); ++i) {
        if (digits[i] != other.digits[i]) {
            return false;
        }
    }
    return true;
}

bool BigInteger::operator!=(const BigInteger& other) const {
    return !(*this == other);
}

// 数论函数
BigInteger BigInteger::pow_mod(const BigInteger& exponent, const BigInteger& modulus) const {
    if (modulus == BigInteger(1)) {
        return BigInteger(0);
    }

    BigInteger result = BigInteger(1);
    BigInteger base = *this % modulus;
    BigInteger exp = exponent;

    while (exp > BigInteger(0)) {
        // 如果指数是奇数，乘以当前底数
        if (exp.digits[0] % 2 == 1) {
            result = (result * base) % modulus;
        }
        // 底数平方
        base = (base * base) % modulus;
        // 指数除以2
        exp = exp / BigInteger(2);
    }

    return result;
}

BigInteger BigInteger::gcd(const BigInteger& a, const BigInteger& b) {
    BigInteger temp_a = a;
    BigInteger temp_b = b;

    // 确保都是正数
    temp_a.is_negative = false;
    temp_b.is_negative = false;

    // 欧几里得算法
    while (temp_b != BigInteger(0)) {
        BigInteger remainder = temp_a % temp_b;
        temp_a = temp_b;
        temp_b = remainder;
    }

    return temp_a;
}

// 转换函数
std::string BigInteger::to_string() const {
    if (digits.size() == 1 && digits[0] == 0) {
        return "0";
    }

    std::stringstream ss;
    if (is_negative) {
        ss << "-";
    }

    // 最高位不需要前导零
    ss << digits.back();

    // 其他位需要前导零补全到9位
    for (int i = digits.size() - 2; i >= 0; --i) {
        ss << std::string(BASE_DIGITS - std::to_string(digits[i]).size(), '0') << digits[i];
    }

    return ss.str();
}

long long BigInteger::to_long_long() const {
    if (digits.size() > 1 || digits[0] > LLONG_MAX) {
        throw std::overflow_error("BigInteger too large to convert to long long");
    }
    return is_negative ? -digits[0] : digits[0];
}

// 输入输出运算符重载
std::istream& operator>>(std::istream& is, BigInteger& num) {
    std::string str;
    is >> str;
    num = BigInteger(str);
    return is;
}

std::ostream& operator<<(std::ostream& os, const BigInteger& num) {
    os << num.to_string();
    return os;
}

// Karatsuba乘法
BigInteger BigInteger::karatsuba_multiply(const BigInteger& other) const {
    int n = std::max(digits.size(), other.digits.size());

    // 确保n是2的幂
    if (n & (n - 1)) {
        n = 1 << (32 - __builtin_clz(n));
    }

    BigInteger a = *this;
    BigInteger b = other;

    // 填充到n位
    a.digits.resize(n, 0);
    b.digits.resize(n, 0);

    if (n == 1) {
        return BigInteger(a.digits[0] * b.digits[0]);
    }

    int m = n / 2;

    // 分割a和b为高位和低位
    BigInteger a1, a0, b1, b0;
    a1.digits.assign(a.digits.begin() + m, a.digits.end());
    a0.digits.assign(a.digits.begin(), a.digits.begin() + m);
    b1.digits.assign(b.digits.begin() + m, b.digits.end());
    b0.digits.assign(b.digits.begin(), b.digits.begin() + m);

    // 计算三个子乘积
    BigInteger p0 = a0.karatsuba_multiply(b0);
    BigInteger p1 = (a0 + a1).karatsuba_multiply(b0 + b1);
    BigInteger p2 = a1.karatsuba_multiply(b1);

    // 计算最终结果：p2 * BASE^(2m) + (p1 - p2 - p0) * BASE^m + p0
    BigInteger result = p2;
    // 左移2m位（乘以BASE^(2m)）
    result.digits.insert(result.digits.begin(), 2 * m, 0);
    // 计算(p1 - p2 - p0)并左移m位
    BigInteger temp = (p1 - p2) - p0;
    temp.digits.insert(temp.digits.begin(), m, 0);
    // 相加
    result += temp;
    result += p0;

    result.trim_leading_zeros();
    return result;
}