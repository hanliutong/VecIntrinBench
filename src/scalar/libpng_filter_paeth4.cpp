void libpng_filter_paeth4(unsigned char *row, const unsigned char *prev_row, int rowbytes)
{
    unsigned int bpp = 4;
    unsigned char *rp_end = row + bpp;

    while (row < rp_end)
    {
        int a = *row + *prev_row++;
        *row++ = (unsigned char)a;
    }

    rp_end = rp_end + (rowbytes - bpp);

    while (row < rp_end)
    {
        int a, b, c, pa, pb, pc, p;

        c = *(prev_row - bpp);
        a = *(row - bpp);
        b = *prev_row++;

        p = b - c;
        pc = a - c;

        pa = p < 0 ? -p : p;
        pb = pc < 0 ? -pc : pc;
        pc = (p + pc) < 0 ? -(p + pc) : p + pc;

        if (pb < pa)
        {
            pa = pb; a = b;
        }
        if (pc < pa) a = c;

        a += *row;
        *row++ = (unsigned char)a;
    }
}
