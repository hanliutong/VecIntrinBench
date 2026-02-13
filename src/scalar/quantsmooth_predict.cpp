#include <stdint.h>

#define DCTSIZE 8
#define CENTERJSAMPLE 128

void quantsmooth_predict(const unsigned char* image, const unsigned char* image2,
                          int stride, float* fbuf, int n) {
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < n; x++) {
            int32_t sumA = 0, sumB = 0, sumAA = 0, sumAB = 0;
            float divN = 1.0f / 16, scale, a;
            
            #define M1(xx, yy) { \
	int a = image2[(y + yy) * stride + x + xx]; \
	int b = image[(y + yy) * stride + x + xx]; \
	sumA += a; sumAA += a * a; \
	sumB += b; sumAB += a * b; }
#define M2 sumA += sumA; sumB += sumB; \
	sumAA += sumAA; sumAB += sumAB;
			M1(0, 0) M2
			M1(0, -1) M1(-1, 0) M1(1, 0) M1(0, 1) M2
			M1(-1, -1) M1(1, -1) M1(-1, 1) M1(1, 1)
#undef M2
#undef M1
			sumAA = sumAA * 16 - sumA * sumA;
			sumAB = sumAB * 16 - sumA * sumB;
			scale = sumAA;
			if (sumAA) scale = sumAB / scale;
			scale = scale < -16.0f ? -16.0f : scale;
			scale = scale > 16.0f ? 16.0f : scale;
			a = ((image2[y * stride + x] * 16 - sumA) * scale + sumB) * divN;
			a = (a < 0 ? 0 : a) - CENTERJSAMPLE;
			fbuf[y * n + x] = a > CENTERJSAMPLE ? CENTERJSAMPLE : a;
		}
    }
}
