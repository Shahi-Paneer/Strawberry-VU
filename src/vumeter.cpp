#include "vumeter.h"
#include <QPainter>
#include <QString>
#include <cmath>
#include <QTimer>
#include <QRadialGradient>
#include <algorithm>

VUMeter::VUMeter(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(150, 100);

    QTimer *timer = new QTimer(this);

    QObject::connect(timer, &QTimer::timeout,
                     this, &VUMeter::updateNeedle);
    timer->start(16);
}

void VUMeter::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);

    // Define virtual canvas dimensions
    const double baseWidth = 300.0;
    const double baseHeight = 200.0;

    QRect meterRect(0, 0, 300, 200);

    // Calculate uniform scaling factor
    double scale = std::min(width() / baseWidth,
                            height() / baseHeight);

    // Centre the virtual canvas
    painter.translate(
        (width() - baseWidth * scale) / 2.0,
        (height() - baseHeight * scale) / 2.0);

    // Scale painter
    painter.scale(scale, scale);

    // Enable smooth rendering
    painter.setRenderHint(QPainter::Antialiasing);

    // Initialize backlight gradient
    QRadialGradient gradient(
        baseWidth / 2.0,
        baseHeight * 0.3,
        baseWidth * 0.75);

    gradient.setColorAt(0.0, QColor("#FFEDBD"));
    gradient.setColorAt(0.55, QColor("#E9C488"));
    gradient.setColorAt(1.0, QColor("#AE793B"));

    // Define meter layers
    QRect bezel = meterRect.adjusted(4, 4, -4, -4);
    QRect face = meterRect.adjusted(8, 8, -8, -8);

    // Draw outer metallic frame
    painter.fillRect(meterRect, QColor("#8C8A82"));

    // Draw bezel
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor("#24231F"));
    painter.drawRoundedRect(bezel, 4, 4);

    // Draw illuminated face
    painter.setBrush(gradient);
    painter.drawRoundedRect(face, 4, 4);

    // Define needle pivot point
    int centerX = baseWidth / 2;
    int centerY = baseHeight - 25;

    // Draw meter label
    painter.setPen(QColor("#35291B"));
    painter.setFont(QFont("Serif", 22));
    painter.drawText(meterRect, Qt::AlignCenter, "VU");

    // Move coordinate origin to needle pivot
    painter.translate(centerX, centerY);

    painter.setPen(QColor("#35291B"));

    painter.save();

    painter.rotate(-90);

    // Draw tick marks and numerical labels
    for (int i = 0; i < 11; i++)
    {
        QString label;

        if (labels[i] >= 0)
        {
            painter.setPen(QColor("#A52E20"));
            label = "+" + QString::number(labels[i]);

            if (labels[i] == 0)
            {
                label = QString::number(labels[i]);
            }
        }
        else
        {
            painter.setPen(QColor("#35291B"));

            label = QString::number(labels[i]);
        }

        painter.rotate(15);
        painter.drawLine(0, -110, 0, -120);
        painter.setFont(QFont("Serif", 12));

        const qreal boxWidth = 1000.0;
        const qreal boxHeight = 200.0;

        QPoint point(0, -135);

        // Offset the top-left corner by half the box dimensions
        QRectF labelRect(point.x() - boxWidth / 2.0,
                         point.y() - boxHeight / 2.0,
                         boxWidth,
                         boxHeight);

        painter.drawText(labelRect, Qt::AlignCenter, label);
    }

    painter.restore();

    // Draw overload arc
    painter.setPen(QPen(QColor("#A52E20"), 1));

    qreal radius = 125.0;

    QRectF circleRect(-radius, -radius,
                      radius * 2.0, radius * 2.0);

    painter.drawArc(circleRect, 15 * 16, 45 * 16);

    // Rotate painter to needle angle
    painter.rotate(needleAngle);

    // Draw needle shadow
    painter.setPen(QPen(QColor(50, 35, 20, 60), 2));
    painter.drawLine(2, 0, 2, -120);

    // Draw needle
    painter.setPen(QPen(QColor("#35291B"), 2));
    painter.drawLine(0, 0, 0, -120);

    // Draw pivot
    painter.setBrush(QColor("#35291B"));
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