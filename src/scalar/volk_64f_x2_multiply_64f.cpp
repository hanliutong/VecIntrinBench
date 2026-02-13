void volk_64f_x2_multiply_64f(double* cVector, const double* aVector, const double* bVector, unsigned int num_points)
{
    for (unsigned int i = 0; i < num_points; i++) {
        cVector[i] = aVector[i] * bVector[i];
    }
}
