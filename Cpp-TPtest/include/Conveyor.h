#ifndef CONVEYOR_H
#define CONVEYOR_H
#include <string>

using namespace std;

class Conveyor : public Equipment
{
    public:
        Conveyor();
        Conveyor(string id, string _model, string _site, string maintDate, int year,
            double operHours, double failRate, bool warranty, int _beltLengthM);
        virtual ~Conveyor();

        string getType() const override;
        void printInfo() const override;

    protected:

    private:
        int beltLengthM;
};

#endif // CONVEYOR_H
