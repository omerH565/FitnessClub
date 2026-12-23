#ifndef _GYMHALL_H
#define _GYMHALL_H

#include "Facility.h"

class GymHall : public Facility
{
private:
	int numMachines;

public:
	GymHall(int areaSqm = 100, int numMachines = 15);

	int getNumMachines() const { return numMachines; }
	void setNumMachines(int numMachines);

	virtual double calcMaintenanceCost() const override;
	virtual void toOs(std::ostream& os) const override;
};

#endif