void libpng_filter_up(unsigned char *row, const unsigned char *prev_row, int rowbytes)
{
    unsigned char *rp = row;
    const unsigned char *pp = prev_row;

    for (int i = 0; i < rowbytes; i++)
    {
        *rp = (unsigned char)(((int)(*rp) + (int)(*pp++)) & 0xff);
        rp++;
    }
}
