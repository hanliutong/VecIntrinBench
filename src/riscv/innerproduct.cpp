#include <riscv_vector.h>

static inline int csrr_vlenb()
{
    unsigned long vlenb;
    asm volatile ("csrr %0, vlenb" : "=r"(vlenb));
    return (int)vlenb;
}

void innerproduct(float* in_data, float* weight_data, float* bias_data, float* out_data, int num_output, int size) 
{

    const int packn = csrr_vlenb() / 4;
    const int num_input = size;
    int nn_num_output = num_output / packn;
    int remain_num_output_start = nn_num_output * packn;
    for (int pp = 0; pp < nn_num_output; pp++)
    {
        int p = pp * packn;

        const size_t vl = __riscv_vsetvl_e32m1(packn);
        vfloat32m1_t _sum = __riscv_vfmv_v_f_f32m1(0.f, vl);
        _sum = __riscv_vle32_v_f32m1((const float*)bias_data + p, vl);
        const float* w = (const float*)weight_data + num_input * p;
        const float* m = in_data;

        int n = num_input;
        while (n > 0)
        {
            vfloat32m1_t _w = __riscv_vlse32_v_f32m1(w, num_input * sizeof(float), vl);

            _sum = __riscv_vfmacc_vf_f32m1(_sum, *m, _w, vl);

            m += 1;
            w += 1;
            n -= 1;
        }
        __riscv_vse32_v_f32m1((float*)out_data + p, _sum, vl);
    }

    for (int p = remain_num_output_start; p < num_output; p++)
    {
        float sum = 0.f;
        sum = bias_data[p];

        const float* w = (const float*)weight_data + num_input * p;
        const float* m = in_data;

        for (int i = 0; i < num_input; i++)
        {
            sum += *m * *w;
            m++;
            w++;
        }
        out_data[p] = sum;
    }

}