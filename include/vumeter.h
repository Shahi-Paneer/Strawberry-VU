#ifndef VUMETER_H
#define VUMETER_H

#include <QWidget>

class VUMeter : public QWidget
{
public:
    explicit VUMeter(QWidget *parent = nullptr);
    void setAngle(double angle);
    void setLevel(double dB);

private:
    double needleAngle = -75.0;
    double targetAngle = -75.0;
    double angularVelocity = 0.0;
    double J = 1.0;
    double b = 28.0;
    double k = 400.0;
    static constexpr double dt = 0.016;
    static constexpr int labels[11] = {
        -20, -10, -7, -5, -3, -2, -1, 0, 1, 2, 3};
    void updateNeedle();

protected:
    void paintEvent(QPaintEvent *event) override;
};

#endif