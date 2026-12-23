#ifndef _CERTIFICATE_H
#define _CERTIFICATE_H

#include <iostream>

class Certificate
{
private:
	char* certName;
	int certYear;

public:
	Certificate(const char* certName = "General Fitness", int certYear = 2024);
	Certificate(const Certificate& other);          
	Certificate& operator=(const Certificate& other);
	~Certificate();

	const char* getCertName() const { return certName; }
	int getCertYear() const { return certYear; }

	void setCertName(const char* certName);
	void setCertYear(int certYear);

	friend std::ostream& operator<<(std::ostream& os, const Certificate& cert);
};

#endif