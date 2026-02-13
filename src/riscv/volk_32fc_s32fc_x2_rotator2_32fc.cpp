#include <stdint.h>
#include <complex>
#include <cmath>
#include <riscv_vector.h>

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

#define ROTATOR_RELOAD 512
#define ROTATOR_RELOAD_2 (ROTATOR_RELOAD / 2)
#define ROTATOR_RELOAD_4 (ROTATOR_RELOAD / 4)
#define ROTATOR_RELOAD_8 (ROTATOR_RELOAD / 8)

void volk_32fc_s32fc_x2_rotator2_32fc(lv_32fc_t* outVector,
                                       const lv_32fc_t* inVector,
                                       const lv_32fc_t* phase_inc,
                                       lv_32fc_t* phase,
                                       unsigned int num_points)
{
    size_t vlmax = __riscv_vsetvlmax_e32m2();
    vlmax = vlmax < ROTATOR_RELOAD ? vlmax : ROTATOR_RELOAD;

    lv_32fc_t inc = 1.0f;
    vfloat32m2_t phr = __riscv_vfmv_v_f_f32m2(0, vlmax), phi = phr;
    for (size_t i = 0; i < vlmax; ++i) {
        lv_32fc_t ph =
            lv_cmake(lv_creal(*phase) * lv_creal(inc) - lv_cimag(*phase) * lv_cimag(inc),
                     lv_creal(*phase) * lv_cimag(inc) + lv_cimag(*phase) * lv_creal(inc));
        phr = __riscv_vfslide1down(phr, lv_creal(ph), vlmax);
        phi = __riscv_vfslide1down(phi, lv_cimag(ph), vlmax);
        inc = lv_cmake(
            lv_creal(*phase_inc) * lv_creal(inc) - lv_cimag(*phase_inc) * lv_cimag(inc),
            lv_creal(*phase_inc) * lv_cimag(inc) + lv_cimag(*phase_inc) * lv_creal(inc));
    }
    vfloat32m2_t incr = __riscv_vfmv_v_f_f32m2(lv_creal(inc), vlmax);
    vfloat32m2_t inci = __riscv_vfmv_v_f_f32m2(lv_cimag(inc), vlmax);

    size_t vl = 0;
    if (num_points > 0)
        while (1) {
            size_t n = num_points < ROTATOR_RELOAD ? num_points : ROTATOR_RELOAD;
            num_points -= n;

            for (; n > 0; n -= vl, inVector += vl, outVector += vl) {
                vl = __riscv_vsetvl_e32m2(n < vlmax ? n : vlmax);

                vfloat32m2x2_t va =
                    __riscv_vlseg2e32_v_f32m2x2((const float*)inVector, vl);
                vfloat32m2_t var = __riscv_vget_f32m2(va, 0);
                vfloat32m2_t vai = __riscv_vget_f32m2(va, 1);

                vfloat32m2_t vr =
                    __riscv_vfnmsac(__riscv_vfmul(var, phr, vl), vai, phi, vl);
                vfloat32m2_t vi =
                    __riscv_vfmacc(__riscv_vfmul(var, phi, vl), vai, phr, vl);
                vfloat32m2x2_t vc = __riscv_vcreate_v_f32m2x2(vr, vi);
                __riscv_vsseg2e32_v_f32m2x2((float*)outVector, vc, vl);

                vfloat32m2_t tmp = phr;
                phr = __riscv_vfnmsac(__riscv_vfmul(tmp, incr, vl), phi, inci, vl);
                phi = __riscv_vfmacc(__riscv_vfmul(tmp, inci, vl), phi, incr, vl);
            }

            if (num_points <= 0)
                break;

            vfloat32m2_t scale =
                __riscv_vfmacc(__riscv_vfmul(phr, phr, vl), phi, phi, vl);
            scale = __riscv_vfsqrt(scale, vl);
            phr = __riscv_vfdiv(phr, scale, vl);
            phi = __riscv_vfdiv(phi, scale, vl);
        }

    lv_32fc_t ph = lv_cmake(__riscv_vfmv_f(phr), __riscv_vfmv_f(phi));
    for (size_t i = 0; i < vlmax - vl; ++i) {
        ph /= *phase_inc;
    }
    *phase = ph * 1.0f / hypotf(lv_creal(ph), lv_cimag(ph));
}
