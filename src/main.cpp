#include <QApplication>
#include <QWidget>
#include <QHBoxLayout>
#include <QSlider>
#include <iostream>
#include "vumeter.h"
#include "audioprocessor.h"
#include "audiocapture.h"

int main(int argc, char *argv[])
{

    QApplication app(argc, argv);

    AudioProcessor processor;

    AudioCapture capture;

    std::vector<float> samples = {0, 1, 0, -1};

    std::cout << processor.calculateRMS(samples) << std::endl;

    QWidget window;

    window.setWindowTitle("Strawberry VU");
    window.resize(640, 240);

    // Initialize layout
    QHBoxLayout *layout = new QHBoxLayout(&window);

    // Initialize stereo VU meters
    VUMeter *leftMeter = new VUMeter(&window);
    VUMeter *rightMeter = new VUMeter(&window);

    QObject::connect(
        &capture,                        // Sender
        &AudioCapture::leftLevelChanged, // Signal
        leftMeter,                       // Receiver
        &VUMeter::setLevel               // Function
    );

    QObject::connect(
        &capture,                        // Sender
        &AudioCapture::rightLevelChanged, // Signal
        rightMeter,                       // Receiver
        &VUMeter::setLevel               // Function
    );

    capture.startCapture();

    // Add meters to layout
    layout->addWidget(leftMeter);
    layout->addWidget(rightMeter);

    window.show();

    return app.exec();
}