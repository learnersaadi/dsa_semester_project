
#pragma once

#include "Officer.h"

struct PromotionUndoRecord
{
    int officerID;
    QString previousRank;
    QDate previousPromotionDate;
};

class UndoStack {
private:
    static const int MAX_SIZE = 100;

    Officer deletedOfficers[MAX_SIZE];
    int top;

public:
    UndoStack() {
        top = -1;
    }

    bool isEmpty() {
        return top == -1;
    }

    bool isFull() {
        return top == MAX_SIZE - 1;
    }

    bool push(Officer officer) {
        if (isFull())
            return false;

        top++;
        deletedOfficers[top] = officer;

        return true;
    }

    bool pop(Officer& officer) {
        if (isEmpty())
            return false;

        officer = deletedOfficers[top];
        top--;

        return true;
    }

    int getCount() {
        return top + 1;
    }
};

class PromotionUndoStack
{
private:
    static const int MAX_SIZE = 100;
    PromotionUndoRecord records[MAX_SIZE];
    int top = -1;
public:
    bool push(const PromotionUndoRecord& record)
    {
        if (top == MAX_SIZE - 1) return false;
        records[++top] = record;
        return true;
    }
    bool pop(PromotionUndoRecord& record)
    {
        if (top < 0) return false;
        record = records[top--];
        return true;
    }
};
