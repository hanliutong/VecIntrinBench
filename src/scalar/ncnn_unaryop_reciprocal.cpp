void unaryop_reciprocal(const float* src, float* dst, int size)
{
    for (int i = 0; i < size; i++)
    {
        dst[i] = 1.f / src[i];
    }
}
