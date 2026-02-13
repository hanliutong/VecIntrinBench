void volk_64f_x2_dot_prod_64f(double* result, const double* input, const double* taps, unsigned int num_points)
{
    double dot = 0.0;
    for (unsigned int i = 0; i < num_points; i++) {
        dot += input[i] * taps[i];
    }
    *result = dot;
}
