#ifndef CHASSIS_H
#define CHASSIS_H

#include <QWidget>

class Chassis : public QWidget
{
public:
    explicit Chassis(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;
};

#endif