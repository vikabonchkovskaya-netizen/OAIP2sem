#include "figure.h"
#include <qmath.h>

Figure::Figure(QObject *parent) : QObject(parent), QGraphicsItem() {
    connect(&m_timer, &QTimer::timeout, this, &Figure::animate);
}

void Figure::startRotation(double targetAngle, const QPointF& center, int duration) {
    m_targetAngle = targetAngle;
    m_rotationCenter = center; // Сохраняем точку поворота
    m_currentStep = 0;
    m_timer.start(duration / m_totalSteps);
}

void Figure::startMoving(const QPointF& target, int duration) {
    m_targetPoint = target;
    m_currentStep = 0;
    m_timer.start(duration / m_totalSteps);
}

void Figure::startScaling(double targetFactor, const QPointF& center, int duration) {
    m_targetFactor = targetFactor;
    m_rotationCenter = center;
    m_currentStep = 0;
    m_timer.start(duration / m_totalSteps);
}

void Figure::animate() {
    if (m_currentStep < m_totalSteps) {
        double progress = static_cast<double>(m_currentStep) / m_totalSteps;

        // Поворот — используем m_rotationCenter
        if (!qFuzzyIsNull(m_targetAngle)) {
            double currentAngle = m_targetAngle * progress;
            rotate(currentAngle - m_lastAngle, m_rotationCenter);
            m_lastAngle = currentAngle;
        }

        // Перемещение
        if (!qFuzzyIsNull(m_targetPoint.x()) || !qFuzzyIsNull(m_targetPoint.y())) {
            QPointF delta = m_targetPoint * progress - m_lastPoint;
            move(delta);
            m_lastPoint = m_targetPoint * progress;
        }

        // Масштабирование
        if (!qFuzzyCompare(m_targetFactor, 1.0)) {
            double currentFactor = 1.0 + (m_targetFactor - 1.0) * progress;
            scale(currentFactor / m_lastFactor, m_rotationCenter);
            m_lastFactor = currentFactor;
        }

        m_currentStep++;
        emit updated();
        update();
    } else {
        m_timer.stop();
        m_targetAngle = 0.0;
        m_targetPoint = QPointF();
        m_targetFactor = 1.0;
        m_lastAngle = 0.0;
        m_lastPoint = QPointF();
        m_lastFactor = 1.0;
    }
}
