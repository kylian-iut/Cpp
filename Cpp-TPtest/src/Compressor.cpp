#include "Compressor.h"
#include <iostream>

Compressor::Compressor():
    Equipement()
{
    //ctor
}

Compressor::Compressor(string id, string _model, string _site, string maintDate, int year,
    double operHours, double failRate, bool warranty, int _stageCount):
        Equipment(id, _model, _site, maintDate, year, operHours, failRate, warranty),
        stageCount(_stageCount) {}

Compressor::~Compressor()
{
    //dtor
}

string getType() const {
    return "Compressor";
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
    cout << "Stage : " << stageCount << endl;
}
