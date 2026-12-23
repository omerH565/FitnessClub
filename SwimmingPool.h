#ifndef _SWIMMINGPOOL_H
#define _SWIMMINGPOOL_H

#include "Facility.h"

class SwimmingPool : public Facility
{
private:
	double waterTemp;
	bool isIndoor;

public:
	SwimmingPool(int areaSqm = 200, double waterTemp = 27.5, bool isIndoor = true);

	double getWaterTemp() const { return waterTemp; }
	bool getIsIndoor() const { return isIndoor; }

	void setWaterTemp(double waterTemp);
	void setIsIndoor(bool isIndoor);

	virtual double calcMaintenanceCost() const override;
	virtual void toOs(std::ostream& os) const override;
};

#endif