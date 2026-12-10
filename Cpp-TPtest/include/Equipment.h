#ifndef EQUIPMENT_H
#define EQUIPMENT_H
#include <string>
#include <vector>
#include "Intervention.h"

using namespace std;

class Equipment
{
    public:
        Equipment();
        Equipment(string id, string _model, string _site, string maintDate, int year,
                  double operHours, double failRate, bool warranty);
        Equipment(Equipement equip);
        virtual ~Equipment();

        string qetEquipmentId();
        void setEquipmentId(string id);
        string getModel();
        void setModel(string _model);
        string getSite();
        void setSite(string _site);
        string getNextMaintenanceDate();
        void setNextMaintenanceDate(string date);
        int getCommissioningYear();
        void setCommissioningYear(int year);
        double getOperatingHours();
        void setOperatingHours(double hours);
        double getFailureRatePerYear();
        void setFailureRatePerYear(double rate);
        bool getIsUnderWarranty();
        void setIsUnderWarranty(bool state);

        void inspect() const;
        bool operator<(const Equipment& other);

        virtual string getType()=0 const;
        virtual void printInfo() const;

        void addIntervention(Intervention interv);
        Intervention* operator[](unsigned int index);
        double totalDowntime();
        string lastIntervention();

    protected:
        vector<Intervention> history;

    private:
        string equipmentId;
        string model;
        string site;
        string nextMaintenanceDate;
        int commissioningYear;
        double operatingHours;
        double failureRatePerYear;
        bool isUnderWarranty;

};

#endif // EQUIPMENT_H
