#include <QString>

struct Rank
{
    int level;
    QString name;
    int minimumYearsOfService;
};

const int TOTAL_RANKS = 17;

class RankManager
{
private:
    Rank ranks[TOTAL_RANKS];

public:
    RankManager()
    {
        // Demonstration values only; these are not official service criteria.
        ranks[0] = { 1, "Sepoy", 2 };
        ranks[1] = { 2, "Lance Naik", 2 };
        ranks[2] = { 3, "Naik", 3 };
        ranks[3] = { 4, "Havildar", 3 };
        ranks[4] = { 5, "Naib Subedar", 3 };
        ranks[5] = { 6, "Subedar", 3 };
        ranks[6] = { 7, "Subedar Major", 3 };
        ranks[7] = { 8, "Second Lieutenant", 2 };
        ranks[8] = { 9, "Lieutenant", 2 };
        ranks[9] = { 10, "Captain", 3 };
        ranks[10] = { 11, "Major", 3 };
        ranks[11] = { 12, "Lieutenant Colonel", 3 };
        ranks[12] = { 13, "Colonel", 3 };
        ranks[13] = { 14, "Brigadier", 3 };
        ranks[14] = { 15, "Major General", 3 };
        ranks[15] = { 16, "Lieutenant General", 3 };
        ranks[16] = { 17, "General", 0 };
    }

    Rank getRank(int index)
    {
        if (index >= 0 && index < TOTAL_RANKS)
            return ranks[index];

        return { -1, "Unknown", 0 };
    }

    int getTotalRanks()
    {
        return TOTAL_RANKS;
    }
};
