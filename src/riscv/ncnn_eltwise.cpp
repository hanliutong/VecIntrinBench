
#include <riscv_vector.h>
#include <vector>

#define Operation_PROD 0
#define Operation_SUM 1
#define Operation_MAX 2

using namespace std;

void eltwise(vector<float*> data_vec, float* out_data, int channels, int size, int op_type, float* alpha) 
{

    if (op_type == Operation_PROD)
    {
        for (int q = 0; q < channels; q++)
        {
            float* ptr = data_vec[0] + q * size;
            float* ptr1 = data_vec[1] + q * size;
            float* outptr = out_data + q * size;
            int n = size;
            while (n > 0)
            {
                size_t vl = __riscv_vsetvl_e32m8(n);

                vfloat32m8_t _p = __riscv_vle32_v_f32m8(ptr, vl);
                vfloat32m8_t _p1 = __riscv_vle32_v_f32m8(ptr1, vl);
                _p = __riscv_vfmul_vv_f32m8(_p, _p1, vl);
                __riscv_vse32_v_f32m8(outptr, _p, vl);

                ptr += vl;
                ptr1 += vl;
                outptr += vl;
                n -= vl;
            }
        }

        for (size_t b = 2; b < data_vec.size(); b++)
        {
            for (int q = 0; q < channels; q++)
            {
                float* ptr = data_vec[b] + q * size;            
                float* outptr = out_data + q * size;
                int n = size;
                while (n > 0)
                {
                    size_t vl = __riscv_vsetvl_e32m8(n);
                    vfloat32m8_t _p = __riscv_vle32_v_f32m8(ptr, vl);
                    vfloat32m8_t _p1 = __riscv_vle32_v_f32m8(outptr, vl);
                    _p1 = __riscv_vfmul_vv_f32m8(_p1, _p, vl);
                    __riscv_vse32_v_f32m8(outptr, _p1, vl);
                    ptr += vl;
                    outptr += vl;
                    n -= vl;
                }
            }
        }
    }
    if (op_type == Operation_SUM)
    {
        for (int q = 0; q < channels; q++)
        {
            float* ptr = data_vec[0] + q * size;
            float* ptr1 = data_vec[1] + q * size;
            float* outptr = out_data + q * size;
            float coeff0 = alpha[0];
            float coeff1 = alpha[1];
            int n = size;
            while (n > 0)
            {
                size_t vl = __riscv_vsetvl_e32m8(n);

                vfloat32m8_t _p = __riscv_vle32_v_f32m8(ptr, vl);
                vfloat32m8_t _p1 = __riscv_vle32_v_f32m8(ptr1, vl);
                _p = __riscv_vfmul_vf_f32m8(_p, coeff0, vl);
                _p1 = __riscv_vfmul_vf_f32m8(_p1, coeff1, vl);
                _p = __riscv_vfadd_vv_f32m8(_p, _p1, vl);
                __riscv_vse32_v_f32m8(outptr, _p, vl);

                ptr += vl;
                ptr1 += vl;
                outptr += vl;
                n -= vl;
            }
        }

        for (size_t b = 2; b < data_vec.size(); b++)
        {
            float coeff = alpha[b];
            for (int q = 0; q < channels; q++)
            {
                float* ptr = data_vec[b] + q * size;            
                float* outptr = out_data + q * size;
                int n = size;
                while (n > 0)
                {
                    size_t vl = __riscv_vsetvl_e32m8(n);

                    vfloat32m8_t _p = __riscv_vle32_v_f32m8(ptr, vl);
                    vfloat32m8_t _p1 = __riscv_vle32_v_f32m8(outptr, vl);
                    _p = __riscv_vfmul_vf_f32m8(_p, coeff, vl);
                    _p1 = __riscv_vfadd_vv_f32m8(_p1, _p, vl);
                    __riscv_vse32_v_f32m8(outptr, _p1, vl);

                    ptr += vl;
                    outptr += vl;
                    n -= vl;
                }
            }
        }
        
    }
    if (op_type == Operation_MAX)
    {
        for (int q = 0; q < channels; q++)
        {
            float* ptr = data_vec[0] + q * size;
            float* ptr1 = data_vec[1] + q * size;
            float* outptr = out_data + q * size;
            int n = size;
            while (n > 0)
            {
                size_t vl = __riscv_vsetvl_e32m8(n);

                vfloat32m8_t _p = __riscv_vle32_v_f32m8(ptr, vl);
                vfloat32m8_t _p1 = __riscv_vle32_v_f32m8(ptr1, vl);
                _p = __riscv_vfmax_vv_f32m8(_p, _p1, vl);
                __riscv_vse32_v_f32m8(outptr, _p, vl);

                ptr += vl;
                ptr1 += vl;
                outptr += vl;
                n -= vl;
            }
        }

        for (size_t b = 2; b < data_vec.size(); b++)
        {
            for (int q = 0; q < channels; q++)
            {
                float* ptr = data_vec[b] + q * size;            
                float* outptr = out_data + q * size;
                int n = size;
                while (n > 0)
                {
                    size_t vl = __riscv_vsetvl_e32m8(n);

                    vfloat32m8_t _p = __riscv_vle32_v_f32m8(ptr, vl);
                    vfloat32m8_t _p1 = __riscv_vle32_v_f32m8(outptr, vl);
                    _p1 = __riscv_vfmax_vv_f32m8(_p1, _p, vl);
                    __riscv_vse32_v_f32m8(outptr, _p1, vl);

                    ptr += vl;
                    outptr += vl;
                    n -= vl;
                }
            }
        }
    }
}
