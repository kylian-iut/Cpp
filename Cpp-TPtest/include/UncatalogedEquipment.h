#ifndef UNCATALOGEDEQUIPMENT_H
#define UNCATALOGEDEQUIPMENT_H
#include <string>

using namespace std;

class UncatalogedEquipment : public Equipment
{
    public:
        UncatalogedEquipment();
        UncatalogedEquipment(string id, string _model, string _site, string maintDate, int year,
            double operHours, double failRate, bool warranty);
        virtual ~UncatalogedEquipment();

        string getType() const override;
        void printInfo() const override;

    protected:

    private:
};

#endif // UNCATALOGEDEQUIPMENT_H
