#include <string.h>
#include <arm_neon.h>

void packing(float* data, float* out_data, int w, int h, int channels, int d, int elempack, int out_elempack) 
{
    size_t elemsize = sizeof(float) * elempack;
    bool pack1to4 = elempack == 1 && out_elempack == 4;
    bool pack4to1 = elempack == 4 && out_elempack == 1;

    if (channels == 1 && h == 1 && d == 1)    {
        memcpy(out_data, data, sizeof(float) * w * elempack);
        return;
    }

    else if (channels == 1 && d == 1)    {
        int outh = h * elempack / out_elempack;
        size_t out_elemsize = out_elempack * sizeof(float);
        if (pack1to4)
        {
            for (int i = 0; i < outh; i++)
            {
                const float* r0 = data + w * i * 4 * elempack;
                const float* r1 = data + w * (i * 4 + 1) * elempack;
                const float* r2 = data + w * (i * 4 + 2) * elempack;
                const float* r3 = data + w * (i * 4 + 3) * elempack;

                float* outptr = out_data + w * i * out_elempack;

                int j = 0;
                for (; j + 3 < w; j += 4)
                {
                    float32x4x4_t _p;
                    _p.val[0] = vld1q_f32(r0);
                    _p.val[1] = vld1q_f32(r1);
                    _p.val[2] = vld1q_f32(r2);
                    _p.val[3] = vld1q_f32(r3);
                    vst4q_f32(outptr, _p);

                    r0 += 4;
                    r1 += 4;
                    r2 += 4;
                    r3 += 4;
                    outptr += 16;
                }
                for (; j < w; j++)
                {
                    outptr[0] = *r0++;
                    outptr[1] = *r1++;
                    outptr[2] = *r2++;
                    outptr[3] = *r3++;

                    outptr += 4;
                }
            }
        }
        if (pack4to1)
        {
            for (int i = 0; i < h; i++)
            {
                const float* r0 = data + w * i * elempack;

                float* outptr0 = out_data + w * i * 4;
                float* outptr1 = out_data + w * (i * 4 + 1);
                float* outptr2 = out_data + w * (i * 4 + 2);
                float* outptr3 = out_data + w * (i * 4 + 3);

                int j = 0;
                for (; j + 3 < w; j += 4)
                {
                    float32x4x4_t _p = vld4q_f32(r0);
                    vst1q_f32(outptr0, _p.val[0]);
                    vst1q_f32(outptr1, _p.val[1]);
                    vst1q_f32(outptr2, _p.val[2]);
                    vst1q_f32(outptr3, _p.val[3]);
                    r0 += 16;
                    outptr0 += 4;
                    outptr1 += 4;
                    outptr2 += 4;
                    outptr3 += 4;
                }
                for (; j < w; j++)
                {
                    *outptr0++ = r0[0];
                    *outptr1++ = r0[1];
                    *outptr2++ = r0[2];
                    *outptr3++ = r0[3];

                    r0 += 4;
                }
            }
        }
        return;
    }

    else    {
        int size = w * h * d;
        int outc = channels * elempack / out_elempack;
        size_t out_elemsize = elemsize / elempack * out_elempack;

        if (pack1to4)
        {
            for (int q = 0; q < outc; q++)
            {
                const float* r0 = data + w * h * d * q * 4 * elempack;
                const float* r1 = data + w * h * d * (q * 4 + 1) * elempack;
                const float* r2 = data + w * h * d * (q * 4 + 2) * elempack;
                const float* r3 = data + w * h * d * (q * 4 + 3) * elempack;

                float* outptr = out_data + w * h * d * q * out_elempack;

                int i = 0;
                for (; i + 3 < size; i += 4)
                {
                    float32x4x4_t _p;
                    _p.val[0] = vld1q_f32(r0);
                    _p.val[1] = vld1q_f32(r1);
                    _p.val[2] = vld1q_f32(r2);
                    _p.val[3] = vld1q_f32(r3);
                    vst4q_f32(outptr, _p);

                    r0 += 4;
                    r1 += 4;
                    r2 += 4;
                    r3 += 4;
                    outptr += 16;
                }
                for (; i < size; i++)
                {
                    outptr[0] = *r0++;
                    outptr[1] = *r1++;
                    outptr[2] = *r2++;
                    outptr[3] = *r3++;

                    outptr += 4;
                }
            }
        }
        if (pack4to1)
        {
            for (int q = 0; q < channels; q++)
            {
                const float* r0 = data + w * h * d * q * elempack;

                float* outptr0 = out_data + w * h * d * q * 4 * out_elempack;
                float* outptr1 = out_data + w * h * d * (q * 4 + 1) * out_elempack;
                float* outptr2 = out_data + w * h * d * (q * 4 + 2) * out_elempack;
                float* outptr3 = out_data + w * h * d * (q * 4 + 3) * out_elempack;

                int i = 0;
                for (; i + 3 < size; i += 4)
                {
                    float32x4x4_t _p = vld4q_f32(r0);
                    vst1q_f32(outptr0, _p.val[0]);
                    vst1q_f32(outptr1, _p.val[1]);
                    vst1q_f32(outptr2, _p.val[2]);
                    vst1q_f32(outptr3, _p.val[3]);

                    r0 += 16;
                    outptr0 += 4;
                    outptr1 += 4;
                    outptr2 += 4;
                    outptr3 += 4;
                }
                for (; i < size; i++)
                {
                    *outptr0++ = r0[0];
                    *outptr1++ = r0[1];
                    *outptr2++ = r0[2];
                    *outptr3++ = r0[3];

                    r0 += 4;
                }
            }
        }
        return;
    }
}