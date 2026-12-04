#include "maprenderer.h"

const double MapRenderer::PIXEL_PER_KM = 20.0;

QPointF MapRenderer::worldToScreen(const QPointF &worldPos, const CameraTransform &cam) {
    double scale = PIXEL_PER_KM * cam.zoomLevel;
    if (cam.isChangeGeo) {
        double relX = worldPos.x() - cam.shipPos.x();
        double relY = worldPos.y() - cam.shipPos.y();
        double rad = qDegreesToRadians(-cam.shipCourse);
        double rotX = relX * qCos(rad) + relY * qSin(rad);
        double rotY = -relX * qSin(rad) + relY * qCos(rad);
        return QPointF(rotX * scale + cam.width / 2.0, -rotY * scale + cam.height / 2.0);
    } else {
        return QPointF((worldPos.x() - cam.cameraPos.x()) * scale + cam.width / 2.0,
                       -(worldPos.y() - cam.cameraPos.y()) * scale + cam.height / 2.0);
    }
}

QPointF MapRenderer::screenToWorld(const QPointF &screenPos, const CameraTransform &cam) {
    double scale = PIXEL_PER_KM * cam.zoomLevel;
    if (cam.isChangeGeo) {
        double rotX = (screenPos.x() - cam.width / 2.0) / scale;
        double rotY = -(screenPos.y() - cam.height / 2.0) / scale;
        double rad = qDegreesToRadians(-cam.shipCourse);
        double relX = rotX * qCos(rad) - rotY * qSin(rad);
        double relY = rotX * qSin(rad) + rotY * qCos(rad);
        return QPointF(cam.shipPos.x() + relX, cam.shipPos.y() + relY);
    }
    double wx = (screenPos.x() - cam.width / 2.0) / scale + cam.cameraPos.x();
    double wy = -(screenPos.y() - cam.height / 2.0) / scale + cam.cameraPos.y();
    return QPointF(wx, wy);
}

double MapRenderer::getScreenAngle(double course, const CameraTransform &cam) {
    return cam.isChangeGeo ? (course - cam.shipCourse) : course;
}

void MapRenderer::drawGrid(QPainter &painter, const CameraTransform &cam) {
    painter.setPen(QPen(QColor(200, 200, 200)));
    QPointF tl = screenToWorld(QPointF(0, 0), cam);
    QPointF br = screenToWorld(QPointF(cam.width, cam.height), cam);

    double minX = qMin(tl.x(), br.x()), maxX = qMax(tl.x(), br.x());
    double minY = qMin(tl.y(), br.y()), maxY = qMax(tl.y(), br.y());

    for (int x = qFloor(minX); x <= qCeil(maxX); x++) {
        painter.drawLine(worldToScreen(QPointF(x, minY), cam), worldToScreen(QPointF(x, maxY), cam));
    }
    for (int y = qFloor(minY); y <= qCeil(maxY); y++) {
        painter.drawLine(worldToScreen(QPointF(minX, y), cam), worldToScreen(QPointF(maxX, y), cam));
    }
}

void MapRenderer::drawVector(QPainter &painter, int slider_vector, const BaseEntity *entity, const CameraTransform &cam) {
    painter.save();
    QPen pen(Qt::black, 2, Qt::DotLine);
    painter.setPen(pen);
    double dt_minutes[] = {1.0, 5.0, 10.0, 15.0, 30.0, 60.0};
    double dt = dt_minutes[qBound(0, slider_vector, 5)] / 60.0;

    double rad = qDegreesToRadians(entity->course());
    QPointF futurePos(entity->position().x() + qSin(rad) * entity->speed() * dt,
                      entity->position().y() + qCos(rad) * entity->speed() * dt);

    painter.drawLine(worldToScreen(entity->position(), cam), worldToScreen(futurePos, cam));
    painter.restore();
}

void MapRenderer::drawTrack(QPainter &painter, const BaseEntity *entity, const CameraTransform &cam) {
    if (entity->track().isEmpty()) return;
    painter.setPen(QPen(Qt::black, 2));
    painter.drawLine(worldToScreen(entity->track().first(), cam), worldToScreen(entity->position(), cam));
    painter.setBrush(entity->isTeam() ? Qt::red : Qt::blue);
    foreach (const QPointF &p, entity->track()) {
        painter.drawEllipse(worldToScreen(p, cam), 4, 4);
    }
}

void MapRenderer::drawCompass(QPainter &painter, QPointF center, const CameraTransform &cam) {
    painter.save();
    painter.translate(center);
    if (cam.isChangeGeo) painter.rotate(-cam.shipCourse);

    painter.setBrush(Qt::NoBrush);

    QPen pen(QColor(255, 255, 255, 150), 2);
    painter.setPen(pen);
    double radius = PIXEL_PER_KM * 5;
    painter.drawEllipse(QPointF(0, 0), radius, radius);

    for (int i = 0; i < 360; i += 10) {
        painter.save();
        painter.rotate(i);
        int len = (i % 90 == 0) ? 12 : 6;
        painter.drawLine(0, -radius, 0, -radius + len);
        if (i % 90 == 0) {
            QString label = "";
            if (i == 0) label = "N";
            if (i == 90) label = "E";
            if (i == 180) label = "S";
            if (i == 270) label = "W";
            painter.save();
            painter.translate(0, -radius - 15);
            painter.rotate(-i);
            if (cam.isChangeGeo) painter.rotate(cam.shipCourse);
            painter.drawText(QRect(-radius / 10, -radius / 10, radius / 5, radius / 5), Qt::AlignCenter, label);
            painter.restore();
        }
        painter.restore();
    }
    painter.restore();
}

void MapRenderer::drawVessel(QPainter &painter, const Vessel_Entity *vessel, int slider_vector, const CameraTransform &cam) {
    drawVector(painter, slider_vector, vessel, cam);
    drawTrack(painter, vessel, cam);
    QPointF screenPos = worldToScreen(vessel->position(), cam);
    drawCompass(painter, screenPos, cam);

    painter.save();
    painter.translate(screenPos);
    if (cam.isChangeGeo) painter.rotate(0);
    else painter.rotate(vessel->course());

    QPolygonF ship;
    ship << QPointF(0, 0) << QPointF(-8, 12) << QPointF(-10.0, 50) << QPointF(10, 50) << QPointF(8, 12);

    painter.setBrush(QColor(100, 100, 110));
    painter.setPen(QPen(Qt::black));
    painter.drawPolygon(ship); // корпус

    painter.setBrush(QColor(120, 120, 130)); //надстройка
    painter.drawRect(-5, 15, 10, 20);

    painter.setBrush(QColor(80, 80, 90)); // переднее орудие
    painter.drawEllipse(QPointF(0, 12), 5, 5);
    painter.setPen(QPen(Qt::black));
    painter.drawLine(QPointF(0, 12), QPointF(0, 3));

    painter.setBrush(QColor(80, 80, 90)); // заднее орудие
    painter.setPen(QPen(Qt::black));
    painter.drawEllipse(QPointF(0, 38), 5, 5);
    painter.setPen(QPen(Qt::black));
    painter.drawLine(QPointF(0, 38), QPointF(0, 29));

    painter.setBrush(QColor(0, 0, 0)); //мачта
    painter.setPen(QPen(Qt::black));
    painter.drawEllipse(QPointF(0, 22), 2, 2);
    painter.restore();

    double rad = qDegreesToRadians(vessel->course());
    double offset = 90;
    double tx = -qSin(rad) * offset, ty = qCos(rad) * offset;

    painter.setPen(QPen(Qt::black));
    painter.drawText(screenPos + QPointF(tx + 15, ty + 10), vessel->name());
    painter.drawText(screenPos + QPointF(tx + 15, ty + 20), "Скорость: " + QString::number(vessel->speed()) + "км/ч");
    painter.drawText(screenPos + QPointF(tx + 15, ty + 30), "Курс: " + QString::number(vessel->course()) + "°");
    painter.drawText(screenPos + QPointF(tx + 15, ty + 40), "X: " + QString::number(vessel->position().x(), 'f', 2) + "км");
    painter.drawText(screenPos + QPointF(tx + 15, ty + 50), "Y: " + QString::number(vessel->position().y(), 'f', 2) + "км");
}

void MapRenderer::drawRD(QPainter &painter, const RD_Entity *rd, int slider_vector, const CameraTransform &cam, const QPointF &targetPos, bool isTargetVisible) {
    drawVector(painter, slider_vector, rd, cam);
    drawTrack(painter, rd, cam);
    QPointF screenPos = worldToScreen(rd->position(), cam);

    painter.save();
    painter.translate(screenPos);
    painter.rotate(getScreenAngle(rd->course(), cam));

    double radius = rd->viewRange * PIXEL_PER_KM * cam.zoomLevel;

    QColor scopeColor(0, 255, 0, 40);
    painter.setBrush(scopeColor);
    painter.setPen(QPen(QColor(0, 255, 0, 100), 1, Qt::DashLine));

    double startAngleNav = rd->cameraAngle - (rd->viewAngle / 2.0);
    int qtStartAngle = static_cast<int>((90 - startAngleNav) * 16);
    int qtSpanAngle = static_cast<int>(-rd->viewAngle * 16);

    if(rd->videoCameraRD == VideoCameraRD :: EnabledSearch || rd->videoCameraRD == VideoCameraRD :: EnabledCatch)
    painter.drawPie(QRect(-radius, -radius, radius * 2, radius * 2), qtStartAngle, qtSpanAngle);

    painter.setBrush(QColor(60, 60, 60));
    painter.setPen(QPen(QColor(0, 0, 0)));

    painter.drawRect(-2, 0, 4, 20); //тело РД
    painter.drawRect(-14, 6, 28, 3); //крылья РД
    painter.drawRect(-8, 16, 16, 3); //хвост РД
    painter.drawEllipse(QPointF(0, 10), 3, 3);

    QPolygonF tail; // киль
    tail << QPointF(0, 13) << QPointF(0, 20) << QPointF(-4, 20);
    painter.setBrush(QColor(80, 80, 80));
    painter.drawPolygon(tail);

    painter.setBrush(Qt::red);
    painter.drawEllipse(QPointF(0, 0), 2, 2);
    painter.restore();

    if (isTargetVisible) {
        painter.setPen(QPen(QColor(255, 0, 0), 2));
        painter.drawLine(screenPos, worldToScreen(targetPos, cam));
    }

    double rad = qDegreesToRadians(rd->course());
    double offset = 90;
    double tx = -qSin(rad) * offset, ty = qCos(rad) * offset;

    painter.setPen(QPen(Qt::black));
    painter.drawText(screenPos + QPointF(tx + 40, ty + 15), rd->name());
    painter.drawText(screenPos + QPointF(tx + 40, ty + 25), "Скорость: " + QString::number(rd->speed()) + "км/ч");
    painter.drawText(screenPos + QPointF(tx + 40, ty + 35), "Курс: " + QString::number(rd->course()) + "°");
    painter.drawText(screenPos + QPointF(tx + 40, ty + 45), "X: " + QString::number(rd->position().x(), 'f', 2) + "км");
    painter.drawText(screenPos + QPointF(tx + 40, ty + 55), "Y: " + QString::number(rd->position().y(), 'f', 2) + "км");
    painter.drawText(screenPos + QPointF(tx + 40, ty + 65), "Высота: " + QString::number(rd->altitude) + "м");
}

void MapRenderer::drawUD(QPainter &painter, const UD_Entity *ud, int slider_vector, const CameraTransform &cam) {
    drawVector(painter, slider_vector, ud, cam);
    drawTrack(painter, ud, cam);
    QPointF screenPos = worldToScreen(ud->position(), cam);

    painter.save();
    painter.translate(screenPos);
    painter.rotate(getScreenAngle(ud->course(), cam));

    painter.setBrush(QColor(60, 60, 60));
    painter.setPen(QPen(Qt::black, 1.5));
    painter.drawRect(-3, -5, 6, 15);

    QPolygonF nose;
    nose << QPointF(-3, -5) << QPointF(3, -5) << QPointF(0, -12);
    painter.setBrush(QColor(200, 0, 0));
    painter.drawPolygon(nose);

    painter.drawLine(QPointF(-8, 8), QPointF(8, -8));
    painter.drawLine(QPointF(8, 8), QPointF(-8, -8));

    painter.setBrush(QColor(100, 100, 100));
    painter.drawEllipse(QPointF(-8, 8), 3, 3);
    painter.drawEllipse(QPointF(-8, -8), 3, 3);
    painter.drawEllipse(QPointF(8, 8), 3, 3);
    painter.drawEllipse(QPointF(8, -8), 3, 3);
    painter.restore();

    double rad = qDegreesToRadians(ud->course());
    double offset = 90;
    double tx = -qSin(rad) * offset, ty = qCos(rad) * offset;

    painter.setPen(QPen(Qt::black));
    painter.drawText(screenPos + QPointF(tx + 50, ty + 15), ud->name());
    painter.drawText(screenPos + QPointF(tx + 50, ty + 25), "Скорость: " + QString::number(ud->speed()) + "км/ч");
    painter.drawText(screenPos + QPointF(tx + 50, ty + 35), "Курс: " + QString::number(ud->course()) + "°");
    painter.drawText(screenPos + QPointF(tx + 50, ty + 45), "X: " + QString::number(ud->position().x(), 'f', 2) + "км");
    painter.drawText(screenPos + QPointF(tx + 50, ty + 55), "Y: " + QString::number(ud->position().y(), 'f', 2) + "км");
    painter.drawText(screenPos + QPointF(tx + 50, ty + 65), "Высота: " + QString::number(ud->altitude) + "м");
}

void MapRenderer::drawBEKP(QPainter &painter, const BEKP_Entity *bekp, int slider_vector, const CameraTransform &cam) {
    drawVector(painter, slider_vector, bekp, cam);
    drawTrack(painter, bekp, cam);
    QPointF screenPos = worldToScreen(bekp->position(), cam);

    painter.save();
    painter.translate(screenPos);
    painter.rotate(getScreenAngle(bekp->course(), cam));

    QPolygonF hull;
    hull << QPointF(0, 0) << QPointF(-5, 8) << QPointF(-5, 28) << QPointF(5, 28) << QPointF(5, 8);

    painter.setBrush(QColor(80, 80, 80)); //BEKP
    painter.setPen(QPen(Qt::black));
    painter.drawPolygon(hull);

    painter.setBrush(QColor(200, 200, 0)); //starlink
    painter.drawRect(-2, 10, 4, 6);

    painter.setBrush(QColor(0, 150, 255)); //cam
    painter.drawEllipse(QPointF(0, 5), 3, 3);
    painter.restore();

    double rad = qDegreesToRadians(bekp->course());
    double offset = 90;
    double tx = -qSin(rad) * offset, ty = qCos(rad) * offset;

    painter.setPen(QPen(Qt::black));
    painter.drawText(screenPos + QPointF(tx + 30, ty + 15), bekp->name());
    painter.drawText(screenPos + QPointF(tx + 30, ty + 25), "Скорость: " + QString::number(bekp->speed()) + "км/ч");
    painter.drawText(screenPos + QPointF(tx + 30, ty + 35), "Курс: " + QString::number(bekp->course()) + "°");
    painter.drawText(screenPos + QPointF(tx + 30, ty + 45), "X: " + QString::number(bekp->position().x(), 'f', 2) + "км");
    painter.drawText(screenPos + QPointF(tx + 30, ty + 55), "Y: " + QString::number(bekp->position().y(), 'f', 2) + "км");
}
