#ifndef _EMPLOYEE_H
#define _EMPLOYEE_H

#include "Person.h"

class Employee : virtual public Person
{
public:
	enum eRole { RECEPTION, MAINTENANCE, CLEANING, COACHING };

protected:
	double hourlyWage;
	eRole role;

public:
	Employee(const char* name, int id, const Address& address, double hourlyWage = 50.0, eRole role = RECEPTION);

	double getHourlyWage() const { return hourlyWage; }
	eRole getRole() const { return role; }

	void setHourlyWage(double wage);
	void setRole(eRole role);

	virtual void printRole(std::ostream& os) const override;
	virtual void toOs(std::ostream& os) const override;
};

#endif