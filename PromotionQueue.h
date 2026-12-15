
#include <QString>

struct PromotionRequest
{
    int officerID;
    QString officerName;
    QString currentRank;
    QString requestedRank;
    double performanceScore = 0.0;
    unsigned long long arrivalOrder = 0;
};

// Max-priority heap: higher performance scores are processed first;
// equal scores retain FIFO order through arrivalOrder.
class PromotionQueue
{
private:
    static const int MAX_SIZE = 100;

    PromotionRequest requests[MAX_SIZE];

    int front;
    int rear;
    int count;
    unsigned long long nextArrivalOrder;

    bool higherPriority(const PromotionRequest& a, const PromotionRequest& b) const
    {
        if (a.performanceScore != b.performanceScore)
            return a.performanceScore > b.performanceScore;
        return a.arrivalOrder < b.arrivalOrder;
    }

public:
    PromotionQueue()
    {
        front = 0;
        rear = -1;
        count = 0;
        nextArrivalOrder = 0;
    }

    bool isEmpty()
    {
        return count == 0;
    }

    bool isFull()
    {
        return count == MAX_SIZE;
    }

    bool enqueue(PromotionRequest request)
    {
        if (isFull())
            return false;

        request.arrivalOrder = nextArrivalOrder++;
        int index = count++;
        requests[index] = request;
        while (index > 0)
        {
            int parent = (index - 1) / 2;
            if (!higherPriority(requests[index], requests[parent]))
                break;
            PromotionRequest temp = requests[parent];
            requests[parent] = requests[index];
            requests[index] = temp;
            index = parent;
        }
        rear = count - 1;

        return true;
    }

    bool dequeue(PromotionRequest& request)
    {
        if (isEmpty())
            return false;

        request = requests[0];
        requests[0] = requests[count - 1];
        count--;
        int index = 0;
        while (true)
        {
            int left = 2 * index + 1;
            int right = left + 1;
            int best = index;
            if (left < count && higherPriority(requests[left], requests[best])) best = left;
            if (right < count && higherPriority(requests[right], requests[best])) best = right;
            if (best == index) break;
            PromotionRequest temp = requests[index];
            requests[index] = requests[best];
            requests[best] = temp;
            index = best;
        }
        front = 0;
        rear = count - 1;

        return true;
    }

    PromotionRequest peek()
    {
        if (isEmpty())
            return { -1, "", "", "", 0.0, 0 };

        return requests[front];
    }

    int getCount()
    {
        return count;
    }
};
