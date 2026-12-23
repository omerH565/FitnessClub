#ifndef _FACILITY_H
#define _FACILITY_H

#include <iostream>

class Facility
{
protected:
	int areaSqm;

public:
	Facility(int areaSqm = 50);
	virtual ~Facility();

	int getAreaSqm() const { return areaSqm; }
	void setAreaSqm(int areaSqm);

	virtual double calcMaintenanceCost() const = 0; 
	virtual void toOs(std::ostream& os) const = 0;

	bool operator<(const Facility& other) const;

	friend std::ostream& operator<<(std::ostream& os, const Facility& f);
};

#endif