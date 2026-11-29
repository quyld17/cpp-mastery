// =====================================================================================
// Phase 1 - Bài 04: Mảng & chuỗi
// Chạy: ./run.sh phase1-basics/04_arrays_strings.cpp
// -------------------------------------------------------------------------------------
//  - C array `int a[5]`: kích thước cố định, decay thành pointer khi truyền vào hàm (mất size!).
//  - std::array<int, 5>: như C array nhưng là value type, có .size(), copy được.
//  - std::vector<int>: mảng động (≈ ArrayList, nhưng chứa trực tiếp int, không boxing).
//  - std::string: MUTABLE (khác Java String immutable). s[i] = 'x' hợp lệ. s += 'c' là O(1) amortized.
//  - std::string_view (C++17): "view" chỉ đọc vào chuỗi, không copy. Cẩn thận dangling.
//  - So sánh chuỗi: s1 == s2 so nội dung (Java phải dùng equals).
//  - substr(pos, LEN) — tham số thứ 2 là ĐỘ DÀI, không phải end index như Java!
//  - <cctype>: isalnum, isdigit, tolower... truyền (unsigned char)c để tránh UB với char âm.
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

// TODO 1: Max của C array. Tại sao phải truyền n? (sizeof(arr) trong hàm này bằng bao nhiêu?)
int max_in(const int arr[], int n) {
    // TODO
    return 0;
}

// TODO 2: std::array — trả về mảng prefix sum cùng kích thước.
array<int, 5> prefix(const array<int, 5>& a) {
    // TODO
    return {};
}

// TODO 3 (LC 125): Valid Palindrome — chỉ xét ký tự chữ/số, không phân biệt hoa thường.
bool is_palindrome(const string& s) {
    // TODO
    return false;
}

// TODO 4: split("a,b,,c", ',') -> {"a", "b", "", "c"}. Gợi ý: getline(iss, token, delim) hoặc find + substr.
vector<string> split(const string& s, char delim) {
    // TODO
    return {};
}

// TODO 5: join({"a","b","c"}, ", ") -> "a, b, c"
string join(const vector<string>& parts, const string& sep) {
    // TODO
    return "";
}

// TODO 6 (LC 151): Reverse Words in a String. "  the sky  is blue " -> "blue is sky the"
//         Thử làm in-place: reverse toàn chuỗi rồi reverse từng từ, sau đó dồn khoảng trắng.
string reverse_words(string s) {
    // TODO
    return "";
}

// TODO 7: Đếm số lần pat xuất hiện (có thể chồng nhau) trong text. Dùng string_view + find(pat, pos).
//         count_occ("aaaa", "aa") == 3
int count_occ(string_view text, string_view pat) {
    // TODO
    return 0;
}

// TODO 8: Tổng các số trong chuỗi: "a12b3c045" -> 12 + 3 + 45 = 60
long long sum_numbers(const string& s) {
    // TODO
    return 0;
}

// TODO 9 (LC 443-ish): Nén chuỗi: "aaabccdddd" -> "a3bc2d4" (ký tự xuất hiện 1 lần thì không ghi số)
string compress(const string& s) {
    // TODO
    return "";
}

// TODO 10: Chuyển "hello world" thành "Hello World" (viết hoa chữ đầu mỗi từ), sửa trực tiếp string.
void title_case(string& s) {
    // TODO
}

int main() {
    int arr[] = {3, 9, -2, 7};
    CHECK_EQ(max_in(arr, 4), 9);

    CHECK_EQ(prefix({1, 2, 3, 4, 5}), array<int, 5>{1, 3, 6, 10, 15});

    CHECK(is_palindrome("A man, a plan, a canal: Panama"));
    CHECK(!is_palindrome("race a car"));
    CHECK(is_palindrome(" "));

    CHECK_EQ(split("a,b,,c", ','), vector<string>{"a", "b", "", "c"});
    CHECK_EQ(join({"a", "b", "c"}, ", "), string("a, b, c"));
    CHECK_EQ(join({}, ", "), string(""));

    CHECK_EQ(reverse_words("  the sky  is blue "), string("blue is sky the"));
    CHECK_EQ(reverse_words("hello"), string("hello"));

    CHECK_EQ(count_occ("aaaa", "aa"), 3);
    CHECK_EQ(count_occ("abcabc", "abc"), 2);
    CHECK_EQ(count_occ("abc", "x"), 0);

    CHECK_EQ(sum_numbers("a12b3c045"), 60LL);
    CHECK_EQ(sum_numbers("no digits"), 0LL);

    CHECK_EQ(compress("aaabccdddd"), string("a3bc2d4"));
    CHECK_EQ(compress(""), string(""));

    string t = "hello  world from c++";
    title_case(t);
    CHECK_EQ(t, string("Hello  World From C++"));

    return tst::summary();
}
