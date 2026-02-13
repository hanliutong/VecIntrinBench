void volk_32f_x2_interleave_32fc(float* complexVector, const float* iBuffer, const float* qBuffer, unsigned int num_points)
{
    float* complexVectorPtr = complexVector;
    const float* iBufferPtr = iBuffer;
    const float* qBufferPtr = qBuffer;
    unsigned int number;

    for (number = 0; number < num_points; number++) {
        *complexVectorPtr++ = *iBufferPtr++;
        *complexVectorPtr++ = *qBufferPtr++;
    }
}
