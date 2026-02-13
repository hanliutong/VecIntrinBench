typedef union {
    unsigned char t[64 / 8];
    unsigned int w[64 / 32];
    unsigned short s[64 / 16];
    unsigned char c[64 / 8];
} decision_t;

static void renormalize(unsigned char* X) {
    int NUMSTATES = 64;
    int i;
    unsigned char min = X[0];
    for (i = 0; i < NUMSTATES; i++) {
        if (min > X[i]) {
            min = X[i];
        }
    }
    for (i = 0; i < NUMSTATES; i++) {
        X[i] -= min;
    }
}

static void BFLY(int i, int s, unsigned char* syms, unsigned char* Y, unsigned char* X, decision_t* d, unsigned char* Branchtab) {
    int j;
    unsigned int decision0, decision1;
    unsigned char metric, m0, m1, m2, m3;
    unsigned short metricsum;
    int NUMSTATES = 64;
    int RATE = 2;
    int METRICSHIFT = 1;
    int PRECISIONSHIFT = 2;

    metricsum = 1;
    for (j = 0; j < RATE; j++) {
        metricsum += (Branchtab[i + j * NUMSTATES / 2] ^ syms[s * RATE + j]);
    }
    metric = (metricsum >> METRICSHIFT) >> PRECISIONSHIFT;
    unsigned char max = ((RATE * ((256 - 1) >> METRICSHIFT)) >> PRECISIONSHIFT);

    m0 = X[i] + metric;
    m1 = X[i + NUMSTATES / 2] + (max - metric);
    m2 = X[i] + (max - metric);
    m3 = X[i + NUMSTATES / 2] + metric;

    decision0 = (signed int)(m0 - m1) >= 0;
    decision1 = (signed int)(m2 - m3) >= 0;

    Y[2 * i] = decision0 ? m1 : m0;
    Y[2 * i + 1] = decision1 ? m3 : m2;

    d->w[i / (sizeof(unsigned int) * 8 / 2) + s * (sizeof(decision_t) / sizeof(unsigned int))] |=
        (decision0 | decision1 << 1) << ((2 * i) & (sizeof(unsigned int) * 8 - 1));
}

void volk_8u_x4_conv_k7_r2_8u(unsigned char* Y, unsigned char* X, unsigned char* syms, unsigned char* dec, unsigned int framebits, unsigned int excess, unsigned char* Branchtab) {
    int nbits = framebits + excess;
    int NUMSTATES = 64;
    int s, i;
    for (s = 0; s < nbits; s++) {
        void* tmp;
        for (i = 0; i < NUMSTATES / 2; i++) {
            BFLY(i, s, syms, Y, X, (decision_t*)dec, Branchtab);
        }
        renormalize(Y);
        tmp = (void*)X;
        X = Y;
        Y = (unsigned char*)tmp;
    }
}
