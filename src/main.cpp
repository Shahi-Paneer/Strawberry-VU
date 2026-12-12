#include <QApplication>
#include <QWidget>
#include <QHBoxLayout>
#include <QSlider>
#include <QIcon>
#include <iostream>
#include "vumeter.h"
#include "chassis.h"
#include "audioprocessor.h"
#include "audiocapture.h"

int main(int argc, char *argv[])
{

    QApplication app(argc, argv);
    app.setWindowIcon(QIcon(":/strawberry-vu.png"));

    AudioCapture capture;


    Chassis window;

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
        &capture,                         // Sender
        &AudioCapture::rightLevelChanged, // Signal
        rightMeter,                       // Receiver
        &VUMeter::setLevel                // Function
    );

    capture.startCapture();

    // Add meters to layout
    layout->addWidget(leftMeter);
    layout->addWidget(rightMeter);
    layout->setContentsMargins(16, 40, 16, 30);
    layout->setSpacing(10);

    window.show();

    return app.exec();
}