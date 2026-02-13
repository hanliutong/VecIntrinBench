void volk_32f_s32f_x2_clamp_32f(float* out,
                                 const float* in,
                                 const float min,
                                 const float max,
                                 unsigned int num_points)
{
    unsigned int number = 0;
    for (; number < num_points; number++) {
        if (*in > max) {
            *out = max;
        } else if (*in < min) {
            *out = min;
        } else {
            *out = *in;
        }
        in++;
        out++;
    }
}
