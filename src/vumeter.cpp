#include "vumeter.h"
#include <QPainter>
#include <QString>
#include <cmath>
#include <QTimer>
#include <algorithm>

VUMeter::VUMeter(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(300, 200);


    QTimer *timer = new QTimer(this);

    QObject::connect(timer, &QTimer::timeout,
                     this, &VUMeter::updateNeedle);
    timer->start(16);
}

void VUMeter::paintEvent(QPaintEvent *event)
{

    QPainter painter(this);

    // Enable smooth rendering
    painter.setRenderHint(QPainter::Antialiasing);

    // Draw meter background
    painter.fillRect(rect(), QColor("#e5c99b"));

    // Define needle pivot point
    int centerX = width() / 2;
    int centerY = height() - 25;

    // Draw meter label
    painter.setPen(Qt::black);
    painter.setFont(QFont("Serif", 22));
    painter.drawText(rect(), Qt::AlignCenter, "VU");

    // Move coordinate origin to needle pivot
    painter.translate(centerX, centerY);

    painter.setPen(Qt::black);

    painter.save();

    painter.rotate(-90);

    for (int i = 0; i < 11; i++)
    {

        QString label;

        if (labels[i] >= 0)
        {
            painter.setPen(Qt::red);
            label = "+" + QString::number(labels[i]);

            if (labels[i] == 0)
            {
                label = QString::number(labels[i]);
            }
        }
        else
        {
            painter.setPen(Qt::black);

            label = QString::number(labels[i]);
        }

        painter.rotate(15);
        painter.drawLine(0, -110, 0, -120);
        painter.setFont(QFont("Serif", 12));

        const qreal boxWidth = 1000.0;
        const qreal boxHeight = 200.0;

        QPoint point(0, -135);

        // Offset the top-left corner by half the box dimensions
        QRectF rect(point.x() - boxWidth / 2.0,
                    point.y() - boxHeight / 2.0,
                    boxWidth,
                    boxHeight);

        painter.drawText(rect, Qt::AlignCenter, label);
    }

    painter.restore();

    painter.setPen(QPen(Qt::red, 1));

    qreal radius = 125.0;
    QRectF circleRect(-radius, -radius, radius * 2.0, radius * 2.0);
    painter.drawArc(circleRect, 15 * 16, 45 * 16);

    // Draw needle
    painter.rotate(needleAngle);
    painter.setPen(QPen(Qt::black, 2));
    painter.drawLine(0, 0, 0, -120);

    // Draw pivot
    painter.setBrush(Qt::black);
    painter.drawEllipse(QPoint(0, 0), 5, 5);
}

void VUMeter::setAngle(double angle)
{
    targetAngle = angle;
    targetAngle = std::clamp(angle, -75.0, 75.0);
}

void VUMeter::setLevel(double dB)
{

    dB = std::clamp(dB, -20.0, 3.0);

    double angle;

    for (int i = 0; i < 10; i++)
    {
        if (labels[i] <= dB && dB <= labels[i + 1])
        {
            double f = (dB - labels[i]) / (labels[i + 1] - labels[i]);
            angle = 15 * (i + f) - 75;
            setAngle(angle);
            break;
        }
    }
}

void VUMeter::updateNeedle()
{

    if (std::abs(targetAngle - needleAngle) > 0.01)
    {
       // needleAngle = needleAngle + 0.05 * (targetAngle - needleAngle);

        double a = (k * (targetAngle - needleAngle) - b * angularVelocity) / J;
        angularVelocity = angularVelocity + a * dt;
        needleAngle = needleAngle + angularVelocity * dt;
    }
    else
    {
        needleAngle = targetAngle;
    }

    update();
}