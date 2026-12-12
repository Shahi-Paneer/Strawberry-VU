#ifndef AUDIOPROCESSOR_H
#define AUDIOPROCESSOR_H

#include <vector>

class AudioProcessor
{
public:
    AudioProcessor();

    double calculateRMS(const std::vector<float>& samples);

    double calculateDBFS(double rms);

    double calculateVU(double DBFS);
};

#endif