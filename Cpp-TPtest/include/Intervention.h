#ifndef INTERVENTION_H
#define INTERVENTION_H
#include <string>

using namespace std;

class Intervention
{
    public:
        Intervention();
        Intervention(string _date, string _technicien, double _durationHours, bool _isCurative);
        virtual ~Intervention();

        string getDate();
        string getTechnicien();
        double getDurationHours();
        bool getIsCurative();

        bool operator<(const Intervention& other);
        string operator<<();

    protected:

    private:
        string date;
        string technicien;
        double durationHours;
        bool isCurative;
};

#endif // INTERVENTION_H
