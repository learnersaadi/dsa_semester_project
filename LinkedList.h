#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "Officer.h"

class LinkedList
{
public:

    struct Node
    {
        Officer data;
        Node* next;

        Node(Officer officer)
        {
            data = officer;
            next = nullptr;
        }
    };

private:

    Node* head;
    int count;

public:

    LinkedList()
    {
        head = nullptr;
        count = 0;
    }

    ~LinkedList()
    {
        clear();
    }

    bool addOfficer(Officer officer)
    {
        if (findOfficer(officer.id) != nullptr)
            return false;

        Node* newNode = new Node(officer);

        if (head == nullptr)
        {
            head = newNode;
        }
        else
        {
            Node* current = head;

            while (current->next != nullptr)
            {
                current = current->next;
            }

            current->next = newNode;
        }

        count++;
        return true;
    }

    bool deleteOfficer(int id)
    {
        if (head == nullptr)
            return false;

        if (head->data.id == id)
        {
            Node* temp = head;
            head = head->next;

            delete temp;
            count--;

            return true;
        }

        Node* current = head;

        while (current->next != nullptr)
        {
            if (current->next->data.id == id)
            {
                Node* temp = current->next;

                current->next = temp->next;

                delete temp;
                count--;

                return true;
            }

            current = current->next;
        }

        return false;
    }

    Node* findOfficer(int id)
    {
        Node* current = head;

        while (current != nullptr)
        {
            if (current->data.id == id)
                return current;

            current = current->next;
        }

        return nullptr;
    }

    Node* getHead()
    {
        return head;
    }

    int getCount()
    {
        return count;
    }

    void clear()
    {
        while (head != nullptr)
        {
            Node* temp = head;
            head = head->next;

            delete temp;
        }

        count = 0;
    }
};

#endif
