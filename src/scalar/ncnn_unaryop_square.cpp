void unaryop_square(const float* src, float* dst, int size)
{
    for (int i = 0; i < size; i++)
    {
        dst[i] = src[i] * src[i];
    }
}
