void volk_64f_x2_min_64f(double* cVector, const double* aVector, const double* bVector, unsigned int num_points)
{
    for (unsigned int i = 0; i < num_points; i++) {
        const double a = aVector[i];
        const double b = bVector[i];
        cVector[i] = (a < b ? a : b);
    }
}
