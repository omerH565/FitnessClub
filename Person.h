#ifndef _PERSON_H
#define _PERSON_H

#include <iostream>
#include "Address.h"

class Person
{
protected:
	char* name;
	int id;
	Address address;

public:
	Person(const char* name, int id, const Address& address);
	Person(const Person& other);
	Person& operator=(const Person& other);
	virtual ~Person();

	const char* getName() const { return name; }
	int getId() const { return id; }
	const Address& getAddress() const { return address; }

	void setName(const char* name);
	void setAddress(const Address& address);

	virtual void printRole(std::ostream& os) const = 0;
	virtual void toOs(std::ostream& os) const = 0;

	bool operator==(const Person& other) const;

	friend std::ostream& operator<<(std::ostream& os, const Person& p);
};

#endif
