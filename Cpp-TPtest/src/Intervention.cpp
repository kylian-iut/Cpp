#include "Intervention.h"

Intervention::Intervention()
{
    //ctor
}

Intervention::Intervention(string _date, string _technicien, double _durationHours, bool _isCurative):
    date(_date), technicien(_technicien), durationHours(_durationHours), isCurative(_isCurative) {}

Intervention::~Intervention()
{
    //dtor
}

string Intervention::getDate(){
    return date;
}

string Intervention::getTechnicien(){
    return technicien;
}

double Intervention::getDurationHours(){
    return durationHours;
}

bool Intervention::getIsCurative(){
    return isCurative;
}

string Intervention::operator<<()
{
    string result = "[" << date << "] " << technicien << " - " << durationHours;
    if (isCurative){
        result = result << " (curative)" << endl;
    } else {
        result = result << " (non curative)" << endl;
    }
    return result;
}

bool Intervention::operator<(const Intervention& other)
{
    if (ctime((time_t) date) < ctime((time_t) other.date)){
        return true;
    } else {
        return false;
    }
}

