#ifndef _ADDRESS_H
#define _ADDRESS_H

#include <iostream>

class Address
{
private:
	char* city;
	char* street;
	int houseNumber;

public:
	Address(const char* city = "Tel Aviv", const char* street = "Dizengoff", int houseNumber = 1);
	Address(const Address& other);            
	Address& operator=(const Address& other);
	~Address();

	const char* getCity() const { return city; }
	const char* getStreet() const { return street; }
	int getHouseNumber() const { return houseNumber; }

	void setCity(const char* city);
	void setStreet(const char* street);
	void setHouseNumber(int houseNumber);

	bool operator==(const Address& other) const;

	friend std::ostream& operator<<(std::ostream& os, const Address& addr);
};

#endif