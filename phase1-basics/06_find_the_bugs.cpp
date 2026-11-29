// =====================================================================================
// Phase 1 - Bài 06: SĂN BUG — Undefined Behavior & lỗi bộ nhớ kinh điển
// Chạy: ./run.sh phase1-basics/06_find_the_bugs.cpp
// -------------------------------------------------------------------------------------
// Mỗi hàm dưới đây có ÍT NHẤT 1 bug. Nhiệm vụ:
//   1. Chạy file -> AddressSanitizer / UBSan sẽ báo lỗi (đọc kỹ stack trace!).
//   2. Sửa từng hàm (giữ nguyên ý nghĩa), viết 1 dòng comment "BUG: ... / FIX: ...".
//   3. Chạy lại tới khi ALL PASSED và không còn báo cáo sanitizer.
// Mẹo: comment bớt test trong main để xử lý từng bug một (sanitizer dừng chương trình ở lỗi đầu).
//
// Đây là những lỗi mà Java không bao giờ cho bạn mắc — và là thứ phỏng vấn quant dev hay hỏi.
// Leak trên macOS: ASan không bật LeakSanitizer; dùng `leaks --atExit -- ./build/06_find_the_bugs_debug`.
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

// BUG 1
const string& greet(const string& name) {
    string s = "Hello, " + name;
    return s;
}

// BUG 2
int sum_vec(const vector<int>& v) {
    int s = 0;
    for (size_t i = 0; i <= v.size(); ++i) s += v[i];
    return s;
}

// BUG 3: nhân đôi các số chẵn, thêm vào cuối. {1,2,3,4} -> {1,2,3,4,2,4}
void duplicate_evens(vector<int>& v) {
    for (auto it = v.begin(); it != v.end(); ++it)
        if (*it % 2 == 0) v.push_back(*it);
}

// BUG 4: xoá các số âm
void remove_negatives(vector<int>& v) {
    for (auto it = v.begin(); it != v.end(); ++it)
        if (*it < 0) v.erase(it);
}

// BUG 5: trả về phần tử cuối CŨ sau khi push thêm 42
int last_before_push(vector<int>& v) {
    int& last = v.back();
    v.push_back(42);
    return last;
}

// BUG 6
int average(int a, int b) { return (a + b) / 2; }

// BUG 7
int count_positive(const vector<int>& v) {
    int cnt;
    for (int x : v)
        if (x > 0) cnt++;
    return cnt;
}

// BUG 8 (leak — ASan trên mac không báo, dùng `leaks`)
long long sum_squares(int n) {
    int* p = new int[n];
    for (int i = 0; i < n; ++i) p[i] = i * i;
    long long s = 0;
    for (int i = 0; i < n; ++i) s += p[i];
    return s;
}

// BUG 9   (tên `ratio` bị trùng std::ratio vì `using namespace std;` — đó là lý do mình đặt div_ratio)
double div_ratio(int a, int b) { return a / b; }

// BUG 10
bool is_hello(const char* s) { return s == "hello"; }

// BUG 11: sắp giảm dần. Comparator này vi phạm "strict weak ordering" -> UB với std::sort
//         (có thể crash khi nhiều phần tử bằng nhau). Tại sao?
void sort_desc(vector<int>& v) {
    sort(v.begin(), v.end(), [](int a, int b) { return a >= b; });
}

// BUG 12: tổng các phần tử từ cuối về đầu
long long sum_backwards(const vector<int>& v) {
    long long s = 0;
    for (size_t i = v.size() - 1; i >= 0; --i) s += v[i];
    return s;
}

// BUG 13: đếm tần suất — nhưng hàm này còn làm một việc "ngầm" ngoài ý muốn
int freq_of(map<string, int>& m, const string& key) { return m[key]; }

int main() {
    CHECK_EQ(greet("Bob"), string("Hello, Bob"));
    CHECK_EQ(sum_vec({1, 2, 3}), 6);

    vector<int> v{1, 2, 3, 4};
    duplicate_evens(v);
    CHECK_EQ(v, vector<int>{1, 2, 3, 4, 2, 4});

    vector<int> w{-1, -2, 3, -4, 5};
    remove_negatives(w);
    CHECK_EQ(w, vector<int>{3, 5});

    vector<int> x{1, 2, 3};
    x.shrink_to_fit();
    CHECK_EQ(last_before_push(x), 3);

    CHECK_EQ(average(INT_MAX, INT_MAX - 2), INT_MAX - 1);
    CHECK_EQ(count_positive({-1, 2, 3}), 2);
    CHECK_EQ(sum_squares(4), 14LL);
    CHECK_NEAR(div_ratio(1, 2), 0.5, 1e-12);

    string h = "hel";
    h += "lo";
    CHECK(is_hello(h.c_str()));

    vector<int> many(100, 7);
    many.push_back(9);
    sort_desc(many);
    CHECK_EQ(many.front(), 9);

    CHECK_EQ(sum_backwards({1, 2, 3}), 6LL);
    CHECK_EQ(sum_backwards({}), 0LL);

    map<string, int> m{{"a", 1}};
    CHECK_EQ(freq_of(m, "zzz"), 0);
    CHECK_EQ(m.size(), size_t(1));  // tra cứu không được làm thay đổi map!

    return tst::summary();
}
