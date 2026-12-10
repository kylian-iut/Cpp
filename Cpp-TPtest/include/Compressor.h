#ifndef COMPRESSOR_H
#define COMPRESSOR_H
#include <string>

using namespace std;

class Compressor : public Equipment
{
    public:
        Compressor();
        Compressor(string id, string _model, string _site, string maintDate, int year,
            double operHours, double failRate, bool warranty, int _stageCount);
        virtual ~Compressor();

        string getType() const override;
        void printInfo() const override;

    protected:

    private:
        int stageCount;
};

#endif // COMPRESSOR_H
