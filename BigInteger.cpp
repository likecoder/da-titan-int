#include "BigInteger.h"

const uint32_t BASE = 1000000000;
const int BASE_DIGITS = 9;

// 移除前导零
void BigInteger::trim_leading_zeros() {
    while (!digits.empty() && digits.back() == 0) {
        digits.pop_back();
    }
    if (digits.empty()) {
        is_negative = false;
    }
}

// 绝对值比较：this < other 返回true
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

// 绝对值相等
bool BigInteger::abs_equal(const BigInteger& other) const {
    if (digits.size() != other.digits.size()) {
        return false;
    }
    for (size_t i = 0; i < digits.size(); ++i) {
        if (digits[i] != other.digits[i]) {
            return false;
        }
    }
    return true;
}

// 绝对值加法
BigInteger BigInteger::abs_add(const BigInteger& other) const {
    BigInteger result;
    result.is_negative = false;
    uint64_t carry = 0;
    size_t max_len = std::max(digits.size(), other.digits.size());
    
    for (size_t i = 0; i < max_len || carry; ++i) {
        if (i < digits.size()) carry += digits[i];
        if (i < other.digits.size()) carry += other.digits[i];
        result.digits.push_back(static_cast<uint32_t>(carry % BASE));
        carry /= BASE;
    }
    
    return result;
}

// 绝对值减法：this >= other
BigInteger BigInteger::abs_subtract(const BigInteger& other) const {
    BigInteger result;
    result.is_negative = false;
    int64_t borrow = 0;
    
    for (size_t i = 0; i < digits.size(); ++i) {
        int64_t current = digits[i] - borrow;
        if (i < other.digits.size()) current -= other.digits[i];
        
        if (current < 0) {
            current += BASE;
            borrow = 1;
        } else {
            borrow = 0;
        }
        
        result.digits.push_back(static_cast<uint32_t>(current));
    }
    
    result.trim_leading_zeros();
    return result;
}

// 竖式乘法（小规模）
BigInteger BigInteger::naive_multiply(const BigInteger& other) const {
    BigInteger result;
    result.is_negative = is_negative != other.is_negative;
    result.digits.resize(digits.size() + other.digits.size(), 0);
    
    for (size_t i = 0; i < digits.size(); ++i) {
        uint64_t carry = 0;
        for (size_t j = 0; j < other.digits.size() || carry; ++j) {
            uint64_t product = result.digits[i + j] + carry;
            if (j < other.digits.size()) {
                product += static_cast<uint64_t>(digits[i]) * other.digits[j];
            }
            result.digits[i + j] = static_cast<uint32_t>(product % BASE);
            carry = product / BASE;
        }
    }
    
    result.trim_leading_zeros();
    return result;
}

// Karatsuba乘法
BigInteger BigInteger::karatsuba_multiply(const BigInteger& other) const {
    if (digits.size() < 64 || other.digits.size() < 64) {
        return naive_multiply(other);
    }
    
    size_t half = std::max(digits.size(), other.digits.size()) / 2;
    
    BigInteger a_high, a_low, b_high, b_low;
    a_low.digits = std::vector<uint32_t>(digits.begin(), digits.begin() + std::min(half, digits.size()));
    if (digits.size() > half) {
        a_high.digits = std::vector<uint32_t>(digits.begin() + half, digits.end());
    }
    
    b_low.digits = std::vector<uint32_t>(other.digits.begin(), other.digits.begin() + std::min(half, other.digits.size()));
    if (other.digits.size() > half) {
        b_high.digits = std::vector<uint32_t>(other.digits.begin() + half, other.digits.end());
    }
    
    BigInteger z0 = a_low * b_low;
    BigInteger z2 = a_high * b_high;
    BigInteger z1 = (a_low + a_high) * (b_low + b_high) - z0 - z2;
    
    BigInteger result = z2;
    result.digits.insert(result.digits.begin(), 2 * half, 0);
    
    BigInteger temp_z1 = z1;
    temp_z1.digits.insert(temp_z1.digits.begin(), half, 0);
    result += temp_z1;
    result += z0;
    result.is_negative = is_negative != other.is_negative;
    
    result.trim_leading_zeros();
    return result;
}

// 二分试商：返回商和余数
std::pair<BigInteger, BigInteger> BigInteger::binary_divide(const BigInteger& divisor) const {
    BigInteger quotient;
    BigInteger remainder = *this;
    remainder.is_negative = false;
    
    BigInteger current_divisor = divisor;
    current_divisor.is_negative = false;
    
    if (current_divisor.digits.empty() || (current_divisor.digits.size() ==1 && current_divisor.digits[0]==0)) {
        throw std::invalid_argument("Division by zero");
    }
    
    if (remainder.abs_less_than(current_divisor)) {
        return {BigInteger(0), *this};
    }
    
    size_t shift = remainder.digits.size() - current_divisor.digits.size();
    quotient.digits.resize(shift + 1, 0);
    
    BigInteger shifted_divisor = current_divisor;
    shifted_divisor.digits.insert(shifted_divisor.digits.begin(), shift, 0);
    
    while (true) {
        while (!remainder.abs_less_than(shifted_divisor)) {
            remainder = remainder.abs_subtract(shifted_divisor);
            quotient.digits[shift]++;
        }
        
        if (shift == 0) {
            break;
        }
        
        shifted_divisor.digits.erase(shifted_divisor.digits.begin());
        shift--;
    }
    
    quotient.trim_leading_zeros();
    remainder.trim_leading_zeros();
    
    quotient.is_negative = is_negative != divisor.is_negative;
    remainder.is_negative = is_negative;
    
    if (remainder.digits.empty()) {
        remainder.is_negative = false;
    }
    
    return {quotient, remainder};
}

// 构造函数
BigInteger::BigInteger() : is_negative(false) {}

BigInteger::BigInteger(long long value) {
    if (value < 0) {
        is_negative = true;
        value = -value;
    } else {
        is_negative = false;
    }
    
    if (value == 0) {
        digits.push_back(0);
        return;
    }
    
    while (value > 0) {
        digits.push_back(static_cast<uint32_t>(value % BASE));
        value /= BASE;
    }
}

BigInteger::BigInteger(const std::string& str) {
    is_negative = false;
    size_t start = 0;
    
    if (str.empty()) {
        digits.push_back(0);
        return;
    }
    
    if (str[0] == '-') {
        is_negative = true;
        start = 1;
    } else if (str[0] == '+') {
        start = 1;
    }
    
    int64_t n = str.size();
    int64_t s = start;
    
    for (int64_t i = n; i > s; i -= BASE_DIGITS) {
        int64_t begin = std::max(s, i - BASE_DIGITS);
        std::string chunk = str.substr(static_cast<size_t>(begin), static_cast<size_t>(i - begin));
        digits.push_back(static_cast<uint32_t>(std::stoul(chunk)));
    }
    
    trim_leading_zeros();
    if (digits.empty()) {
        digits.push_back(0);
        is_negative = false;
    }
}

// 一元运算符
BigInteger BigInteger::operator+() const {
    return *this;
}

BigInteger BigInteger::operator-() const {
    BigInteger result = *this;
    if (!digits.empty() || (digits.size() == 1 && digits[0] != 0)) {
        result.is_negative = !result.is_negative;
    }
    return result;
}

// 二元运算符
BigInteger BigInteger::operator+(const BigInteger& other) const {
    if (is_negative == other.is_negative) {
        BigInteger result = abs_add(other);
        result.is_negative = is_negative;
        return result;
    } else {
        if (abs_less_than(other)) {
            BigInteger result = other.abs_subtract(*this);
            result.is_negative = other.is_negative;
            return result;
        } else {
            BigInteger result = abs_subtract(other);
            result.is_negative = is_negative;
            return result;
        }
    }
}

BigInteger BigInteger::operator-(const BigInteger& other) const {
    if (is_negative != other.is_negative) {
        BigInteger result = abs_add(other);
        result.is_negative = is_negative;
        return result;
    } else {
        if (abs_less_than(other)) {
            BigInteger result = other.abs_subtract(*this);
            result.is_negative = !is_negative;
            return result;
        } else {
            BigInteger result = abs_subtract(other);
            result.is_negative = is_negative;
            return result;
        }
    }
}

BigInteger BigInteger::operator*(const BigInteger& other) const {
    if (digits.empty() || other.digits.empty()) {
        return BigInteger(0);
    }
    
    if (digits.size() < 128 && other.digits.size() < 128) {
        return naive_multiply(other);
    } else {
        return karatsuba_multiply(other);
    }
}

BigInteger BigInteger::operator/(const BigInteger& other) const {
    return binary_divide(other).first;
}

BigInteger BigInteger::operator%(const BigInteger& other) const {
    return binary_divide(other).second;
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
        return other.abs_less_than(*this);
    } else {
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

bool BigInteger::operator==(const BigInteger& other) const {
    return is_negative == other.is_negative && abs_equal(other);
}

bool BigInteger::operator!=(const BigInteger& other) const {
    return !(*this == other);
}

// 快速幂模运算
BigInteger BigInteger::pow_mod(const BigInteger& exponent, const BigInteger& mod) const {
    if (mod == BigInteger(1)) {
        return BigInteger(0);
    }
    
    BigInteger result(1);
    BigInteger base = *this % mod;
    BigInteger exp = exponent;
    
    while (exp > BigInteger(0)) {
        if (!exp.digits.empty() && exp.digits[0] % 2 == 1) {
            result = (result * base) % mod;
        }
        
        if (exp > BigInteger(0)) {
            exp = exp / BigInteger(2);
        }
        if (base > BigInteger(0) && mod > BigInteger(1)) {
            base = (base * base) % mod;
        }
    }
    
    return result;
}

// 欧几里得算法求最大公约数
BigInteger BigInteger::gcd(const BigInteger& a, const BigInteger& b) {
    BigInteger temp_a = a;
    BigInteger temp_b = b;
    temp_a.is_negative = false;
    temp_b.is_negative = false;
    
    while (!(temp_b.digits.empty() || (temp_b.digits.size() == 1 && temp_b.digits[0] == 0))) {
        BigInteger remainder = temp_a % temp_b;
        temp_a = temp_b;
        temp_b = remainder;
    }
    
    return temp_a;
}

// 输出流重载
std::ostream& operator<<(std::ostream& os, const BigInteger& num) {
    if (num.digits.empty()) {
        os << "0";
        return os;
    }
    
    if (num.is_negative) {
        os << '-';
    }
    
    os << num.digits.back();
    for (int i = static_cast<int>(num.digits.size()) - 2; i >= 0; --i) {
        os << std::string(BASE_DIGITS - std::to_string(num.digits[i]).size(), '0') << num.digits[i];
    }
    
    return os;
}
