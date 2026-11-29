// =====================================================================================
// Phase 1 - Bài 01: Kiểu dữ liệu, số nguyên, I/O
// Chạy: ./run.sh phase1-basics/01_types_io.cpp
// -------------------------------------------------------------------------------------
// Đọc trước: learncpp.com chương 4 (Fundamental types), 5 (Constants & strings)
//
// KHÁC JAVA:
//  - int/long/long long KHÔNG có kích thước cố định theo chuẩn (thực tế: 32/64/64 trên Linux,
//    nhưng long = 32 bit trên Windows!). Cần chính xác -> <cstdint>: int32_t, int64_t, uint64_t.
//  - Tràn số có dấu (signed overflow) là UNDEFINED BEHAVIOR (Java thì wrap-around).
//  - size_t (kết quả của v.size()) là UNSIGNED: v.size() - 1 khi v rỗng = 18446744073709551615.
//  - Không có kiểu `byte`; char là số nguyên 8-bit ('a' + 1 == 'b').
//  - Biến local KHÔNG được khởi tạo mặc định (Java bắt buộc). `int x;` -> giá trị rác.
//  - I/O: std::cin >> x, std::cout << x, std::getline(cin, line), std::istringstream.
//    Thi đấu: ios::sync_with_stdio(false); cin.tie(nullptr); để I/O nhanh.
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;  // OK cho bài tập/LeetCode; KHÔNG dùng trong header của project thật.

// TODO 1: Tính tổng các phần tử. Tổng có thể vượt INT_MAX.
long long sum_all(const vector<int>& v) {
    // TODO
    long long sum = 0;
    for (size_t i = 0; i < v.size(); i++) {
        sum += v[i];
    }
    return sum;
}

// TODO 2: Trả về trung điểm của lo và hi (lo <= hi) mà KHÔNG overflow khi lo, hi gần INT_MAX.
int safe_mid(int lo, int hi) {
    // TODO
    return lo + (hi - lo) / 2;
}

// TODO 3: Trả về a mod m nằm trong [0, m-1], kể cả khi a âm (m > 0).
//         Nhắc lại: trong C++ (-7) % 3 == -1.
int mod_pos(long long a, int m) {
    // TODO
    int mod = a % m;
    if (mod < 0) return mod + m;
    return mod;
}

// TODO 4: (b^e) % m bằng fast exponentiation. m <= 1e9+7 nên tích 2 số < m vừa long long.
long long pow_mod(long long b, long long e, long long m) {
    long long result = 1 % m;
    b %= m;
    while (e > 0) {
        if (e & 1) result = result * b % m;  // bit thấp nhất của e là 1 -> nhân b vào result
        b = b * b % m;                        // b, b^2, b^4, b^8, ...
        e >>= 1;                              // xét bit tiếp theo
    }
    return result;
}

// TODO 5: Trả về chỉ số phần tử cuối, hoặc -1 nếu rỗng.
//         Thử tự in `v.size() - 1` với vector rỗng để thấy bug unsigned.
int last_index(const vector<int>& v) {
    // TODO
    if (v.size() == 0) return -1;
    return v.size() - 1;
}

// TODO 6: Đếm tần suất chữ cái thường 'a'..'z'. Dùng std::array<int, 26> và (c - 'a').
//         Nhớ khởi tạo: array<int, 26> f{};  (dấu {} => zero-init)
array<int, 26> letter_freq(const string& s) {
    // TODO
    array<int,26> arr{};
    for (const char& c : s) {
        arr[c - 'a'] += 1;
    }
    return arr;
}

// TODO 7: Parse "3 -1 42 7" -> {3, -1, 42, 7}. Dùng istringstream và `while (iss >> x)`.
vector<int> parse_ints(const string& line) {
    // TODO
    vector<int> v{};
    istringstream iss(line);
    int x = 0;
    while (iss >> x) {
        v.push_back(x);
    }
    return v;
}

// TODO 8: Mỗi dòng có dạng "name score". Trả về tổng score.
//         Nhận istream& để test được với istringstream; ngoài đời truyền std::cin vào.
long long total_score(istream& in) {
    // TODO
    string name;
    int score = 0;
    int result = 0;
    while (in >> name >> score) {
        result += score;
    }
    return result;
}

// TODO 9: Số chữ số của n (n có thể âm; 0 có 1 chữ số).
//         Cẩn thận: -INT_MIN là overflow (UB)! Hãy chuyển sang long long trước.
int digit_count(int n) {
    // TODO
    if (n == 0) return 1;
    int count = 0;
    while (n != 0) {
        n /= 10;
        count += 1;
    }
    return count;
}

// TODO 10 (không test): In ra bảng sizeof của char, short, int, long, long long, float, double,
//         long double, void*, size_t. Bỏ comment dòng gọi trong main để xem.
void print_sizes() {
    // TODO: cout << "int: " << sizeof(int) << "\n"; ...
}

int main() {
    // print_sizes();

    CHECK_EQ(sum_all({INT_MAX, INT_MAX, 1}), 2LL * INT_MAX + 1);
    CHECK_EQ(sum_all({}), 0LL);

    CHECK_EQ(safe_mid(INT_MAX - 2, INT_MAX), INT_MAX - 1);
    CHECK_EQ(safe_mid(0, 9), 4);

    CHECK_EQ(mod_pos(-7, 3), 2);
    CHECK_EQ(mod_pos(7, 3), 1);
    CHECK_EQ(mod_pos(-6, 3), 0);

    CHECK_EQ(pow_mod(2, 10, 1000000007), 1024LL);
    CHECK_EQ(pow_mod(2, 1000000006, 1000000007), 1LL);  // định lý Fermat nhỏ
    CHECK_EQ(pow_mod(123456789, 0, 1000000007), 1LL);

    CHECK_EQ(last_index({}), -1);
    CHECK_EQ(last_index({5, 6, 7}), 2);

    auto f = letter_freq("hello");
    CHECK_EQ(f['l' - 'a'], 2);
    CHECK_EQ(f['h' - 'a'], 1);
    CHECK_EQ(f['z' - 'a'], 0);

    CHECK_EQ(parse_ints("3 -1 42 7"), vector<int>{3, -1, 42, 7});
    CHECK_EQ(parse_ints(""), vector<int>{});

    istringstream in("alice 10\nbob 20\ncarol 30\n");
    CHECK_EQ(total_score(in), 60LL);

    CHECK_EQ(digit_count(0), 1);
    CHECK_EQ(digit_count(-123), 3);
    CHECK_EQ(digit_count(INT_MIN), 10);

    return tst::summary();
}
