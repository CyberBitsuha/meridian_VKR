#pragma once

#include <QString>

enum StageType
{
    StageButton,
    StageTimed
};

struct Stage
{
    QString name;

    QString time;

    QString buttonText;

    StageType type;

    int duration;

    Stage(
        const QString& n,
        const QString& t,
        const QString& b,
        StageType tp,
        int d)
        :
        name(n),
        time(t),
        buttonText(b),
        type(tp),
        duration(d)
    {
    }
};