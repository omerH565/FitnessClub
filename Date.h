#ifndef _DATE_H
#define _DATE_H

#include <iostream>

class Date
{
private:
	int day;
	int month;
	int year;

public:
	Date(int day = 1, int month = 1, int year = 2026);

	int getDay() const { return day; }
	int getMonth() const { return month; }
	int getYear() const { return year; }

	void setDay(int day);
	void setMonth(int month);
	void setYear(int year);

	bool operator==(const Date& other) const;
	bool operator<(const Date& other) const;

	friend std::ostream& operator<<(std::ostream& os, const Date& d);
};

#endif