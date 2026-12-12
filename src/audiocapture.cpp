#include "audiocapture.h"
#include "audioprocessor.h"
#include <QDebug>
#include <QStringList>
#include <vector>

AudioCapture::AudioCapture(QObject *parent)
    : QObject(parent)
{
    // Initialize QProcess
    process = new QProcess(this);

    QObject::connect(process, &QProcess::readyReadStandardOutput, this, &AudioCapture::readAudio);

    QObject::connect(process, &QProcess::readyReadStandardError,
                     this, [this]()
                     { qDebug() << process->readAllStandardError(); });
}

void AudioCapture::startCapture()
{
    // Define the program to execute
    QString program = "pw-record";

    // Define command-line arguments

    QStringList arguments = {
        "--target=Strawberry",
        "--raw",
        "--format=f32",
        "--rate=48000",
        "--channels=2",
        "--latency=20ms",
        "-P",
        "{\"node.dont-fallback\":true,"
        "\"node.dont-reconnect\":false,"
        "\"node.linger\":true}",
        "-"};

    // Start the process
    process->start(program, arguments);
    if (process->waitForStarted(3000))
    {
        qDebug() << "Process started successfully";
    }
    else
    {
        qDebug() << process->errorString();
    }
    qDebug() << "Starting audio capture...";
}

void AudioCapture::stopCapture()
{
    // Terminate the recording process
}

void AudioCapture::readAudio()
{
    buffer.append(process->readAllStandardOutput());

    int frames = buffer.size() / 8;

    for (int i = 0; i < frames; i++)
    {
        float left;
        float right;

        std::memcpy(&left, buffer.constData() + i * 8, 4);
        std::memcpy(&right, buffer.constData() + i * 8 + 4, 4);
        leftSamples.push_back(left);
        rightSamples.push_back(right);
        if (leftSamples.size() >= windowSize)
        {

            double rmsLeft = processor.calculateRMS(leftSamples);
            double dBFSLeft = processor.calculateDBFS(rmsLeft);
            double vuLeft = processor.calculateVU(dBFSLeft);

            double rmsRight = processor.calculateRMS(rightSamples);
            double dBFSRight = processor.calculateDBFS(rmsRight);
            double vuRight = processor.calculateVU(dBFSRight);

            emit leftLevelChanged(vuLeft);
            emit rightLevelChanged(vuRight);

            leftSamples.clear();
            rightSamples.clear();
        }
    }
    buffer.remove(0, frames * 8);
}