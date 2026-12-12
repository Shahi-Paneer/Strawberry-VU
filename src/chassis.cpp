#include "chassis.h"
#include <QPainter>
#include <QLinearGradient>

Chassis::Chassis(QWidget *parent)
    : QWidget(parent)
{
    // Set minimum chassis dimensions
}

void Chassis::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);

    painter.setRenderHint(QPainter::Antialiasing);

    QRect chassisRect = rect();

    QLinearGradient metal(0, 0, 0, height());

    metal.setColorAt(0.0, QColor("#51545A"));
    metal.setColorAt(0.5, QColor("#35383D"));
    metal.setColorAt(0.1, QColor("#202226"));

    painter.fillRect(chassisRect, metal);

    painter.setRenderHint(QPainter::Antialiasing, false);

    for (int y = 0; y < height(); y += 2)
    {
        if (y % 4 == 0)
        {
            painter.setPen(QColor(255, 255, 255, 8));
        }
        else
        {
            painter.setPen(QColor(0, 0, 0, 12));
        }

        painter.drawLine(0, y, width(), 0);
    }

    painter.setRenderHint(QPainter::Antialiasing, true);

    painter.setPen(QColor("#DEDED8"));

    QFont font("Serif", 20);
    font.setBold(true);
    painter.setFont(font);
    // Set lettering colour
    painter.setPen(QColor("#DEDED8"));

    // Draw Strawberry branding
    QFont brandFont("Serif", 18);
    brandFont.setBold(true);
    painter.setFont(brandFont);

    QRect branding(16, 0, width() / 2 - 16, 40);

    painter.drawText(branding,
                     Qt::AlignLeft | Qt::AlignVCenter,
                     "Strawberry");

    // Set instrumentation font
    QFont labelFont("Sans Serif", 9);
    labelFont.setLetterSpacing(QFont::AbsoluteSpacing, 2.0);
    painter.setFont(labelFont);

    // Draw model number
    QRect model(width() / 2, 0, width() / 2 - 16, 40);

    painter.drawText(model,
                     Qt::AlignRight | Qt::AlignVCenter,
                     "SVU-01");

    // Draw left channel label
    QRect leftLabel(16, height() - 30, width() / 2 - 21, 30);

    painter.drawText(leftLabel,
                     Qt::AlignCenter,
                     "LEFT CHANNEL");

    // Draw right channel label
    QRect rightLabel(width() / 2 + 5, height() - 30,
                     width() / 2 - 21, 30);

    painter.drawText(rightLabel,
                     Qt::AlignCenter,
                     "RIGHT CHANNEL");
}