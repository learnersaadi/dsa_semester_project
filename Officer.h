#ifndef OFFICER_H
#define OFFICER_H

#include <QString>
#include <QDate>

struct Officer
{
    int id;
    QString name;
    QString rank;
    QDate dateJoined;
    QDate dateLastPromotion;
    double performanceScore = 0.0;
};

#endif
#pragma once
