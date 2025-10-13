#include <cmath>
#include <float.h>
#include <arm_neon.h>

#define c_exp_hi 88.3762626647949f
#define c_exp_lo -88.3762626647949f

#define c_cephes_LOG2EF 1.44269504088896341
#define c_cephes_exp_C1 0.693359375
#define c_cephes_exp_C2 -2.12194440e-4

#define c_cephes_exp_p0 1.9875691500E-4
#define c_cephes_exp_p1 1.3981999507E-3
#define c_cephes_exp_p2 8.3334519073E-3
#define c_cephes_exp_p3 4.1665795894E-2
#define c_cephes_exp_p4 1.6666665459E-1
#define c_cephes_exp_p5 5.0000001201E-1


static inline float32x4_t exp_ps(float32x4_t x)
{
    float32x4_t tmp, fx;

    float32x4_t one = vdupq_n_f32(1);
    x = vminq_f32(x, vdupq_n_f32(c_exp_hi));
    x = vmaxq_f32(x, vdupq_n_f32(c_exp_lo));


    fx = vmlaq_f32(vdupq_n_f32(0.5f), x, vdupq_n_f32(c_cephes_LOG2EF));


    tmp = vcvtq_f32_s32(vcvtq_s32_f32(fx));


    uint32x4_t mask = vcgtq_f32(tmp, fx);
    mask = vandq_u32(mask, vreinterpretq_u32_f32(one));

    fx = vsubq_f32(tmp, vreinterpretq_f32_u32(mask));

    tmp = vmulq_f32(fx, vdupq_n_f32(c_cephes_exp_C1));
    float32x4_t z = vmulq_f32(fx, vdupq_n_f32(c_cephes_exp_C2));
    x = vsubq_f32(x, tmp);
    x = vsubq_f32(x, z);

    z = vmulq_f32(x, x);

    float32x4_t y = vdupq_n_f32(c_cephes_exp_p0);
    y = vmlaq_f32(vdupq_n_f32(c_cephes_exp_p1), y, x);
    y = vmlaq_f32(vdupq_n_f32(c_cephes_exp_p2), y, x);
    y = vmlaq_f32(vdupq_n_f32(c_cephes_exp_p3), y, x);
    y = vmlaq_f32(vdupq_n_f32(c_cephes_exp_p4), y, x);
    y = vmlaq_f32(vdupq_n_f32(c_cephes_exp_p5), y, x);

    y = vmlaq_f32(x, y, z);
    y = vaddq_f32(y, one);


    int32x4_t mm;
    mm = vcvtq_s32_f32(fx);
    mm = vaddq_s32(mm, vdupq_n_s32(0x7f));
    mm = vshlq_n_s32(mm, 23);
    float32x4_t pow2n = vreinterpretq_f32_s32(mm);

    y = vmulq_f32(y, pow2n);
    return y;
}

static inline float32x4_t div_ps(float32x4_t a, float32x4_t b)
{
#if __aarch64__
    return vdivq_f32(a, b);
#else
    float32x4_t reciprocal = vrecpeq_f32(b);
    reciprocal = vmulq_f32(vrecpsq_f32(b, reciprocal), reciprocal);
    reciprocal = vmulq_f32(vrecpsq_f32(b, reciprocal), reciprocal);
    return vmulq_f32(a, reciprocal);
#endif
}


static void softmax(float* _ptr, int elemcount, int elempack)
{
    const int size = elemcount * elempack;
    float32x4_t _max = vdupq_n_f32(-FLT_MAX);
    float max = -FLT_MAX;
    {
        const float* ptr = _ptr;

        int i = 0;
        for (; i + 3 < size; i += 4)
        {
            float32x4_t _p = vld1q_f32(ptr);
            _max = vmaxq_f32(_max, _p);
            ptr += 4;
        }
        for (; i < size; i++)
        {
            max = std::max(max, *ptr++);
        }
    }

    if (elempack == 1)
    {
        max = std::max(max, vmaxvq_f32(_max));
        _max = vdupq_n_f32(max);
    }

    float32x4_t _sum = vdupq_n_f32(0.f);
    float sum = 0.f;
    {
        float* ptr = _ptr;

        int i = 0;
        for (; i + 3 < size; i += 4)
        {
            float32x4_t _p = vld1q_f32(ptr);
            _p = vsubq_f32(_p, _max);
            _p = exp_ps(_p);
            vst1q_f32(ptr, _p);
            _sum = vaddq_f32(_sum, _p);
            ptr += 4;
        }
        for (; i < size; i++)
        {
            float v = expf(*ptr - max);
            *ptr = v;
            sum += v;
            ptr++;
        }
    }

    if (elempack == 1)
    {
        sum += vaddvq_f32(_sum);
        _sum = vdupq_n_f32(sum);
    }

    _sum = div_ps(vdupq_n_f32(1.f), _sum);
    sum = 1.f / sum;

    {
        float* ptr = _ptr;
        int i = 0;
        for (; i + 3 < size; i += 4)
        {
            float32x4_t _p = vld1q_f32(ptr);
            _p = vmulq_f32(_p, _sum);
            vst1q_f32(ptr, _p);
            ptr += 4;
        }
        for (; i < size; i++)
        {
            *ptr++ *= sum;
        }
    }
}

static void softmax_pack1(float* _ptr, int elemcount, size_t stride, int size1, float* _maxptr, float* _sumptr)
{
    for (int i = 0; i < elemcount; i++)
    {
        const float* ptr = _ptr + i * stride;
        float* maxptr = _maxptr;

        int j = 0;
        for (; j + 3 < size1; j += 4)
        {
            float32x4_t _p = vld1q_f32(ptr);
            float32x4_t _max = vld1q_f32(maxptr);
            _max = vmaxq_f32(_max, _p);
            vst1q_f32(maxptr, _max);
            ptr += 4;
            maxptr += 4;
        }
        for (; j < size1; j++)
        {
            *maxptr = std::max(*maxptr, *ptr);
            ptr++;
            maxptr++;
        }
    }

    for (int i = 0; i < elemcount; i++)
    {
        float* ptr = _ptr + i * stride;
        const float* maxptr = _maxptr;
        float* sumptr = _sumptr;

        int j = 0;
        for (; j + 3 < size1; j += 4)
        {
            float32x4_t _p = vld1q_f32(ptr);
            float32x4_t _max = vld1q_f32(maxptr);
            float32x4_t _sum = vld1q_f32(sumptr);
            _p = vsubq_f32(_p, _max);
            _p = exp_ps(_p);
            vst1q_f32(ptr, _p);
            _sum = vaddq_f32(_sum, _p);
            vst1q_f32(sumptr, _sum);
            ptr += 4;
            maxptr += 4;
            sumptr += 4;
        }
        for (; j < size1; j++)
        {
            float v = expf(*ptr - *maxptr);
            *ptr = v;
            *sumptr += v;
            ptr++;
            maxptr++;
            sumptr++;
        }
    }

    {
        float* sumptr = _sumptr;
        int j = 0;
        float32x4_t _one = vdupq_n_f32(1.f);
        for (; j + 3 < size1; j += 4)
        {
            float32x4_t _sum = vld1q_f32(sumptr);
            _sum = div_ps(_one, _sum);
            vst1q_f32(sumptr, _sum);
            sumptr += 4;
        }
        for (; j < size1; j++)
        {
            *sumptr = 1.f / *sumptr;
            sumptr++;
        }
    }

    for (int i = 0; i < elemcount; i++)
    {
        float* ptr = _ptr + i * stride;
        const float* sumptr = _sumptr;

        int j = 0;
        for (; j + 3 < size1; j += 4)
        {
            float32x4_t _p = vld1q_f32(ptr);
            float32x4_t _sum = vld1q_f32(sumptr);
            _p = vmulq_f32(_p, _sum);
            vst1q_f32(ptr, _p);
            ptr += 4;
            sumptr += 4;
        }
        for (; j < size1; j++)
        {
            *ptr *= *sumptr;
            ptr++;
            sumptr++;
        }
    }
}

static void softmax(float* _ptr, int elemcount, int elempack, size_t stride, int size1, float* _maxptr, float* _sumptr)
{
    {
        float* maxptr = _maxptr;

        int j = 0;
        float32x4_t _negmax = vdupq_n_f32(-FLT_MAX);
        for (; j + 3 < size1; j += 4)
        {
            vst1q_f32(maxptr, _negmax);
            maxptr += 4;
        }
        for (; j < size1; j++)
        {
            *maxptr++ = -FLT_MAX;
        }
    }

    {
        float* sumptr = _sumptr;
        int j = 0;
        float32x4_t _zero = vdupq_n_f32(0.f);
        for (; j + 3 < size1; j += 4)
        {
            vst1q_f32(sumptr, _zero);
            sumptr += 4;
        }
        for (; j < size1; j++)
        {
            *sumptr++ = 0.f;
        }
    }
    if (elempack == 1)
    {
        softmax_pack1(_ptr, elemcount, stride, size1, _maxptr, _sumptr);
    }
}

void softmax(float* data, int w, int h, int channels, int d, int positive_axis) 
{
    if (channels == 1 && h == 1 && d == 1)    {
        float* ptr = data;
        const int size = w;
        softmax(ptr, size, 1);
    }

    else if (channels == 1 && d == 1 && positive_axis == 0)
    {
        const int size = w;
        const int elempack = 1;
        const int sizen = size;
        const size_t stride = (size_t)w * elempack;
        float* maxsum = (float*)malloc(sizeof(float) * size * 2);
        const int nn_size = size / sizen;
        for (int ii = 0; ii < nn_size; ii++)
        {
            const int i = ii * sizen;
            const int size1 = std::min(sizen, size - i);

            float* maxptr = maxsum;
            float* sumptr = maxptr + sizen;

            float* ptr = data + i * elempack;

            softmax(ptr, h, elempack, stride, size1, maxptr, sumptr);
        }
    }

    else if (channels == 1 && d == 1 && positive_axis == 1)
    {
        for (int i = 0; i < h; i++)
        {
            float* ptr = data + i * w;
            softmax(ptr, w, 1);
        }
    }

    else if (channels != 1 && positive_axis == 0)
    {
        const int size = w * h * d;
        const int sizen = size;
        const int elempack = 1;
        const size_t stride = w * h * d* elempack;
        float* maxsum = (float*)malloc(sizeof(float) * size * 2);
        const int nn_size = size / sizen;
        for (int ii = 0; ii < nn_size; ii++)
        {
            const int i = ii * sizen;
            const int size1 = std::min(sizen, size - i);
            float* maxptr = maxsum;
            float* sumptr = maxptr + sizen;
            float* ptr = data + i * elempack;
            softmax(ptr, channels, elempack, stride, size1, maxptr, sumptr);
        }
    }

    else if ((d == 1 && channels != 1 && positive_axis == 1) || (d != 1 && positive_axis == 2))
    {
        const int elempack = 1;
        const int size = w * elempack;
        float* maxsum = (float*)malloc(sizeof(float) * size * 2);
        for (int q = 0; q < channels; q++)
        {
            for (int i = 0; i < d; i++)
            {
                float* ptr = data + q * w * h * d + i * w * h;
                float* maxptr = maxsum;
                float* sumptr = maxptr + size;
                softmax(ptr, h, 1, size, size, maxptr, sumptr);
            }
        }
    }

    else if (d == 1 && channels != 1 && positive_axis == 2)
    {
        for (int q = 0; q < channels; q++)
        {
            float* ptr = data + q * h * w;
            for (int i = 0; i < h; i++)
            {
                softmax(ptr, w, 1);
                ptr += w * 1;
            }
        }
    }

    else if (d != 1 && positive_axis == 1)
    {
        const int elempack = 1;
        const int size = w * h * elempack;
        float* maxsum = (float*)malloc(sizeof(float) * size * 2);
        for (int q = 0; q < channels; q++)
        {
            float* ptr = data + q * w * h * d;
            float* maxptr = maxsum;
            float* sumptr = maxptr + size;

            softmax(ptr, d, 1, size, size, maxptr, sumptr);
        }
    }

    else if (d != 1 && positive_axis == 3)
    {
        for (int q = 0; q < channels; q++)
        {
            float* ptr = data + q * d * h * w;

            for (int i = 0; i < d; i++)
            {
                for (int j = 0; j < h; j++)
                {
                    softmax(ptr, w, 1);
                    ptr += w * 1;
                }
            }
        }
    }
}
