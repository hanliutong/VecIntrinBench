#include <riscv_vector.h>
#include <cmath>

void instancenorm(float* data, int channels, int size, float* gamma_data = nullptr, float* beta_data = nullptr, bool affine = false, float eps = 0.001f)
{
    for (int q = 0; q < channels; q++)
    {
        float* ptr = data + q * size;
        float sum = 0.f;
        float sqsum = 0.f;
        vfloat32m1_t _sum = __riscv_vfmv_s_f_f32m1(0.f, __riscv_vsetvlmax_e32m1());
        vfloat32m1_t _sqsum = __riscv_vfmv_s_f_f32m1(0.f, __riscv_vsetvlmax_e32m1());
        {
            int n = size;
            float* ptr_sum = ptr;
            while (n > 0)
            {
                size_t vl = __riscv_vsetvl_e32m8(n);
                vfloat32m8_t _p = __riscv_vle32_v_f32m8(ptr_sum, vl);
                _sum = __riscv_vfredusum_vs_f32m8_f32m1(_p, _sum, vl);
                ptr_sum += vl;
                n -= vl;
            }
        }
        sum = __riscv_vfmv_f_s_f32m1_f32(_sum);
        float mean = sum / size;
        {
            int n = size;
            float* ptr_sqsum = ptr;
            while (n > 0)
            {
                size_t vl = __riscv_vsetvl_e32m8(n);
                vfloat32m8_t _p = __riscv_vle32_v_f32m8(ptr_sqsum, vl);
                _p = __riscv_vfsub_vf_f32m8(_p, mean, vl);
                _sqsum = __riscv_vfredosum_vs_f32m8_f32m1(__riscv_vfmul_vv_f32m8(_p, _p, vl), _sqsum, vl);
                n -= vl;
                ptr_sqsum += vl;
            }
        }
        sqsum = __riscv_vfmv_f_s_f32m1_f32(_sqsum);
        float var = sqsum / size;
        //float var = sqsum / size - mean * mean;

        float a;
        float b;
        if (affine)
        {
            float gamma = gamma_data[q];
            float beta = beta_data[q];

            a = gamma / (sqrtf(var + eps));
            b = -mean * a + beta;
        }
        else
        {
            a = 1.f / (sqrtf(var + eps));
            b = -mean * a;
        }
        {
            int n = size;
            float* ptr_store = ptr;
            while (n > 0)
            {
                size_t vl = __riscv_vsetvl_e32m8(n);
                vfloat32m8_t _p = __riscv_vle32_v_f32m8(ptr_store, vl);
                _p = __riscv_vfmul_vf_f32m8(_p, a, vl);
                _p = __riscv_vfadd_vf_f32m8(_p, b, vl);
                __riscv_vse32_v_f32m8(ptr_store, _p, vl);
                n -= vl;
                ptr_store += vl;
            }
        }
    }
}