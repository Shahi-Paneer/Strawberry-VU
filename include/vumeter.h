#ifndef VUMETER_H
#define VUMETER_H

#include <QWidget>

class VUMeter : public QWidget
{
public:
    explicit VUMeter(QWidget *parent = nullptr);
    void setAngle(double angle);

private:
    double needleAngle = 0.0;

protected:
    void paintEvent(QPaintEvent *event) override;
};

#endif