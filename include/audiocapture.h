#ifndef AUDIOCAPTURE_H
#define AUDIOCAPTURE_H

#include <QObject>
#include <QProcess>
#include <QByteArray>
#include <vector>
#include "audioprocessor.h"

class AudioCapture : public QObject
{
    Q_OBJECT

public:
    explicit AudioCapture(QObject *parent = nullptr);

    void startCapture();
    void stopCapture();

signals:
    void leftLevelChanged(double level);
    void rightLevelChanged(double level);

private:
    QProcess *process;
    QByteArray buffer;
    AudioProcessor processor;

    static constexpr int windowSize = 2400;
    std::vector<float> leftSamples;
    std::vector<float> rightSamples;

    void readAudio();
};

#endif