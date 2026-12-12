#include "audioprocessor.h"
#include <cmath>
#include <limits>

AudioProcessor::AudioProcessor()
{
    // Nothing to initialize yet
}

double AudioProcessor::calculateRMS(const std::vector<float> &samples)
{

    if (samples.size() == 0)
        return 0.0;

    double sum = 0;

    for (size_t i = 0; i < samples.size(); i++)
    {
        sum = sum + (samples[i] * samples[i]);
    }

    double RMS = std::sqrt(sum / samples.size());

    return RMS;
}

double AudioProcessor::calculateDBFS(double rms)
{
    if (rms <= 0.0)
        return -std::numeric_limits<double>::infinity();

    return 20 * std::log10(rms);
}

double AudioProcessor::calculateVU(double DBFS)
{
    return DBFS + 10;
}