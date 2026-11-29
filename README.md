# C++ Mastery — từ Java dev đến LeetCode bằng C++ → Quant Dev / GPU Dev

> Dành cho người đã giải 1000+ bài LeetCode bằng Java: **không học lại thuật toán**, mà học **cách C++ nghĩ**:
> value semantics, memory, STL, zero-cost abstraction, rồi tới performance và concurrency — những thứ
> các công ty quant trading và GPU thật sự phỏng vấn.

---

## 0. Cách dùng repo này

```bash
cd cpp-mastery
./run.sh phase1-basics/01_types_io.cpp          # debug + AddressSanitizer + UBSan (mặc định khi học)
./run.sh -O phase6-perf-concurrency/01_cache_effects.cpp   # -O2 cho benchmark
./run.sh -T phase6-perf-concurrency/02_threads_sync.cpp    # ThreadSanitizer cho bài đa luồng
```

Mỗi file bài tập có:
1. **Header comment**: kiến thức cần biết, điểm khác Java, tài liệu nên đọc.
2. **Các `// TODO`**: hàm/class bạn phải cài đặt (stub trả về giá trị sai để file vẫn compile).
3. **`main()` chứa test**: `CHECK`, `CHECK_EQ`, `CHECK_NEAR` (từ `include/test.h`). Làm tới khi thấy `[ALL PASSED]`.
4. Một số chỗ là **QUIZ** (trả lời bằng comment) hoặc **benchmark** (ghi nhận xét con số đo được).

Quy tắc khi làm bài:
- **Luôn chạy chế độ debug (sanitizer) trước.** Pass test mà ASan/UBSan còn báo lỗi = chưa xong.
- Không xem lời giải trước khi tự làm ít nhất 30 phút. Tra **cppreference.com** thoải mái — đó là kỹ năng.
- Sau mỗi bài, tự hỏi: *"Code này có copy thừa không? Có UB không? Có cấp phát không cần thiết không?"*
- Commit lên git sau mỗi bài (`git init` trong thư mục này) để theo dõi tiến độ.

Môi trường: macOS + Apple clang (đã kiểm tra với clang 21, `-std=c++20`). File `include/bits/stdc++.h`
giả lập header của GCC để bạn viết `#include <bits/stdc++.h>` giống trên LeetCode.
Muốn dùng GCC thật: `brew install gcc` rồi `CXX=g++-15 ./run.sh file.cpp` (đổi số phiên bản theo bản cài).

---

## 1. Lộ trình tổng quan

| Phase | Chủ đề | Thời gian* | Kết quả đầu ra |
|---|---|---|---|
| 1 | Cú pháp & mô hình bộ nhớ cơ bản | 1 tuần | Đọc/viết C++ không vấp, hiểu pointer/reference/UB |
| 2 | STL cho LeetCode | 1–1.5 tuần | Dùng thành thạo container + algorithm |
| 3 | Pattern LeetCode bằng C++ | 2 tuần | **Mốc 1: tự tin làm LeetCode bằng C++** |
| 4 | Modern C++ (RAII, move, templates) | 2 tuần | Viết C++ "chuẩn hiện đại", trả lời được câu hỏi ngôn ngữ cơ bản |
| 5 | Advanced (variadic, concepts, CRTP, tự viết smart ptr/vector) | 2 tuần | Pass vòng "C++ knowledge" của quant dev |
| 6 | Performance & Concurrency | 3 tuần | Hiểu cache, atomics, lock-free — trái tim của HFT |
| 7 | Quant projects (order book, feed parser, ...) | 3–4 tuần | **Mốc 2: có project để kể trong phỏng vấn quant dev** |
| 8 | CUDA | 3–4 tuần | **Mốc 3: nền tảng GPU programming** |

\* Ước tính với ~10–15 giờ/tuần. Tổng ~4–5 tháng. Phase 1–3 là đủ cho mục tiêu LeetCode;
song song từ phase 4 trở đi, **tiếp tục giải 3–5 bài LeetCode/tuần bằng C++** để giữ tay.

```
Phase 1 ─► Phase 2 ─► Phase 3 ══► [Mốc 1: LeetCode bằng C++]
                                    │
                                    ▼
                      Phase 4 ─► Phase 5 ─► Phase 6 ─► Phase 7 ══► [Mốc 2: Quant Dev]
                                                 │
                                                 └──────► Phase 8 ══► [Mốc 3: GPU/CUDA]
```

---

## 2. Chi tiết từng phase

### Phase 1 — Basics (`phase1-basics/`)

**Mục tiêu:** chuyển mô hình tư duy từ Java (mọi thứ là reference, có GC) sang C++ (mọi thứ là value, bạn quản lý lifetime).

| File | Nội dung |
|---|---|
| `01_types_io.cpp` | Kiểu số, overflow là UB, `size_t` unsigned, `char` arithmetic, `cin/cout`, `istringstream` |
| `02_pointers_references.cpp` | `T&` vs `T*`, `const` đúng chỗ, pointer arithmetic, quy tắc truyền tham số |
| `03_functions.cpp` | Overload, default args, function pointer, `static` local, `pair`/`tuple` + structured bindings, `from_chars` |
| `04_arrays_strings.cpp` | C array vs `std::array` vs `vector`, `std::string` mutable, `string_view`, `<cctype>` |
| `05_classes.cpp` | struct/class, initializer list, `const` method, operator overloading, `<=>`, virtual, abstract class |
| `06_find_the_bugs.cpp` | **13 bug UB kinh điển** — dangling ref, out-of-bounds, iterator invalidation, overflow... |

**Đọc:** [learncpp.com](https://www.learncpp.com) chương 1–15 (đọc lướt phần đã biết từ Java, đọc kỹ chương 12 về reference/pointer).

**Xong khi:** pass hết 6 file; giải thích được vì sao mỗi bug ở bài 06 là UB.

---

### Phase 2 — STL (`phase2-stl/`)

| File | Nội dung |
|---|---|
| `01_vector.cpp` | Khởi tạo, 2D, `reserve` vs `resize`, erase-remove, `rotate`, bitmask subsets |
| `02_hash_containers.cpp` | `unordered_map/set`, bẫy `operator[]`, custom hash cho `pair`, RandomizedSet |
| `03_ordered_containers.cpp` | `map/set/multiset` ≈ TreeMap, `lower_bound`/`upper_bound`, floor/ceiling, sliding median |
| `04_stack_queue_heap.cpp` | `priority_queue` (max-heap mặc định!), comparator lambda, monotonic stack/deque |
| `05_algorithms.cpp` | `sort` + comparator, `lower_bound`, `nth_element`, `next_permutation`, `accumulate` bẫy kiểu, `ranges` |
| `06_lambdas_iterators.cpp` | Lambda capture, lambda đệ quy cho DFS, `std::function`, iterator, generic function |

**Đọc:** cppreference trang [Containers library](https://en.cppreference.com/w/cpp/container) và [Algorithms library](https://en.cppreference.com/w/cpp/algorithm) — lướt toàn bộ danh sách hàm một lần.

**LeetCode song song:** chọn ~20 bài Easy/Medium bạn đã làm bằng Java, viết lại bằng C++ **không nhìn code cũ**.

---

### Phase 3 — LeetCode patterns (`phase3-leetcode/`)

| File | Nội dung |
|---|---|
| `01_linked_list.cpp` | `ListNode*`, dummy node trên stack, reverse/merge/k-group, quản lý delete |
| `02_trees.cpp` | `TreeNode*`, BFS với `queue`, validate BST với biên `INT_MIN/MAX`, serialize/deserialize |
| `03_graphs.cpp` | DSU class, Dijkstra với `priority_queue<pair>` + `greater<>`, Kahn topo, BFS lưới, Kruskal |
| `04_dp.cpp` | DP 1D/2D, LIS O(n log n), **`bitset` subset-sum**, interval DP, stock DP, bitmask TSP |
| `05_design.cpp` | **LRU (`list` + `splice`)**, Trie (`unique_ptr` vs pool), MinStack, TimeMap, LFU |
| `06_range_queries_bits.cpp` | Fenwick & Segment tree dạng template, coordinate compression, bit tricks C++20 `<bit>` |

**🎯 Mốc 1 — Bộ 75 bài luyện bằng C++:** làm lại [Blind 75](https://leetcode.com/discuss/general-discussion/460599/blind-75-leetcode-questions) hoặc [NeetCode 150](https://neetcode.io/practice) bằng C++, đặt mục tiêu thời gian như khi dùng Java.
Khi code C++ của bạn **không chậm hơn** khi viết Java → xong mục tiêu 1.

**Mẹo C++ cho LeetCode** (xem thêm mục 4):
- `ios::sync_with_stdio(false); cin.tie(nullptr);` cho bài tự đọc input.
- Truyền `vector` bằng `const&` hoặc `&` — quên `&` là copy cả mảng mỗi lần đệ quy → TLE.
- `1LL * a * b`, `0LL` cho `accumulate`, `1LL << k`.
- `(int)v.size() - 1` thay vì `v.size() - 1`.
- Mảng memo lớn: dùng `vector` hoặc biến `static`/global (stack ~8MB).

---

### Phase 4 — Modern C++ (`phase4-modern/`)

| File | Nội dung |
|---|---|
| `01_raii_smart_pointers.cpp` | RAII, `ScopeGuard`, `unique_ptr` ownership, `shared_ptr`/`weak_ptr` cycle, custom deleter |
| `02_rule_of_five.cpp` | Tự viết `IntVec`: copy/move ctor & assignment, copy-and-swap, Rule of 0 |
| `03_move_semantics.cpp` | Đếm copy/move: `noexcept`, sink parameter, NRVO, `make_move_iterator` |
| `04_templates.cpp` | Function/class template, non-type param (`RingBuffer<T,N>`), specialization, `if constexpr`, compile-time matrix size |
| `05_optional_variant.cpp` | `optional`, `variant` + `visit` + overloaded, `string_view`, `from_chars`, **giá fixed-point** |
| `06_oop_internals.cpp` | vtable, virtual destructor, slicing, `sizeof`/padding/alignment, `final` |

**Đọc:** *Effective Modern C++* (Scott Meyers) — Item 1–30 là bắt buộc. *A Tour of C++* (Stroustrup, 3rd ed.) để có bức tranh tổng.

---

### Phase 5 — Advanced (`phase5-advanced/`)

| File | Nội dung |
|---|---|
| `01_variadic_forwarding.cpp` | Variadic templates, fold expressions, perfect forwarding, `decltype(auto)`, `std::apply` |
| `02_concepts_traits.cpp` | Tự viết type traits, C++20 concepts, đọc hiểu SFINAE/`enable_if` |
| `03_crtp_static_polymorphism.cpp` | CRTP vs virtual (có benchmark), mixin, per-class counter |
| `04_constexpr.cpp` | `constexpr`/`consteval`, bảng tra lúc compile, switch trên string bằng hash |
| `05_implement_smart_pointers.cpp` | **Tự viết `UniquePtr` & `SharedPtr`** (refcount atomic) — câu phỏng vấn kinh điển |
| `06_implement_vector.cpp` | **Capstone:** `Vector<T>` với raw memory, placement new, `move_if_noexcept`, self-referencing `emplace_back` |

**Đọc:** *C++ Templates: The Complete Guide* (Vandevoorde, Josuttis, Gregor) — chương 1–11 + chương về concepts. CppCon "Back to Basics" track (YouTube) — xem các bài về move semantics, templates, smart pointers.

---

### Phase 6 — Performance & Concurrency (`phase6-perf-concurrency/`)

Đây là phase **quan trọng nhất cho quant dev**. Hầu hết vòng phỏng vấn kỹ thuật ở HFT xoáy vào đây.

| File | Nội dung |
|---|---|
| `01_cache_effects.cpp` | Row vs column major, AoS vs SoA, branch prediction, `list` vs `vector`, pointer chasing qua L1/L2/L3/RAM |
| `02_threads_sync.cpp` | `thread`, `mutex`, `condition_variable`, BlockingQueue, deadlock-free transfer, `async`/`future` |
| `03_atomics_memory_order.cpp` | `atomic`, acquire/release, SpinLock, CAS loop, **false sharing** benchmark |
| `04_spsc_ring_buffer.cpp` | **Lock-free SPSC queue** — cấu trúc dữ liệu biểu tượng của HFT |
| `05_thread_pool.cpp` | Thread pool với `packaged_task`, `future`, truyền exception |
| `06_memory_pool.cpp` | Object pool / intrusive free list — không malloc trên hot path |

**Đọc/xem (bắt buộc):**
- *C++ Concurrency in Action* (Anthony Williams, 2nd ed.) — chương 1–7.
- Herb Sutter — *atomic<> Weapons* (2 phần, YouTube).
- Carl Cook — *When a Microsecond Is an Eternity* (CppCon 2017).
- David Gross — *Trading at light speed* (Meeting C++ 2022) / *When Nanoseconds Matter* (CppCon 2024).
- Ulrich Drepper — *What Every Programmer Should Know About Memory*.
- Fedor Pikus — *The Art of Writing Efficient Programs* (sách).

**Công cụ:** [Compiler Explorer (godbolt.org)](https://godbolt.org) để xem assembly; `perf` (Linux), Instruments (macOS); Google Benchmark.

---

### Phase 7 — Quant projects (`phase7-quant-projects/`)

| File | Nội dung |
|---|---|
| `01_order_book.cpp` | **Limit order book + matching engine** (price-time priority, cancel, modify). Có `NaiveBook` tham chiếu + fuzz test + benchmark |
| `02_feed_parser.cpp` | Parser binary big-endian kiểu ITCH (memcpy, bswap, streaming, zero-copy) + CSV parser nhanh |
| `03_rolling_stats.cpp` | Rolling mean/variance ổn định số học, EMA, Welford, rolling max, VWAP — không cấp phát |
| `04_latency_histogram.cpp` | HdrHistogram-style percentile, đo tail latency (p99.9) của malloc, map, unordered_map |
| `05_capstone_trading_pipeline.cpp` | **Project mở:** feed → SPSC → parser → order book → strategy, tổ chức bằng CMake, đo tick-to-trade |

**🎯 Mốc 2:** hoàn thành 01–04 và capstone, đưa capstone lên GitHub với README có **số đo trước/sau từng tối ưu**.
Đây là thứ bạn kể trong phỏng vấn: *"Tôi giảm add_limit từ 400ns xuống 60ns bằng cách ..."*.

---

### Phase 8 — CUDA (`phase8-cuda/`)

Xem `phase8-cuda/README.md` (chạy trên Google Colab vì Mac không có GPU NVIDIA).

| File | Nội dung |
|---|---|
| `01_vector_add.cu` | Kernel đầu tiên, host/device memory, grid-stride loop, bandwidth, pinned/unified memory |
| `02_reduction.cu` | 5 phiên bản reduction: atomic → shared → sequential → multi-element → warp shuffle |
| `03_matmul.cu` | Naive → tiled shared memory → so với cuBLAS |
| `04_scan_histogram.cu` | Histogram privatization, Blelloch scan nhiều cấp |
| `05_monte_carlo_option.cu` | Định giá option bằng Monte Carlo + cuRAND — giao điểm quant × GPU |

**Đọc:** *Programming Massively Parallel Processors* (4th ed.), CUDA C++ Programming Guide, GPU MODE lectures.

---

## 3. Java → C++ cheat sheet

| Java | C++ | Ghi chú |
|---|---|---|
| `int[] a = new int[n];` | `vector<int> a(n);` | Tự zero-init. `new int[n]` trần thì KHÔNG |
| `ArrayList<Integer>` | `vector<int>` | Không boxing |
| `HashMap<K,V>` | `unordered_map<K,V>` | `m[k]` **chèn** nếu chưa có |
| `TreeMap<K,V>` | `map<K,V>` | `lower_bound` = ceiling, `upper_bound` = higher |
| `HashSet` / `TreeSet` | `unordered_set` / `set` | `multiset` khi cần trùng |
| `PriorityQueue<Integer>` (min) | `priority_queue<int, vector<int>, greater<int>>` | Mặc định C++ là **max**-heap |
| `ArrayDeque` | `deque` / `stack` / `queue` | `pop()` trả về `void` |
| `LinkedList` | `list` | Hiếm khi dùng (cache-unfriendly), trừ LRU |
| `String` (immutable) | `string` (mutable) | `==` so nội dung; `substr(pos, len)` |
| `StringBuilder` | `string` + `+=` hoặc `ostringstream` | |
| `Integer.MAX_VALUE` | `INT_MAX`, `numeric_limits<int>::max()` | |
| `long` | `long long` / `int64_t` | `long` chỉ 32-bit trên Windows |
| `Arrays.sort(a, (x,y)->...)` | `sort(a.begin(), a.end(), [](auto& x, auto& y){ return ...; })` | Comparator trả về **bool** `<`, không phải int |
| `Collections.reverse` | `reverse(v.begin(), v.end())` | |
| `Arrays.fill` | `fill(...)` / `vector<int>(n, x)` | |
| `Math.max(a, b)` | `max(a, b)` | Cùng kiểu! `max(1, 2LL)` lỗi compile |
| `null` | `nullptr` | Chỉ với pointer |
| `final` | `const` / `constexpr` | `const` lan rộng hơn nhiều |
| `interface` | abstract class (pure virtual) / concept | |
| `equals`/`hashCode` | `operator==` / specialize `std::hash` | |
| `Comparable` | `operator<` hoặc `operator<=>` | |
| `try-with-resources` | RAII (destructor) | Luôn luôn |
| `synchronized` | `mutex` + `lock_guard` | |
| `AtomicInteger` | `atomic<int>` | Có memory order |
| `Optional<T>` | `optional<T>` | Không cấp phát |
| GC | RAII + `unique_ptr`/`shared_ptr` | |

---

## 4. Bẫy C++ hay gặp khi làm LeetCode

1. `v.size() - 1` khi `v` rỗng → số khổng lồ (unsigned). Dùng `(int)v.size()`.
2. `int` overflow là UB, không wrap. `1LL * a * b`.
3. Quên `&` khi truyền `vector` vào hàm đệ quy → copy O(n) mỗi lần → TLE/MLE.
4. `for (auto x : v)` copy từng phần tử; muốn sửa dùng `auto&`; chỉ đọc object lớn dùng `const auto&`.
5. `map[key]` trong hàm `const` không compile; trong hàm thường thì **chèn** key.
6. Sửa container khi đang duyệt bằng iterator (`push_back`, `erase`) → iterator invalidation.
7. Comparator dùng `<=` → vi phạm strict weak ordering → UB, có thể crash.
8. `priority_queue` comparator ngược với trực giác: `greater<>` → min-heap.
9. `accumulate(v.begin(), v.end(), 0)` → tổng tính bằng `int`.
10. `abs(INT_MIN)` UB. `-x` với `x = INT_MIN` UB.
11. `string s = 'a' + "bc";` → pointer arithmetic, không phải nối chuỗi.
12. Biến local chưa khởi tạo chứa rác: `int cnt;` → luôn `int cnt = 0;`.
13. `std::max`/`min` trả về **reference** — `const int& m = max(a+1, b);` dangling.
14. Bỏ `using namespace std;` trong code production (trùng tên như `std::ratio`, `std::count`...).

---

## 5. Chuẩn bị phỏng vấn

### Quant Dev / HFT (C++)

**Các công ty tuyển C++ nhiều:** Optiver, IMC, Hudson River Trading, Jump Trading, Citadel Securities, Tower Research,
DRW, SIG, Flow Traders, Squarepoint, XTX, Virtu, Akuna, Maven, Qube. Ở châu Á: văn phòng Singapore / Hong Kong / Sydney / Shanghai
của các công ty trên. (Jane Street dùng OCaml.)

**Vòng phỏng vấn thường gặp:**
1. **Online assessment:** LeetCode Medium/Hard (đã có lợi thế) + đôi khi câu xác suất/toán.
2. **C++ knowledge:** vtable, virtual destructor, move semantics, Rule of 5, smart pointers, `const`, templates, UB, `inline`, `static`, ODR, `volatile` vs `atomic`, exception safety.
3. **Implement:** `shared_ptr`, `vector`, `unordered_map`, LRU, SPSC queue, thread-safe queue, **order book**.
4. **Low-latency / systems:** cache line, false sharing, branch prediction, memory ordering, `std::map` vs flat array, tránh allocation, kernel bypass (biết khái niệm), TCP vs UDP multicast, NUMA, CPU pinning.
5. **Linux & networking:** process vs thread, syscall cost, page fault, `epoll`, sockets.
6. **System design:** thiết kế matching engine / market data handler / risk check.

**Tài liệu phỏng vấn thêm:**
- *Heard on the Street* / *A Practical Guide to Quantitative Finance Interviews* (Xinfeng Zhou) — cho vòng xác suất/brainteaser.
- *Computer Systems: A Programmer's Perspective* (CS:APP) — chương 1–3, 5, 6, 9, 12.
- Học Linux syscalls cơ bản, `perf`, `gdb`.

### GPU / CUDA Dev

**Nơi tuyển:** NVIDIA, AMD, các AI lab (Anthropic, OpenAI, Google DeepMind...), công ty AI infra, và các quant firm có team GPU (cho ML/simulation).

**Kiến thức:** CUDA memory hierarchy, occupancy, coalescing, bank conflicts, warp-level primitives, streams & concurrency,
profiling bằng Nsight, cuBLAS/cuDNN/CUTLASS, Triton; với AI infra: FlashAttention, quantization, kernel fusion.

---

## 6. Tài liệu tổng hợp

**Sách (theo thứ tự đọc):**
1. *A Tour of C++* — Bjarne Stroustrup (3rd ed.)
2. *Effective Modern C++* — Scott Meyers
3. *C++ Concurrency in Action* — Anthony Williams (2nd ed.)
4. *C++ Templates: The Complete Guide* — Vandevoorde, Josuttis, Gregor (2nd ed.)
5. *The Art of Writing Efficient Programs* — Fedor Pikus
6. *Programming Massively Parallel Processors* — Hwu, Kirk, El Hajj (4th ed.)
7. *C++ Move Semantics: The Complete Guide* — Nicolai Josuttis (tuỳ chọn)

**Website:** learncpp.com · cppreference.com · godbolt.org · quick-bench.com · isocpp.org/faq · C++ Core Guidelines

**YouTube:** CppCon "Back to Basics" playlist · CppCon/Meeting C++ các talk về low latency · GPU MODE

---

## 7. Theo dõi tiến độ

- [ ] **Phase 1** — 01 · 02 · 03 · 04 · 05 · 06
- [ ] **Phase 2** — 01 · 02 · 03 · 04 · 05 · 06 · 20 bài LeetCode viết lại bằng C++
- [ ] **Phase 3** — 01 · 02 · 03 · 04 · 05 · 06 · Blind 75 / NeetCode 150 bằng C++ → **Mốc 1**
- [ ] **Phase 4** — 01 · 02 · 03 · 04 · 05 · 06 · Effective Modern C++ Item 1–30
- [ ] **Phase 5** — 01 · 02 · 03 · 04 · 05 · 06
- [ ] **Phase 6** — 01 · 02 · 03 · 04 · 05 · 06 · C++ Concurrency in Action ch.1–7
- [ ] **Phase 7** — 01 · 02 · 03 · 04 · 05 (capstone trên GitHub) → **Mốc 2**
- [ ] **Phase 8** — 01 · 02 · 03 · 04 · 05 → **Mốc 3**

**Thói quen hằng tuần:** 3–5 bài LeetCode bằng C++ · 1 talk CppCon · ghi chú "điều mới học về C++" vào một file `NOTES.md`.
