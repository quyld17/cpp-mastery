// =====================================================================================
// Phase 6 - Bài 04: Lock-free SPSC queue — cấu trúc dữ liệu "quốc hồn quốc tuý" của HFT
// Chạy: ./run.sh -T phase6-perf-concurrency/04_spsc_ring_buffer.cpp     (đúng đắn)
//       ./run.sh -O phase6-perf-concurrency/04_spsc_ring_buffer.cpp     (throughput)
// -------------------------------------------------------------------------------------
// Single-Producer Single-Consumer bounded queue:
//  - Mảng vòng dung lượng Cap = lũy thừa của 2 -> index & (Cap - 1) thay cho % (nhanh hơn).
//  - head_ (consumer đọc/ghi), tail_ (producer đọc/ghi). Mỗi bên chỉ GHI biến của mình.
//  - Producer: ghi slot, rồi tail_.store(release). Consumer: tail_.load(acquire) rồi đọc slot.
//  - head_ và tail_ đặt ở cache line khác nhau (alignas) để tránh false sharing.
//  - Tối ưu nâng cao: mỗi bên cache bản sao index của bên kia (cached_head_/cached_tail_) để
//    giảm số lần đọc biến atomic của core khác.
// Tham khảo: rigtorp/SPSCQueue (GitHub), Erik Rigtorp blog; CppCon 2023 Charles Frasch "SPSC lock-free queue".
// =====================================================================================
#include <bits/stdc++.h>
#include "bench.h"
#include "test.h"
using namespace std;

template <class T, size_t Cap>
class SPSCQueue {
    static_assert(Cap >= 2 && (Cap & (Cap - 1)) == 0, "Cap must be a power of 2");

public:
    // Producer only. Trả false nếu đầy.
    bool try_push(const T& x) {
        // TODO
        return false;
    }
    // Consumer only. Trả false nếu rỗng.
    bool try_pop(T& out) {
        // TODO
        return false;
    }
    // Có thể gọi từ bất kỳ đâu, chỉ là ước lượng.
    size_t size_approx() const {
        // TODO
        return 0;
    }

private:
    // Quy ước: head_ = vị trí đọc tiếp theo, tail_ = vị trí ghi tiếp theo. Rỗng khi head == tail.
    // Dùng chỉ số tăng mãi (size_t) và & mask khi truy cập -> phân biệt đầy/rỗng dễ: tail - head == Cap là đầy.
    alignas(128) atomic<size_t> head_{0};
    alignas(128) atomic<size_t> tail_{0};
    alignas(128) array<T, Cap> buf_{};
    // TODO (nâng cao): alignas(128) size_t cached_head_ = 0 (producer dùng), cached_tail_ = 0 (consumer dùng)
};

int main() {
    // Đơn luồng
    {
        SPSCQueue<int, 4> q;
        int x;
        CHECK(!q.try_pop(x));
        for (int i = 0; i < 4; ++i) CHECK(q.try_push(i));
        CHECK(!q.try_push(99));  // đầy
        CHECK_EQ(q.size_approx(), size_t(4));
        CHECK(q.try_pop(x) && x == 0);
        CHECK(q.try_push(4));
        vector<int> out;
        while (q.try_pop(x)) out.push_back(x);
        CHECK_EQ(out, vector<int>{1, 2, 3, 4});
    }

    if (tst::g_fail) {
        puts("Sửa phần đơn luồng trước (phần đa luồng sẽ treo nếu try_push luôn false).");
        return tst::summary();
    }

    // Đa luồng: 10 triệu phần tử phải ra đúng thứ tự, không mất, không lặp.
    {
        constexpr long long N = 10'000'000;
        static SPSCQueue<long long, 1024> q;
        bool ok = true;
        auto t0 = chrono::steady_clock::now();
        thread consumer([&] {
            long long expect = 0, v;
            while (expect < N) {
                if (q.try_pop(v)) {
                    if (v != expect) { ok = false; break; }
                    ++expect;
                }
            }
        });
        thread producer([&] {
            for (long long i = 0; i < N; ++i)
                while (!q.try_push(i)) { /* spin */ }
        });
        producer.join(), consumer.join();
        double ms = chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count();
        CHECK(ok);
        printf("  SPSC: %lld items in %.1f ms -> %.1f M ops/s\n", N, ms, N / ms / 1000.0);
    }

    // TODO: So sánh với BlockingQueue (mutex + cv) ở bài 02 — copy class đó vào đây và đo cùng workload.
    // TODO: Implement cached_head_/cached_tail_ và đo lại. Ghi nhận xét.

    return tst::summary();
}
