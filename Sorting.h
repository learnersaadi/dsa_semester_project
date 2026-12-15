
#pragma once

#include "LinkedList.h"
#include <QStringList>
#include <QVector>

class Sorting {
public:

    static void sortByID(LinkedList& officers) {
        QVector<Officer> values;
        for (auto* n = officers.getHead(); n; n = n->next) values.append(n->data);
        for (int i = 1; i < values.size(); ++i) {
            Officer key = values[i]; int j = i - 1;
            while (j >= 0 && values[j].id > key.id) { values[j + 1] = values[j]; --j; }
            values[j + 1] = key;
        }
        auto* node = officers.getHead();
        for (const Officer& value : values) { node->data = value; node = node->next; }
    }

    static void sortByName(LinkedList& officers) {
        QVector<Officer> values;
        for (auto* n = officers.getHead(); n; n = n->next) values.append(n->data);
        for (int i = 1; i < values.size(); ++i) {
            Officer key = values[i]; int j = i - 1;
            while (j >= 0 && QString::compare(values[j].name, key.name, Qt::CaseInsensitive) > 0) { values[j + 1] = values[j]; --j; }
            values[j + 1] = key;
        }
        auto* node = officers.getHead();
        for (const Officer& value : values) { node->data = value; node = node->next; }
    }

    static void sortByRank(LinkedList& officers, const QStringList& ranks) {
        QVector<Officer> values;
        for (auto* n = officers.getHead(); n; n = n->next) values.append(n->data);
        for (int i = 1; i < values.size(); ++i) {
            Officer key = values[i]; int keyRank = ranks.indexOf(key.rank);
            if (keyRank < 0) keyRank = ranks.size();
            int j = i - 1;
            while (j >= 0) {
                int currentRank = ranks.indexOf(values[j].rank);
                if (currentRank < 0) currentRank = ranks.size();
                if (currentRank <= keyRank) break;
                values[j + 1] = values[j]; --j;
            }
            values[j + 1] = key;
        }
        auto* node = officers.getHead();
        for (const Officer& value : values) { node->data = value; node = node->next; }
    }
};
