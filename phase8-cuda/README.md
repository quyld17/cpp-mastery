# Phase 8 — CUDA

Máy Mac (Apple Silicon) **không chạy được CUDA**. Các lựa chọn:

| Lựa chọn | Chi phí | Ghi chú |
|---|---|---|
| **Google Colab** (khuyên dùng để bắt đầu) | Free (T4) | Runtime → Change runtime type → T4 GPU |
| Kaggle Notebooks | Free (T4 x2 / P100, ~30h/tuần) | Tương tự Colab |
| vast.ai / RunPod / Lambda | ~$0.2–2/giờ | Có SSH, dùng được `ncu`/`nsys` đầy đủ |
| Máy Linux/Windows có card NVIDIA | — | Cài CUDA Toolkit |

## Chạy trên Colab

```python
# Cell 1: upload thư mục phase8-cuda (hoặc git clone repo của bạn)
!nvidia-smi
!nvcc --version
```

```python
# Cell 2
%cd /content/phase8-cuda
!nvcc -O3 -std=c++17 -arch=sm_75 01_vector_add.cu -o vadd && ./vadd
!nvcc -O3 -std=c++17 -arch=sm_75 03_matmul.cu -o matmul -lcublas && ./matmul
```

`-arch=sm_75` cho T4; P100 là `sm_60`, A100 `sm_80`, H100 `sm_90`.

Bạn cũng có thể viết code trực tiếp trong notebook bằng `%%writefile kernel.cu` rồi `!nvcc kernel.cu`.

## Thứ tự học

| Bài | Nội dung | Khái niệm chính |
|---|---|---|
| 01 | Vector add, SAXPY | host/device memory, kernel launch, grid-stride loop, bandwidth, pinned & unified memory |
| 02 | Reduction (5 phiên bản) | shared memory, `__syncthreads`, warp divergence, bank conflict, warp shuffle, CUB |
| 03 | Matrix multiply | tiling, coalescing, occupancy, register tiling, so với cuBLAS |
| 04 | Histogram & Scan | atomics, privatization, Blelloch scan, thuật toán nhiều cấp, Thrust |
| 05 | Monte Carlo option pricing | cuRAND, variance reduction, ứng dụng quant |

## Tài liệu

- **Programming Massively Parallel Processors** (Hwu, Kirk, El Hajj, 4th ed.) — sách giáo khoa chuẩn.
- CUDA C++ Programming Guide + CUDA C++ Best Practices Guide (docs.nvidia.com).
- Mark Harris — *Optimizing Parallel Reduction in CUDA*.
- Simon Boehm — *How to Optimize a CUDA Matmul Kernel for cuBLAS-like Performance*.
- GPU MODE (YouTube lectures + Discord) — cộng đồng rất mạnh về CUDA/Triton.
- Sau khi vững: Triton, CUTLASS/CuTe, FlashAttention paper (nếu hướng AI infra).

## Profiling

```bash
nsys profile --stats=true ./matmul        # timeline: memcpy vs kernel
ncu --set full -o report ./matmul         # chi tiết từng kernel (Colab có thể chặn quyền perf counters)
```
