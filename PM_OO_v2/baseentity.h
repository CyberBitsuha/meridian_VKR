#ifndef BASEENTITY_H
#define BASEENTITY_H

#include <QPointF>
#include <QList>
#include <QString>
#include "geomath.h"

class BaseEntity {
public:
    BaseEntity(const QString &name, QPointF pos, double course, double speed, bool isTeam)
        : m_name(name), m_position(pos), m_course(course), m_speed(speed), m_isTeam(isTeam) {
        m_track.append(pos);
    }

    virtual ~BaseEntity() = default;

    virtual void advance(double dt) {
        double rad = qDegreesToRadians(m_course);
        double dx = qSin(rad) * m_speed * dt;
        double dy = qCos(rad) * m_speed * dt;
        m_position += QPointF(dx, dy);

        if (GeoMath::calculatePathDistance(m_track.last(), m_position) >= 1.0) {
            m_track.append(m_position);
        }
    }

    QPointF position() const { return m_position; }
    QList<QPointF> track() const { return m_track; }
    double course() const { return m_course; }
    double speed() const { return m_speed; }
    QString name() const { return m_name; }
    bool isTeam() const { return m_isTeam; }
    void setCourse(double course) { m_course = course; }
    void setSpeed(double speed) { m_speed = speed; }

    void updatePositionFromNetwork(QPointF newPos) {
        m_position = newPos;
    }

    void setPosition(QPointF pos) { m_position = pos; }

protected:
    QString m_name;
    QPointF m_position;
    QList<QPointF> m_track;
    double m_course;
    double m_speed;
    bool m_isTeam;
};

#endif // BASEENTITY_H
