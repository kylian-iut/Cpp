#include "Equipment.h"
#include <ctime>
#include <iostream>

Equipment::Equipment()
{
}

Equipment::Equipment(string id, string _model, string _site, string maintDate, int year,
    double operHours, double failRate, bool warranty):
        equipmentId(id), model(_model), site(_site), nextMaintenanceDate(maintDate),
        commissioningYear(year), operatingHours(operHours), failureRatePerYear(failRate),
        isUnderWarranty(warranty) {}

Equipment::~Equipment()
{
    //dtor
}

string Equipment::qetEquipmentId(){
    return equipmentId;
}

void Equipment::setEquipmentId(string id){
    equipmentId = id;
}

string Equipment::getModel(){
    return model;
}

void Equipment::setModel(string _model){
    model = _model;
}

string Equipment::getSite(){
    return site;
}

void Equipment::setSite(string _site){
    site = _site;
}

string Equipment::getNextMaintenanceDate(){
    return nextMaintenanceDate;
}

void Equipment::setNextMaintenanceDate(string date){
    nextMaintenanceDate = date;
}

int Equipment::getCommissioningYear(){
    return commissioningYear;
}

void Equipment::setCommissioningYear(int year){
    commissioningYear = year;
}

double Equipment::getOperatingHours(){
    return operatingHours;
}

void Equipment::setOperatingHours(double hours){
    operatingHours = hours;
}

double Equipment::getFailureRatePerYear(){
    return failureRatePerYear;
}

void Equipment::setFailureRatePerYear(double rate){
    failureRatePerYear = rate;
}

bool Equipment::getIsUnderWarranty(){
    return isUnderWarranty;
}

void Equipment::setIsUnderWarranty(bool state){
    isUnderWarranty = state;
}

void Equipment::inspect() const {
    if (isUnderWarranty){
        cout << "Equipment " << equipmentId << " is under warranty" << endl;
    } else {
        cout << "Inspecting " << equipmentId << " after " << operatingHours << " h" << endl;
    }
}

bool Equipment::operator<(const Equipment& other)
{
    if (ctime((time_t) nextMaintenanceDate) < ctime((time_t) other.nextMaintenanceDate)){
        return true;
    } else {
        return false;
    }
}

void Equipment::printInfo() const {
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

void Equipment::addIntervention(Intervention interv){
    history.push_back(interv);
}

const Intervention& Equipment::operator[](unsigned int index) const
{
    assertIndex(index);
    return history[index];
}

double Equipment::totalDowntime(){
    double somme;
    for (size_t i : history.size()){
        somme += history[i];
    }
    return somme;
}

Intervention* Equipment::lastIntervention(){
    Intervention* lastInterv = history.back();
    for (size_t i : history.size()){
        if (lastIntev < history[i]){
            lastInterv = history[i];
        }
    }
    return lastInterv;
}
