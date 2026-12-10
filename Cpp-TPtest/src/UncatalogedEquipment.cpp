#include "UncatalogedEquipment.h"

UncatalogedEquipment::UncatalogedEquipment():
    Equipment()
{
    //ctor
}

UncatalogedEquipment::UncatalogedEquipment(string id, string _model, string _site, string maintDate, int year,
    double operHours, double failRate, bool warranty, int _impellerCount):
        Equipment(id, _model, _site, maintDate, year, operHours, failRate, warranty) {}

UncatalogedEquipment::~UncatalogedEquipment()
{
    //dtor
}

string getType() const {
    return "Unknown";
}

void Pump::printInfo() const {
    cout << getType() << endl;
    cout << "Equipment id : " << equipmentId << endl;
    cout << "Model : " << model << endl;
    cout << "Site : " << site << endl;
    cout << "Next maintenance : " << nextMaintenanceDate << endl;
    cout << "Commissioned in : " << commissioningYear << endl;
    cout << "Operating hours : " << operatingHours << " h" << endl;
    cout << "Failure rate : " << failureRatePerYear << " per year" << endl;
    inspect();
}
