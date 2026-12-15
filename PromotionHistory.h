#ifndef PROMOTIONHISTORY_H
#define PROMOTIONHISTORY_H

#include <QString>
#include <QStringList>

class PromotionHistory
{
private:
    struct Node
    {
        QString entry;
        Node* next;
        explicit Node(const QString& value) : entry(value), next(nullptr) {}
    };
    Node* head = nullptr;
    Node* tail = nullptr;
    int count = 0;

public:
    ~PromotionHistory() { clear(); }
    PromotionHistory() = default;
    PromotionHistory(const PromotionHistory&) = delete;
    PromotionHistory& operator=(const PromotionHistory&) = delete;

    void append(const QString& entry)
    {
        Node* node = new Node(entry);
        if (tail) tail->next = node;
        else head = node;
        tail = node;
        ++count;
    }

    bool isEmpty() const { return head == nullptr; }
    int size() const { return count; }

    QStringList toStringList() const
    {
        QStringList entries;
        for (Node* node = head; node; node = node->next) entries.append(node->entry);
        return entries;
    }

    void clear()
    {
        while (head)
        {
            Node* old = head;
            head = head->next;
            delete old;
        }
        tail = nullptr;
        count = 0;
    }
};

#endif
