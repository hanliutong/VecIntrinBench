# VecIntrinBench

VecIntrinBench is a c++ benchmark designed for migrating intrinsic code to the RISC-V Vector. It contains 50 test cases from high-performance libraries written by community experts, covering intrinsic code for RISC-V, Arm, and x86(partially) architectures.

## Component
```bash
├── 3rdparty
├── Readme.md
├── CMakeLists.txt
├── license
├── src                 # Test case implementations, including scalar, RISC-V Vector Intrinsic, and ARM Neon Intrinsic versions
│   ├── arm
│   ├── riscv
│   ├── x86
│   ├── custom
│   └── scalar
├── test                # Functional testing of test cases
├── perf                # Performance testing of test cases
├── toolchain           # CMake configuration for cross-compilation
├── report.py           # Script for report test result
├── run.py              # Scripts used to trigger tests
├── vecIntinPerf.cpp    # Performance testing powered by Google Benchmark
└── vecIntinTest.cpp    # Functional testing powered by Google Test
```

### Cases source from:

1. [NCNN](https://github.com/Tencent/ncnn):

    `absval`, `batchnorm`, `bias`, `clip`, `dropout`, `eltwise`, `flatten`, `innerproduct`, `instancenorm`, `mish`, `packing`, `pooling`, `prelu`, `softmax`, `gelu`, `hardsigmoid`, `hardswish`, `relu`, `selu`, `sigmoid`, `swish`, `tanh`

1. [OpenCV](https://github.com/opencv/opencv)

    `atan`, `cvtBGRtoBGR`, `cvtBGRtoBGR5x5`, `cvtBGRtoGray`, `cvtBGRtohsv`, `cvtBGRtoyuv`, `cvtGraytoBGR`, `magnitude`, `merge`, `morph`, `split`

1. [Libjpeg-Turbo](https://github.com/libjpeg-turbo/libjpeg-turbo)

    `convsamp`, `fdct_ifast`, `fdct_islow`, `h2v1_downsample`, `h2v1_fancy_upsample`, `h2v1_merged_upsample`, `h2v1_upsample`, `h2v2_downsample`, `h2v2_fancy_upsample`, `h2v2_merged_upsample`, `h2v2_upsample`, `idct_ifast`, `idct_islow`, `quantize`, `rgb_gray_convert`, `rgb_ycc_convert`, `ycc_rgb_convert`

Note:

For code migration usage, comments in the source code have been removed, but all files still follow the license of their code repository, see `license/`

### Contribution

For new test cases, add the following files:

1. Add test case implementations for scalar, x86 SSE/AVX Intrinsic, RISC-V Vector Intrinsic, and ARM Neon Intrinsic in `src` (ensure consistent function declaration).

2. Add functional tests in `test`.

3. Add performance tests in `perf`.

## Build

``` bash
git submodule update --init --recursive
cmake -G Ninja -B build-native-rv . -DCMAKE_BUILD_TYPE=Release -DCMAKE_TOOLCHAIN_FILE=toolchain/riscv.cmake -DBUILD_VERSION=native
cmake -G Ninja -B build-scalar-rv . -DCMAKE_BUILD_TYPE=Release -DCMAKE_TOOLCHAIN_FILE=toolchain/riscv.cmake -DBUILD_VERSION=scalar

cmake -G Ninja -B build-native-aarch64 . -DCMAKE_BUILD_TYPE=Release -DCMAKE_TOOLCHAIN_FILE=toolchain/aarch64.cmake -DBUILD_VERSION=native
cmake -G Ninja -B build-scalar-aarch64 . -DCMAKE_BUILD_TYPE=Release -DCMAKE_TOOLCHAIN_FILE=toolchain/aarch64.cmake -DBUILD_VERSION=scalar

cmake -G Ninja -B build-native-sse . -DCMAKE_BUILD_TYPE=Release -DBUILD_VERSION=native -DTARGET_ARCH=sse
cmake -G Ninja -B build-native-avx2 . -DCMAKE_BUILD_TYPE=Release -DBUILD_VERSION=native -DTARGET_ARCH=avx2
cmake -G Ninja -B build-native-avx512 . -DCMAKE_BUILD_TYPE=Release -DBUILD_VERSION=native -DTARGET_ARCH=avx512
cmake -G Ninja -B build-scalar-x86 . -DCMAKE_BUILD_TYPE=Release -DBUILD_VERSION=scalar

cmake -G Ninja -B build-custom . -DCMAKE_BUILD_TYPE=Release -DCMAKE_TOOLCHAIN_FILE=toolchain/riscv.cmake -DBUILD_VERSION=custom -DCMAKE_CXX_FLAGS="-march=rv64gcv"
```

Note: Assume that there are GNU cross-compilation toolchains for RISC-V and ARM platforms in `/opt/riscv/bin` and `/opt/aarch64/bin`.
That is, the following directories exist, otherwise the bin directory should be specified via the CMake variable `TOOLCHAIN_COMPILER_LOCATION_HINT`

```bash
/opt/
├── aarch64
│   ├── aarch64-none-linux-gnu
│   ├── bin
│   │   ├── aarch64-none-linux-gnu-g++
│   │   └── aarch64-none-linux-gnu-*
│   ├── include
│   ├── lib
│   ├── lib64
│   ├── libexec
│   └── share
└── riscv
    ├── bin
    │   ├── riscv64-unknown-linux-gnu-g++
    │   └── riscv64-unknown-linux-*
    ├── etc
    ├── include
    ├── lib
    ├── libexec
    ├── riscv64-unknown-linux-gnu
    ├── share
    └── sysroot
```

## Run

Assume that the host machine can access the target device via ssh, then 

```bash
# Test on RSIC-V device
python3 ./run.py --host <DEVICE_IP> --user <DEVICE_USER_NAME> --program ./build-native-rv/perf_vecIntrin --output ./output/native-rv.json
python3 ./run.py --host <DEVICE_IP> --user <DEVICE_USER_NAME> --program ./build-scalar-rv/perf_vecIntrin --output ./output/scalar-rv.json
python3 ./run.py --host <DEVICE_IP> --user <DEVICE_USER_NAME> --program ./build-custom/perf_vecIntrin --output ./output/custom.json
python3 ./report.py output/scalar-rv.json output/native-rv.json ./output/custom.json --output result/rv.csv

python3 ./report.py output/scalar-rv.json output/native-rv.json ./output/custom.json --group --speedup-only --filter <function_name1,function_name2> --output result/rv.csv

# Test on ARM device
python3 ./run.py --host <DEVICE_IP> --user <DEVICE_USER_NAME> --program ./build-native-aarch64/perf_vecIntrin --output ./output/native-aarch64.json
python3 ./run.py --host <DEVICE_IP> --user <DEVICE_USER_NAME> --program ./build-scalar-aarch64/perf_vecIntrin --output ./output/scalar-aarch64.json
python3 ./report.py output/scalar-aarch64.json output/native-aarch64.json --output result/aarch64.csv

```
