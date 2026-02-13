void volk_32f_convert_64f(double* outputVector, const float* inputVector, unsigned int num_points)
{
    double* outputPtr = outputVector;
    const float* inputPtr = inputVector;
    unsigned int number = 0;

    for (number = 0; number < num_points; number++) {
        *outputPtr++ = (double)(*inputPtr++);
    }
}
