#include <vector>
#include <cfloat>

#define PoolMethod_MAX 0
#define PoolMethod_AVE 1

void pooling(float* data, float* out_data,
             int w, int h, int channels,
             int kernel_w, int kernel_h,
             int stride_w, int stride_h,
             int pooling_type)
{
    const int elempack = 4;

    int outw = (w - kernel_w) / stride_w + 1;
    int outh = (h - kernel_h) / stride_h + 1;

    for (int c = 0; c < channels; c++)
    {
        for (int ep = 0; ep < elempack; ep++)
        {
            const float* in_ptr = data + c * w * h * elempack + ep;
            float* out_ptr = out_data + c * outw * outh * elempack + ep;

            for (int i = 0; i < outh; i++)
            {
                for (int j = 0; j < outw; j++)
                {
                    float res = (pooling_type == PoolMethod_MAX) ? -FLT_MAX : 0.f;

                    for (int ki = 0; ki < kernel_h; ki++)
                    {
                        for (int kj = 0; kj < kernel_w; kj++)
                        {
                            int ih = i * stride_h + ki;
                            int iw = j * stride_w + kj;
                            float val = in_ptr[(ih * w + iw) * elempack];
                            if (pooling_type == PoolMethod_MAX)
                                res = std::max(res, val);
                            else
                                res += val;
                        }
                    }

                    if (pooling_type == PoolMethod_AVE)
                        res /= (kernel_h * kernel_w);

                    out_ptr[(i * outw + j) * elempack] = res;
                }
            }
        }
    }
}