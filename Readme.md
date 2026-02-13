# VecIntrinBench

VecIntrinBench is a c++ benchmark designed for migrating intrinsic code to the RISC-V Vector. It contains 223 test cases from high-performance libraries written by community experts, covering intrinsic code for RISC-V Vector and Arm Neon architectures.

## Component
```bash
├── 3rdparty
├── Readme.md
├── CMakeLists.txt
├── license
├── src                 # Test case implementations, including scalar, RISC-V Vector Intrinsic, and ARM Neon Intrinsic versions
│   ├── arm
│   ├── riscv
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

1. [NCNN](https://github.com/Tencent/ncnn), 39 cases

    `absval`, `batchnorm`, `bias`, `clip`, `dropout`, `eltwise`, `flatten`, `gelu`, `hardsigmoid`, `hardswish`, `innerproduct`, `instancenorm`, `layernorm`, `mish`, `packing`, `pooling`, `prelu`, `relu`, `selu`, `sigmoid`, `softmax`, `swish`, `tanh`, `unaryop_abs`, `unaryop_ceil`, `unaryop_cos`, `unaryop_exp`, `unaryop_floor`, `unaryop_log10`, `unaryop_log`, `unaryop_neg`, `unaryop_reciprocal`, `unaryop_round`, `unaryop_rsqrt`, `unaryop_sin`, `unaryop_sqrt`, `unaryop_square`, `unaryop_tanh`, `unaryop_trunc`

1. [OpenCV](https://github.com/opencv/opencv), 11 cases. 

    `atan`, `cvtBGRtoBGR`, `cvtBGRtoBGR5x5`, `cvtBGRtoGray`, `cvtBGRtohsv`, `cvtBGRtoyuv`, `cvtGraytoBGR`, `magnitude`, `merge`, `morph`, `split`

1. [Libjpeg-Turbo](https://github.com/libjpeg-turbo/libjpeg-turbo), 17 cases.

    `convsamp`, `fdct_ifast`, `fdct_islow`, `h2v1_downsample`, `h2v1_fancy_upsample`, `h2v1_merged_upsample`, `h2v1_upsample`, `h2v2_downsample`, `h2v2_fancy_upsample`, `h2v2_merged_upsample`, `h2v2_upsample`, `idct_ifast`, `idct_islow`, `quantize`, `rgb_gray_convert`, `rgb_ycc_convert`, `ycc_rgb_convert`

1. [volk](https://github.com/gnuradio/volk), 116 cases.

    `16i_32fc_dot_prod_32fc`, `16ic_convert_32fc`, `16ic_deinterleave_16i_x2`, `16ic_deinterleave_real_16i`, `16ic_deinterleave_real_8i`, `16ic_magnitude_16i`, `16i_convert_8i`, `16ic_s32f_deinterleave_32f_x2`, `16ic_s32f_deinterleave_real_32f`, `16ic_s32f_magnitude_32f`, `16ic_x2_dot_prod_16ic`, `16ic_x2_multiply_16ic`, `16i_s32f_convert_32f`, `16i_x2_add_saturated_16i`, `16u_byteswap`, `16u_x2_add_saturated_16u`, `32f_64f_add_64f`, `32f_64f_multiply_64f`, `32f_accumulator_s32f`, `32f_atan_32f`, `32f_binary_slicer_32i`, `32f_binary_slicer_8i`, `32fc_32f_add_32fc`, `32fc_32f_dot_prod_32fc`, `32fc_32f_multiply_32fc`, `32fc_accumulator_s32fc`, `32fc_conjugate_32fc`, `32fc_convert_16ic`, `32fc_deinterleave_32f_x2`, `32fc_deinterleave_64f_x2`, `32fc_deinterleave_imag_32f`, `32fc_deinterleave_real_32f`, `32fc_deinterleave_real_64f`, `32fc_index_max_16u`, `32fc_index_max_32u`, `32fc_index_min_16u`, `32fc_index_min_32u`, `32fc_magnitude_32f`, `32fc_magnitude_squared_32f`, `32f_convert_64f`, `32f_cos_32f`, `32fc_s32f_atan2_32f`, `32fc_s32fc_x2_rotator2_32fc`, `32fc_s32f_deinterleave_real_16i`, `32fc_s32f_magnitude_16i`, `32fc_x2_add_32fc`, `32fc_x2_conjugate_dot_prod_32fc`, `32fc_x2_divide_32fc`, `32fc_x2_dot_prod_32fc`, `32fc_x2_multiply_32fc`, `32fc_x2_multiply_conjugate_32fc`, `32fc_x2_s32fc_multiply_conjugate_add2_32fc`, `32fc_x2_s32f_square_dist_scalar_mult_32f`, `32fc_x2_square_dist_32f`, `32f_exp_32f`, `32f_expfast_32f`, `32f_index_max_16u`, `32f_index_max_32u`, `32f_index_min_16u`, `32f_index_min_32u`, `32f_invsqrt_32f`, `32f_log2_32f`, `32f_reciprocal_32f`, `32f_s32f_32f_fm_detect_32f`, `32f_s32f_add_32f`, `32f_s32f_calc_spectral_noise_floor_32f`, `32f_s32f_convert_16i`, `32f_s32f_convert_32i`, `32f_s32f_convert_8i`, `32f_s32f_multiply_32f`, `32f_s32f_normalize`, `32f_s32f_s32f_mod_range_32f`, `32f_s32f_stddev_32f`, `32f_s32f_x2_clamp_32f`, `32f_s32f_x2_convert_8u`, `32f_sin_32f`, `32f_sqrt_32f`, `32f_stddev_and_mean_32f_x2`, `32f_tan_32f`, `32f_tanh_32f`, `32f_x2_add_32f`, `32f_x2_divide_32f`, `32f_x2_interleave_32fc`, `32f_x2_max_32f`, `32f_x2_min_32f`, `32f_x2_multiply_32f`, `32f_x2_pow_32f`, `32f_x2_s32f_interleave_16ic`, `32f_x2_subtract_32f`, `32f_x3_sum_of_poly_32f`, `32i_s32f_convert_32f`, `32i_x2_and_32i`, `32i_x2_or_32i`, `32u_byteswap`, `32u_popcnt`, `32u_reverse_32u`, `64f_convert_32f`, `64f_x2_add_64f`, `64f_x2_dot_prod_64f`, `64f_x2_max_64f`, `64f_x2_min_64f`, `64f_x2_multiply_64f`, `64u_byteswap`, `64u_popcnt`, `8ic_deinterleave_16i_x2`, `8ic_deinterleave_real_16i`, `8ic_deinterleave_real_8i`, `8i_convert_16i`, `8ic_s32f_deinterleave_32f_x2`, `8ic_s32f_deinterleave_real_32f`, `8ic_x2_multiply_conjugate_16ic`, `8ic_x2_s32f_multiply_conjugate_32fc`, `8i_s32f_convert_32f`, `8i_x2_add_saturated_8i`, `8u_x2_add_saturated_8u`, `8u_x4_conv_k7_r2_8u`, 

1. [llama.cpp](https://github.com/ggml-org/llama.cpp), 7 cases.

    `ggml_vec_dot_q4_1_q8_1`, `ggml_vec_dot_q5_0_q8_0`, `ggml_vec_dot_q5_1_q8_1`, `ggml_vec_dot_q5_K_q8_K`, `ggml_vec_dot_q8_0_q8_0`, `quantize_row_q8_0`, `quantize_row_q8_1`

1. [simdutf](https://github.com/simdutf/simdutf), 17 cases.

    `convert_latin1_to_utf16`, `convert_latin1_to_utf32`, `convert_latin1_to_utf8`, `convert_utf16_to_latin1`, `convert_utf16_to_utf32`, `convert_utf16_to_utf8`, `convert_utf32_to_latin1`, `convert_utf32_to_utf16`, `convert_utf32_to_utf8`, `convert_utf8_to_latin1`, `convert_utf8_to_utf16`, `convert_utf8_to_utf32`, `find_char16`, `find_char`, `utf8_length_from_latin1`, `utf8_length_from_utf16le`, `validate_utf32_with_errors`

1. [knowhere](https://github.com/zilliztech/knowhere), 7 cases.

    `fvec_inner_product`, `fvec_L1`, `fvec_L2sqr`, `fvec_Linf`, `fvec_madd_and_argmin`, `fvec_madd`, `fvec_norm_L2sqr`

1. [jpeg-quantsmooth](https://github.com/ilyakurdyukov/jpeg-quantsmooth), 2 cases.

    `quantsmooth_fdct_clamp`, `quantsmooth_predict`

1. [zlib-ng](https://github.com/zlib-ng/zlib-ng), 3 cases.

    `zlib_adler32`, `zlib_compare256`, `zlib_slide_hash`

1. [libpng](https://github.com/pnggroup/libpng), 4 cases.

    `filter_avg4`, `filter_paeth4`, `filter_sub4`, `filter_up`

Note:

For code migration usage, comments in the source code have been removed, but all files still follow the license of their code repository, see `license/`

### Contribution

For new test cases, add the following files:

1. Add test case implementations for scalar, RISC-V Vector Intrinsic, and ARM Neon Intrinsic in `src` (ensure consistent function declaration).

2. Add functional tests in `test`.

3. Add performance tests in `perf`.

## Build

``` bash
git submodule update --init --recursive
cmake -G Ninja -B build-native-rv . -DCMAKE_BUILD_TYPE=Release -DCMAKE_TOOLCHAIN_FILE=toolchain/riscv.cmake -DBUILD_VERSION=native
cmake -G Ninja -B build-scalar-rv . -DCMAKE_BUILD_TYPE=Release -DCMAKE_TOOLCHAIN_FILE=toolchain/riscv.cmake -DBUILD_VERSION=scalar

cmake -G Ninja -B build-native-aarch64 . -DCMAKE_BUILD_TYPE=Release -DCMAKE_TOOLCHAIN_FILE=toolchain/aarch64.cmake -DBUILD_VERSION=native
cmake -G Ninja -B build-scalar-aarch64 . -DCMAKE_BUILD_TYPE=Release -DCMAKE_TOOLCHAIN_FILE=toolchain/aarch64.cmake -DBUILD_VERSION=scalar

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