void libpng_filter_avg4(unsigned char *row, const unsigned char *prev_row, int rowbytes)
{
    unsigned char *rp = row;
    const unsigned char *pp = prev_row;
    unsigned int bpp = 4;

    for (int i = 0; i < bpp; i++)
    {
        *rp = (unsigned char)(((int)(*rp) +
           ((int)(*pp++) / 2 )) & 0xff);

        rp++;
    }

    for (int i = 0; i < rowbytes - bpp; i++)
    {
        *rp = (unsigned char)(((int)(*rp) +
           (int)(*pp++ + *(rp-bpp)) / 2 ) & 0xff);

        rp++;
    }
}
