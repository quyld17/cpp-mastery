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
    int maxVal = INT_MIN;
    for (int i = 0; i < n; i++) {
        maxVal = max(maxVal, arr[i]);
    }
    return maxVal;
}

// TODO 2: std::array — trả về mảng prefix sum cùng kích thước.
array<int, 5> prefix(const array<int, 5>& a) {
    // TODO
    array<int, 5> result{};
    result[0] = a[0];
    for (size_t i = 1; i < a.size(); i++) {
        result[i] += result[i - 1] + a[i];
    }
    return result;
}

// TODO 3 (LC 125): Valid Palindrome — chỉ xét ký tự chữ/số, không phân biệt hoa thường.
bool is_palindrome(const string& s) {
    // TODO
    int l = 0, r = s.size();
    while (l < r) {
        char c1 = tolower(s[l]), c2 = tolower(s[r]);
        if ((c1 < 'a' || c1 > 'z') &&
            (c1 < '0' || c1 > '9')) {
            l += 1;
            continue;
        }
        if ((c2 < 'a' || c2 > 'z') &&
            (c2 < '0' || c2 > '9')) {
            r -= 1;
            continue;
        }
        if (c1 != c2) {
            return false;
        }
        l += 1;
        r -= 1;
    }
    return true;
}

// TODO 4: split("a,b,,c", ',') -> {"a", "b", "", "c"}. Gợi ý: getline(iss, token, delim) hoặc find + substr.
vector<string> split(const string& s, char delim) {
    // TODO
    vector<string> result;
    size_t l = 0, r = 0;
    while (r < s.size()) {
        if (s[r] != delim) {
            r += 1;
            continue;
        }
        result.push_back(s.substr(l, r - l));
        r += 1;
        l = r;
    }
    if (l < r) {
        result.push_back(s.substr(l, r - l));
    }
    return result;
}

// TODO 5: join({"a","b","c"}, ", ") -> "a, b, c"
string join(const vector<string>& parts, const string& sep) {
    // TODO
    string s;
    for (size_t i = 0; i < parts.size(); i++) {
        s += parts[i];
        if (i != parts.size() - 1) {
            s += sep;
        }
    }
    return s;
}

// TODO 6 (LC 151): Reverse Words in a String. "  the sky  is blue " -> "blue is sky the"
//         Thử làm in-place: reverse toàn chuỗi rồi reverse từng từ, sau đó dồn khoảng trắng.
string reverse_words(string s) {
    // TODO
    int n = s.size();
    reverse(s.begin(), s.end());

    int start = 0;
    while (start < n) {
        while (start < n && s[start] == ' ') {
            start++;
        }

        if (start == n) break;

        int end = start;

        while (end < n && s[end] != ' ') {
            end++;
        }

        reverse(s.begin() + start, s.begin() + end);

        start = end;
    }

    int read = 0;
    int write = 0;

    while (read < n) {
        while (read < n && s[read] == ' ') {
            read++;
        }

        if (read == n) break;

        // Add one space between words
        if (write > 0) {
            s[write++] = ' ';
        }

        // Copy the word
        while (read < n && s[read] != ' ') {
            s[write++] = s[read++];
        }
    }

    s.resize(write);

    return s;
}

// TODO 7: Đếm số lần pat xuất hiện (có thể chồng nhau) trong text. Dùng string_view + find(pat, pos).
//         count_occ("aaaa", "aa") == 3
int count_occ(string_view text, string_view pat) {
    // TODO
    size_t len = pat.size();
    int count = 0;
    for (size_t i = 0; i <= text.size() - len; i++) {
        if (string_view(text).substr(i, len) == pat) {
            count += 1;
        }
    }
    return count;
}

// TODO 8: Tổng các số trong chuỗi: "a12b3c045" -> 12 + 3 + 45 = 60
long long sum_numbers(const string& s) {
    // TODO
    int sum = 0;
    size_t l = 0, r = 0;
    while(r < s.size()) {
        char c1 = s[l], c2 = s[r];
        if ('0' <= c2 && c2 <= '9') {
            r += 1;
            continue;
        }
        if ('0' <= c1 && c1 <= '9') {
            sum += stoi(s.substr(l, r - l));
        }
        r += 1;
        l = r;
    }
    if (l < r) {
        sum += stoi(s.substr(l, r - l));
    }
    return sum;
}

// TODO 9 (LC 443-ish): Nén chuỗi: "aaabccdddd" -> "a3bc2d4" (ký tự xuất hiện 1 lần thì không ghi số)
string compress(const string& s) {
    // TODO
    if (s.size() == 0) return "";
    size_t l = 0, r = 0;
    string result = "";
    while (r < s.size()) {
        if (s[r] == s[l]) r += 1;
        else {
            result += s[l];
            if (r - l > 1) {
                result += to_string(r - l);
            }
            l = r;
        }
    }
    result += s[l];
    if (r - l > 1) {
        result += to_string(r - l);
    }
    return result;
}

// TODO 10: Chuyển "hello world" thành "Hello World" (viết hoa chữ đầu mỗi từ), sửa trực tiếp string.
void title_case(string& s) {
    // TODO
    for (size_t i = 0; i < s.size(); i++) {
        if (i == 0 || (i > 0 && s[i - 1] == ' ')) {
            s[i] = toupper(s[i]);
        }
    }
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
