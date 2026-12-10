#include "Conveyor.h"
#include <iostream>

Conveyor::Conveyor():
    Equipment()
{
    //ctor
}

Conveyor::Conveyor(string id, string _model, string _site, string maintDate, int year,
    double operHours, double failRate, bool warranty, int _beltLengthM):
        Equipment(id, _model, _site, maintDate, year, operHours, failRate, warranty),
        beltLengthM(_beltLengthM) {}

Conveyor::~Conveyor()
{
    //dtor
}

string getType() const {
    return "Conveyor";
}

void Conveyor::printInfo() const {
    cout << getType() << endl;
    cout << "Equipment id : " << equipmentId << endl;
    cout << "Model : " << model << endl;
    cout << "Site : " << site << endl;
    cout << "Next maintenance : " << nextMaintenanceDate << endl;
    cout << "Commissioned in : " << commissioningYear << endl;
    cout << "Operating hours : " << operatingHours << " h" << endl;
    cout << "Failure rate : " << failureRatePerYear << " per year" << endl;
    inspect();
    cout << "Belt Length : " << beltLengthM << " m" << endl;
}
