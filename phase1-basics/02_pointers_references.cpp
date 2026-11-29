// =====================================================================================
// Phase 1 - Bài 02: Pointer & Reference — thứ Java giấu đi
// Chạy: ./run.sh phase1-basics/02_pointers_references.cpp
// -------------------------------------------------------------------------------------
// Đọc trước: learncpp.com chương 12 (Compound types: references and pointers)
//
// Mô hình tư duy:
//  - Trong Java, mọi object là "reference" (thực chất là pointer không có arithmetic, có GC).
//  - Trong C++, mặc định mọi thứ là VALUE: `vector<int> b = a;` COPY toàn bộ vector!
//  - T&  (reference): một tên khác của object đã tồn tại. Không null, không đổi được đích.
//  - T*  (pointer):   biến chứa địa chỉ. Có thể nullptr, có thể trỏ chỗ khác, có arithmetic.
//  - const T& : truyền tham số "read-only, không copy" — dùng cho mọi kiểu lớn (string, vector...).
//  - const int* p  : không sửa được *p (pointer tới const)
//    int* const p  : không đổi được p (const pointer)
//
// Quy tắc truyền tham số (rất hay hỏi phỏng vấn):
//  - Kiểu nhỏ (int, double, pointer)          -> pass by value
//  - Kiểu lớn chỉ đọc                          -> const T&
//  - Cần sửa đối số của caller                 -> T&
//  - "Sink" (hàm sẽ giữ lại bản copy)          -> T by value + std::move (học ở phase 4)
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

// TODO 1: swap 2 số bằng reference.
void swap_ref(int& a, int& b) {
    // TODO
    int temp = a;
    a = b;
    b = temp;
}

// TODO 2: swap 2 số bằng pointer.
void swap_ptr(int* a, int* b) {
    // TODO
    // cout << *a << " " << *b;
    int temp = *a;
    *a = *b;
    *b = temp;
}
// a -> x = 5
// b -> y = 10

// TODO 3: Tăng mọi phần tử lên 1 dùng range-for.
//         Câu hỏi: tại sao `for (auto x : v) x++;` không có tác dụng? (trả lời bằng comment)
void increment_all(vector<int>& v) {
    // TODO
    // for (size_t i = 0; i < v.size(); i++) {
    //     v[i] += 1;
    // }
    for (auto& x : v) {
        x += 1;
    }
}

// TODO 4: Tìm target trong [first, last) CHỈ dùng pointer arithmetic (++p, *p, p != last).
//         Trả về con trỏ tới phần tử đầu tiên bằng target, hoặc `last` nếu không có.
//         (Đây chính là cách std::find hoạt động — iterator là "pointer tổng quát".)
const int* find_ptr(const int* first, const int* last, int target) {
    // TODO
    for (const int* p = first; p != last; p++) {
        if (*p == target) return p;
    }
    return last;
}

// TODO 5: Đảo mảng C-style tại chỗ bằng 2 con trỏ (một đầu, một cuối).
void reverse_arr(int* a, int n) {
    // TODO
    int* p = a;          // đầu
    int* q = a + n - 1;  // cuối
    while (p < q) {
        int temp = *p;
        *p = *q;
        *q = temp;
        p += 1;
        q -= 1;
    }
}

// TODO 6: Trả về REFERENCE tới g[r][c] để caller có thể gán: cell(g, 1, 2) = 9;
int& cell(vector<vector<int>>& g, int r, int c) {
    // TODO: thay dòng dưới
    int& dummy = g[r][c];
    return dummy;
}

// TODO 7: Trả về con trỏ tới phần tử lớn nhất (phần tử đầu tiên nếu trùng), nullptr nếu rỗng.
//         Tự viết, không dùng std::max_element. Gợi ý: v.data() trả về int*.
int* max_ptr(vector<int>& v) {
    // TODO
    if (v.size() == 0) return nullptr;
    int max = v[0];
    int* p = &v[0];
    for (auto& num : v) {
        if (num > max) {
            max = num;
            p = &num;
        }
    }
    return p;
}

// TODO 8: Cấp phát mảng n phần tử bằng `new int[n]`, gán tất cả = val, ghi địa chỉ vào *out.
//         Caller sẽ delete[]. (C-style, chỉ để hiểu pointer-to-pointer. C++ hiện đại dùng vector.)
void alloc_filled(int** out, int n, int val) {
    // TODO
    int* arr = new int[n];
    for (int i = 0; i < n; i++) {
        arr[i] = val;
    }
    *out = arr;
}

// TODO 9: Đếm số phần tử của `v` bằng target. Hàm này đang nhận `vector<int> v` (by value)
//         -> mỗi lần gọi COPY cả vector. Hãy sửa signature cho đúng kiểu truyền tham số.
int count_eq(const vector<int>& v, int target) {
    // TODO: sửa signature + implement
    int count = 0;
    for (size_t i = 0; i < v.size(); i++) {
        if (v[i] == target) {
            count += 1;
        }
    }
    return count;
}

// QUIZ (không test): bỏ comment từng dòng, dòng nào compile lỗi? Vì sao? Ghi câu trả lời cạnh dòng.
void quiz_const() {
    int x = 1, y = 2;
    const int* p1 = &x;
    int* const p2 = &x;
    const int& r = x;
    // *p1 = 5;
    // p1 = &y;
    // *p2 = 5;
    // p2 = &y;
    // r = 7;
    // int& r2;
    // int* p3 = nullptr; *p3 = 1;   // compile được không? chạy thì sao?
    (void)p1; (void)p2; (void)r; (void)y;
}

int main() {
    int a = 1, b = 2;
    swap_ref(a, b);
    CHECK(a == 2 && b == 1);
    swap_ptr(&a, &b);
    CHECK(a == 1 && b == 2);

    vector<int> v{1, 2, 3};
    increment_all(v);
    CHECK_EQ(v, vector<int>{2, 3, 4});

    int arr[] = {4, 8, 15, 16, 23, 42};
    const int* end = arr + 6;
    CHECK(find_ptr(arr, end, 16) == arr + 3);
    CHECK(find_ptr(arr, end, 99) == end);

    reverse_arr(arr, 6);
    CHECK_EQ(vector<int>(arr, arr + 6), vector<int>{42, 23, 16, 15, 8, 4});

    vector<vector<int>> g(3, vector<int>(4, 0));
    cell(g, 1, 2) = 9;
    CHECK_EQ(g[1][2], 9);

    vector<int> w{3, 9, 2, 9};
    int* mp = max_ptr(w);
    CHECK(mp == &w[1]);
    if (mp) *mp = 0;
    CHECK_EQ(w, vector<int>{3, 0, 2, 9});
    vector<int> empty;
    CHECK(max_ptr(empty) == nullptr);

    int* buf = nullptr;
    alloc_filled(&buf, 5, 7);
    CHECK(buf != nullptr);
    if (buf) {
        CHECK_EQ(vector<int>(buf, buf + 5), vector<int>{7, 7, 7, 7, 7});
        delete[] buf;
    }

    CHECK_EQ(count_eq({1, 2, 1, 1}, 1), 3);

    return tst::summary();
}
