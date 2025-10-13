#include "x86_activation.h"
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

            int i = 0;
#if __SSE2__
#if __AVX__
#if __AVX512F__
            for (; i + 15 < size; i += 16)
            {
                __m512 _p = _mm512_loadu_ps(ptr);
                __m512 _p1 = _mm512_loadu_ps(ptr1);
                _p = _mm512_mul_ps(_p, _p1);
                _mm512_storeu_ps(outptr, _p);

                ptr += 16;
                ptr1 += 16;
                outptr += 16;
            }
#endif
            for (; i + 7 < size; i += 8)
            {
                __m256 _p = _mm256_loadu_ps(ptr);
                __m256 _p1 = _mm256_loadu_ps(ptr1);
                _p = _mm256_mul_ps(_p, _p1);
                _mm256_storeu_ps(outptr, _p);

                ptr += 8;
                ptr1 += 8;
                outptr += 8;
            }
#endif
            for (; i + 3 < size; i += 4)
            {
                __m128 _p = _mm_loadu_ps(ptr);
                __m128 _p1 = _mm_loadu_ps(ptr1);
                _p = _mm_mul_ps(_p, _p1);
                _mm_storeu_ps(outptr, _p);

                ptr += 4;
                ptr1 += 4;
                outptr += 4;
            }
#endif
            for (; i < size; i++)
            {
                *outptr = *ptr * *ptr1;

                ptr++;
                ptr1++;
                outptr++;
            }
        }

        for (size_t b = 2; b < data_vec.size(); b++)
        {
            for (int q = 0; q < channels; q++)
            {
                float* ptr = data_vec[b] + q * size;            
                float* outptr = out_data + q * size;

                int i = 0;
#if __SSE2__
#if __AVX__
#if __AVX512F__
                for (; i + 15 < size; i += 16)
                {
                    __m512 _p = _mm512_loadu_ps(outptr);
                    __m512 _p1 = _mm512_loadu_ps(ptr);
                    _p = _mm512_mul_ps(_p, _p1);
                    _mm512_storeu_ps(outptr, _p);

                    ptr += 16;
                    outptr += 16;
                }
#endif
                for (; i + 7 < size; i += 8)
                {
                    __m256 _p = _mm256_loadu_ps(outptr);
                    __m256 _p1 = _mm256_loadu_ps(ptr);
                    _p = _mm256_mul_ps(_p, _p1);
                    _mm256_storeu_ps(outptr, _p);

                    ptr += 8;
                    outptr += 8;
                }
#endif
                for (; i + 3 < size; i += 4)
                {
                    __m128 _p = _mm_loadu_ps(outptr);
                    __m128 _p1 = _mm_loadu_ps(ptr);
                    _p = _mm_mul_ps(_p, _p1);
                    _mm_storeu_ps(outptr, _p);

                    ptr += 4;
                    outptr += 4;
                }
#endif
                for (; i < size; i++)
                {
                    *outptr *= *ptr;

                    ptr++;
                    outptr++;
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

            const float coeff0 = alpha[0];
            const float coeff1 = alpha[1];

            int i = 0;
#if __SSE2__
#if __AVX__
#if __AVX512F__
            __m512 _coeff0_avx512 = _mm512_set1_ps(coeff0);
            __m512 _coeff1_avx512 = _mm512_set1_ps(coeff1);
            for (; i + 15 < size; i += 16)
            {
                __m512 _p = _mm512_loadu_ps(ptr);
                __m512 _p1 = _mm512_loadu_ps(ptr1);
                _p = _mm512_mul_ps(_p, _coeff0_avx512);
                _p = _mm512_fmadd_ps(_p1, _coeff1_avx512, _p);
                _mm512_storeu_ps(outptr, _p);

                ptr += 16;
                ptr1 += 16;
                outptr += 16;
            }
#endif
            __m256 _coeff0_avx = _mm256_set1_ps(coeff0);
            __m256 _coeff1_avx = _mm256_set1_ps(coeff1);
            for (; i + 7 < size; i += 8)
            {
                __m256 _p = _mm256_loadu_ps(ptr);
                __m256 _p1 = _mm256_loadu_ps(ptr1);
                _p = _mm256_mul_ps(_p, _coeff0_avx);
                _p = _mm256_comp_fmadd_ps(_p1, _coeff1_avx, _p);
                _mm256_storeu_ps(outptr, _p);

                ptr += 8;
                ptr1 += 8;
                outptr += 8;
            }
#endif
            __m128 _coeff0 = _mm_set1_ps(coeff0);
            __m128 _coeff1 = _mm_set1_ps(coeff1);
            for (; i + 3 < size; i += 4)
            {
                __m128 _p = _mm_loadu_ps(ptr);
                __m128 _p1 = _mm_loadu_ps(ptr1);
                _p = _mm_mul_ps(_p, _coeff0);
                _p1 = _mm_mul_ps(_p1, _coeff1);
                _p = _mm_add_ps(_p1, _p);
                _mm_storeu_ps(outptr, _p);

                ptr += 4;
                ptr1 += 4;
                outptr += 4;
            }
#endif
            for (; i < size; i++)
            {
                *outptr = *ptr * coeff0 + *ptr1 * coeff1;

                ptr++;
                ptr1++;
                outptr++;
            }
        }

        for (size_t b = 2; b < data_vec.size(); b++)
        {
            for (int q = 0; q < channels; q++)
            {
                float* ptr = data_vec[b] + q * size;            
                float* outptr = out_data + q * size;

                const float coeff = alpha[b];

                int i = 0;
#if __SSE2__
#if __AVX__
#if __AVX512F__
                __m512 _coeff_avx512 = _mm512_set1_ps(coeff);
                for (; i + 15 < size; i += 16)
                {
                    __m512 _p = _mm512_loadu_ps(outptr);
                    __m512 _p1 = _mm512_loadu_ps(ptr);
                    _p = _mm512_fmadd_ps(_p1, _coeff_avx512, _p);
                    _mm512_storeu_ps(outptr, _p);

                    ptr += 16;
                    outptr += 16;
                }
#endif
                __m256 _coeff_avx = _mm256_set1_ps(coeff);
                for (; i + 7 < size; i += 8)
                {
                    __m256 _p = _mm256_loadu_ps(outptr);
                    __m256 _p1 = _mm256_loadu_ps(ptr);
                    _p = _mm256_comp_fmadd_ps(_p1, _coeff_avx, _p);
                    _mm256_storeu_ps(outptr, _p);

                    ptr += 8;
                    outptr += 8;
                }
#endif
                __m128 _coeff = _mm_set1_ps(coeff);
                for (; i + 3 < size; i += 4)
                {
                    __m128 _p1 = _mm_loadu_ps(ptr);
                    __m128 _p = _mm_loadu_ps(outptr);
                    _p1 = _mm_mul_ps(_p1, _coeff);
                    _p = _mm_add_ps(_p1, _p);
                    _mm_storeu_ps(outptr, _p);

                    ptr += 4;
                    outptr += 4;
                }
#endif
                for (; i < size; i++)
                {
                    *outptr += *ptr * coeff;

                    ptr++;
                    outptr++;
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

            int i = 0;
#if __SSE2__
#if __AVX__
#if __AVX512F__
            for (; i + 15 < size; i += 16)
            {
                __m512 _p = _mm512_loadu_ps(ptr);
                __m512 _p1 = _mm512_loadu_ps(ptr1);
                _p = _mm512_max_ps(_p, _p1);
                _mm512_storeu_ps(outptr, _p);

                ptr += 16;
                ptr1 += 16;
                outptr += 16;
            }
#endif
            for (; i + 7 < size; i += 8)
            {
                __m256 _p = _mm256_loadu_ps(ptr);
                __m256 _p1 = _mm256_loadu_ps(ptr1);
                _p = _mm256_max_ps(_p, _p1);
                _mm256_storeu_ps(outptr, _p);

                ptr += 8;
                ptr1 += 8;
                outptr += 8;
            }
#endif
            for (; i + 3 < size; i += 4)
            {
                __m128 _p = _mm_loadu_ps(ptr);
                __m128 _p1 = _mm_loadu_ps(ptr1);
                _p = _mm_max_ps(_p, _p1);
                _mm_storeu_ps(outptr, _p);

                ptr += 4;
                ptr1 += 4;
                outptr += 4;
            }
#endif
            for (; i < size; i++)
            {
                *outptr = std::max(*ptr, *ptr1);

                ptr++;
                ptr1++;
                outptr++;
            }
        }

        for (size_t b = 2; b < data_vec.size(); b++)
        {
            for (int q = 0; q < channels; q++)
            {
                float* ptr = data_vec[b] + q * size;            
                float* outptr = out_data + q * size;

                int i = 0;
#if __SSE2__
#if __AVX__
#if __AVX512F__
                for (; i + 15 < size; i += 16)
                {
                    __m512 _p = _mm512_loadu_ps(outptr);
                    __m512 _p1 = _mm512_loadu_ps(ptr);
                    _p = _mm512_max_ps(_p, _p1);
                    _mm512_storeu_ps(outptr, _p);

                    ptr += 16;
                    outptr += 16;
                }
#endif
                for (; i + 7 < size; i += 8)
                {
                    __m256 _p = _mm256_loadu_ps(outptr);
                    __m256 _p1 = _mm256_loadu_ps(ptr);
                    _p = _mm256_max_ps(_p, _p1);
                    _mm256_storeu_ps(outptr, _p);

                    ptr += 8;
                    outptr += 8;
                }
#endif
                for (; i + 3 < size; i += 4)
                {
                    __m128 _p = _mm_loadu_ps(outptr);
                    __m128 _p1 = _mm_loadu_ps(ptr);
                    _p = _mm_max_ps(_p, _p1);
                    _mm_storeu_ps(outptr, _p);

                    ptr += 4;
                    outptr += 4;
                }
#endif
                for (; i < size; i++)
                {
                    *outptr = std::max(*ptr, *outptr);

                    ptr++;
                    outptr++;
                }
            }
        }
    }
}
