#include <stdint.h>
#include <complex>
#include <cmath>
#include <arm_neon.h>

typedef std::complex<int8_t> lv_8sc_t;
typedef std::complex<int16_t> lv_16sc_t;
typedef std::complex<int32_t> lv_32sc_t;
typedef std::complex<int64_t> lv_64sc_t;
typedef std::complex<float> lv_32fc_t;
typedef std::complex<double> lv_64fc_t;

template <typename T>
inline std::complex<T> lv_cmake(const T& r, const T& i) { return std::complex<T>(r, i); }
template <typename T>
inline typename T::value_type lv_creal(const T& x) { return x.real(); }
template <typename T>
inline typename T::value_type lv_cimag(const T& x) { return x.imag(); }
template <typename T>
inline T lv_conj(const T& x) { return std::conj(x); }

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define ROTATOR_RELOAD 512
#define ROTATOR_RELOAD_2 (ROTATOR_RELOAD / 2)
#define ROTATOR_RELOAD_4 (ROTATOR_RELOAD / 4)
#define ROTATOR_RELOAD_8 (ROTATOR_RELOAD / 8)

#define __VOLK_PREFETCH(addr)

static inline float32x4x2_t _vmultiply_complexq_f32(float32x4x2_t a, float32x4x2_t b)
{
    float32x4x2_t result;
    result.val[0] = vmlsq_f32(vmulq_f32(a.val[0], b.val[0]), a.val[1], b.val[1]);
    result.val[1] = vmlaq_f32(vmulq_f32(a.val[0], b.val[1]), a.val[1], b.val[0]);
    return result;
}

void volk_32fc_s32fc_x2_rotator2_32fc(lv_32fc_t* outVector,
                                       const lv_32fc_t* inVector,
                                       const lv_32fc_t* phase_inc,
                                       lv_32fc_t* phase,
                                       unsigned int num_points)
{
    lv_32fc_t* outputVectorPtr = outVector;
    const lv_32fc_t* inputVectorPtr = inVector;

    const double initial_angle =
        atan2((double)lv_cimag(*phase), (double)lv_creal(*phase));
    const double delta_angle =
        atan2((double)lv_cimag(*phase_inc), (double)lv_creal(*phase_inc));

    double angle_sum = initial_angle;
    double angle_c = 0.0;

    const double block_delta = (double)ROTATOR_RELOAD * delta_angle;

    const double delta4 = 4.0 * delta_angle;
    lv_32fc_t incr = lv_cmake((float)cos(delta4), (float)sin(delta4));

    float32x4x2_t input_vec;
    float32x4x2_t output_vec;
    lv_32fc_t phasePtr[4];

    const lv_32fc_t incrPtr[4] = { incr, incr, incr, incr };
    const float32x4x2_t incr_vec = vld2q_f32((float*)incrPtr);
    float32x4x2_t phase_vec;

#define REDUCE_ANGLE(a)              \
    do {                             \
        (a) = fmod((a), 2.0 * M_PI); \
        if ((a) > M_PI)              \
            (a) -= 2.0 * M_PI;       \
        else if ((a) < -M_PI)        \
            (a) += 2.0 * M_PI;       \
    } while (0)

    for (unsigned int k = 0; k < 4; ++k) {
        double a = angle_sum + (double)k * delta_angle;
        REDUCE_ANGLE(a);
        phasePtr[k] = lv_cmake((float)cos(a), (float)sin(a));
    }
    phase_vec = vld2q_f32((float*)phasePtr);

    unsigned int i, j;

    for (i = 0; i < (unsigned int)(num_points / ROTATOR_RELOAD); i++) {
        for (j = 0; j < ROTATOR_RELOAD_4; j++) {
            input_vec = vld2q_f32((float*)inputVectorPtr);
            __VOLK_PREFETCH(inputVectorPtr + 4);

            output_vec = _vmultiply_complexq_f32(input_vec, phase_vec);
            phase_vec = _vmultiply_complexq_f32(phase_vec, incr_vec);
            vst2q_f32((float*)outputVectorPtr, output_vec);

            outputVectorPtr += 4;
            inputVectorPtr += 4;
        }

        {
            double y = block_delta - angle_c;
            double t = angle_sum + y;
            angle_c = (t - angle_sum) - y;
            angle_sum = t;
        }

        for (unsigned int k = 0; k < 4; ++k) {
            double a = angle_sum + (double)k * delta_angle;
            REDUCE_ANGLE(a);
            phasePtr[k] = lv_cmake((float)cos(a), (float)sin(a));
        }
        phase_vec = vld2q_f32((float*)phasePtr);
    }

    for (i = 0; i < (num_points % ROTATOR_RELOAD) / 4; i++) {
        input_vec = vld2q_f32((float*)inputVectorPtr);
        __VOLK_PREFETCH(inputVectorPtr + 4);

        output_vec = _vmultiply_complexq_f32(input_vec, phase_vec);
        phase_vec = _vmultiply_complexq_f32(phase_vec, incr_vec);
        vst2q_f32((float*)outputVectorPtr, output_vec);

        outputVectorPtr += 4;
        inputVectorPtr += 4;

        {
            double y = (4.0 * delta_angle) - angle_c;
            double t = angle_sum + y;
            angle_c = (t - angle_sum) - y;
            angle_sum = t;
        }
    }

    {
        double a = angle_sum;
        REDUCE_ANGLE(a);
        *phase = lv_cmake((float)cos(a), (float)sin(a));
    }

    for (i = 0; i < num_points % 4; i++) {
        *outputVectorPtr++ = *inputVectorPtr++ * (*phase);
        {
            double y = delta_angle - angle_c;
            double t = angle_sum + y;
            angle_c = (t - angle_sum) - y;
            angle_sum = t;
        }
        double a = angle_sum;
        REDUCE_ANGLE(a);
        *phase = lv_cmake((float)cos(a), (float)sin(a));
    }

#undef REDUCE_ANGLE
}
