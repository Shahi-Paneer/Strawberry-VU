#include <QApplication>
#include <QWidget>
#include <QHBoxLayout>
#include <QSlider>
#include "vumeter.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;

    window.setWindowTitle("Strawberry VU");
    window.resize(640, 240);

    // Initialize layout
    QHBoxLayout *layout = new QHBoxLayout(&window);

    // Initialize stereo VU meters
    VUMeter *leftMeter = new VUMeter(&window);
    VUMeter *rightMeter = new VUMeter(&window);

    // Add meters to layout
    layout->addWidget(leftMeter);
    layout->addWidget(rightMeter);

    window.show();

    return app.exec();

}