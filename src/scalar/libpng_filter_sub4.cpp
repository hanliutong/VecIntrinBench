void libpng_filter_sub4(unsigned char *row, int rowbytes)
{
    unsigned int bpp = 4;
    unsigned char *rp = row + bpp;

    for (int i = bpp; i < rowbytes; i++)
    {
        *rp = (unsigned char)(((int)(*rp) + (int)(*(rp-bpp))) & 0xff);
        rp++;
    }
}
