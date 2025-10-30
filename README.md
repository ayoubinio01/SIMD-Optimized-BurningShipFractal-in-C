# Burning Ship Fractal — High-Performance Implementation

**Course:** Grundlagenpraktikum: Rechnerarchitektur (GRA)  
**Team:** Group of 3 students — Technical University of Munich (TUM)

---

## 🚀 Project Overview
This project implements the **Burning Ship fractal** and focuses on a high-performance C implementation that explores algorithmic correctness, numerical behaviour, and SIMD parallelization on x86-64 (SSE). The goal is to compute and save bitmap images (24-bit BMP recommended) of arbitrary rectangular regions of the complex plane with configurable resolution and iteration limits.

The project emphasizes **numerical accuracy**, **SIMD optimization (SSE4.2)**, and **performance benchmarking**.  
All code follows the **C11 standard**, with clean modular structure and a functional **Makefile** for compilation and benchmarking.

---

## 🔧 Implementation Summary


### Function Implementation
The main computation is encapsulated in the function:

```c
void burning_ship(float complex start, size_t width, size_t height,
                  float res, unsigned n, unsigned char* img);
```

This function:
- Computes the fractal region starting at `start` in the complex plane.  
- Iterates each pixel up to `n` times to determine divergence.  
- Maps iteration counts to colors using a smooth gradient palette.  
- Writes the results into a 24-bit RGB buffer (`img`) for BMP output.  

Memory allocation for `img` is handled in the driver program. SIMD intrinsics (SSE) are used for vectorized arithmetic in the inner loop, significantly boosting performance.

---

## ⚙️ Build System (Makefile)
The provided **Makefile** automates compilation, cleaning, and benchmarking.  
Key targets include:

```bash
make           # Compiles all source files into a binary
make clean     # Removes compiled binaries and temporary files
make bench     # Runs benchmark mode for all implemented variants
```

Compiler flags used:
```bash
gcc -O3 -march=native -Wall -Wextra -std=c11 -lm
```

The Makefile also supports building multiple implementations (`V0`, `V1`, etc.) for comparison (scalar vs SIMD).

---

## 🧠 Command-Line Interface
The program can be executed from the command line with flexible options:

```bash
./burning_ship -V1 -s -2.0,-2.0 -d 1024,1024 -r 0.003 -n 1000 -o output.bmp
```

### Supported Arguments
| Option | Description |
|--------|-------------|
| `-V<int>` | Selects implementation variant (0 = baseline C, 1 = SSE). |
| `-B<int>` | Benchmark mode, repeats the render N times and reports timing. |
| `-s<real>,<imag>` | Starting coordinate in the complex plane. |
| `-d<int>,<int>` | Output image width and height (pixels). |
| `-r<float>` | Step size per pixel (resolution). |
| `-n<int>` | Max iterations per pixel. |
| `-o<file>` | Output BMP file name. |
| `-h`, `--help` | Prints usage instructions. |

Invalid or missing parameters trigger an informative error message via `stderr`.

---

## 📊 Performance & Optimization
The SIMD implementation achieves up to **4x speedup** compared to the scalar version, leveraging **SSE4.2** intrinsics for pixel-wise parallelism.  
Benchmark results are displayed directly in the terminal when using the `-B` flag.

Performance was validated using GCC on the `lxhalle` reference system. The results confirmed both numerical stability and visual correctness between variants.

---

## 🖼️ Example Output
Example rendering of the Burning Ship fractal (cropped region near (-1.8, -0.08)):

```
./burning_ship -V1 -s -1.8,-0.08 -d 2048,2048 -r 0.001 -n 1500 -o burning_ship_zoom.bmp
```

This produces a detailed image showing the self-similar ship-like structures characteristic of the fractal.

---

## ✅ Features Implemented
- High-precision fractal iteration (float complex arithmetic).  
- Parallel SIMD vectorization (SSE4.2).  
- Configurable runtime parameters via CLI.  
- Dynamic color palette generation.  
- Performance benchmarking mode (`-B`).  
- Error handling for invalid inputs.  
- Modular, maintainable C codebase.  

---

## 📦 Usage Example
```bash
# Build the program
make

# Run default fractal
./burning_ship

# Run optimized SSE version
./burning_ship -V1 -o fractal_sse.bmp

# Benchmark performance (3 runs)
./burning_ship -B3 -V1
```

The resulting `.bmp` files are stored in the working directory or `results/` folder.

---

## 🧾 Notes
- Tested on TUM’s reference system (`lxhalle`) with GCC.  
- Compatible with Linux environments supporting SSE4.2.  
- Code validated with `valgrind` for memory safety and correctness.  

---

## 👩‍💻 Contributors
This project was collaboratively developed by a group of three students as part of the **Grundlagenpraktikum: Rechnerarchitektur** at TUM. Each member contributed to different aspects, including algorithm design, SIMD optimization, and system integration.

---
