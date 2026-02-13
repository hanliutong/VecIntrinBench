void volk_32f_s32f_calc_spectral_noise_floor_32f(float* noiseFloorAmplitude,
                                                 const float* realDataPoints,
                                                 const float spectralExclusionValue,
                                                 const unsigned int num_points)
{
    float sumMean = 0.0;
    unsigned int number;
    for (number = 0; number < num_points; number++) {
        sumMean += realDataPoints[number];
    }

    const float meanAmplitude = (sumMean / num_points) + spectralExclusionValue;

    sumMean = 0.0;
    unsigned int newNumDataPoints = num_points;
    for (number = 0; number < num_points; number++) {
        if (realDataPoints[number] <= meanAmplitude)
            sumMean += realDataPoints[number];
        else
            newNumDataPoints--;
    }

    float localNoiseFloorAmplitude = 0.0;
    if (newNumDataPoints == 0)
        localNoiseFloorAmplitude = meanAmplitude;
    else
        localNoiseFloorAmplitude = sumMean / ((float)newNumDataPoints);

    *noiseFloorAmplitude = localNoiseFloorAmplitude;
}
