#ifndef PUMP_H
#define PUMP_H
#include "Equipment.h"
#include <string>

using namespace std;


class Pump : public Equipment
{
    public:
        Pump();
        Pump(string id, string _model, string _site, string maintDate, int year,
            double operHours, double failRate, bool warranty, int _impellerCount);
        virtual ~Pump();

        string getType() const override;
        void printInfo() const override;

    protected:

    private:
        int impellerCount;
};

#endif // PUMP_H
