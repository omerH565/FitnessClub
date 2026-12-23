#ifndef _MEMBER_H
#define _MEMBER_H

#include "Person.h"
#include "Date.h"

class Member : virtual public Person
{
public:
	static const int MIN_LEVEL = 1;
	static const int MAX_LEVEL = 3;

protected:
	Date joinDate;
	int membershipLevel;

public:
	Member(const char* name, int id, const Address& address, const Date& joinDate, int membershipLevel = MIN_LEVEL);

	const Date& getJoinDate() const { return joinDate; }
	int getMembershipLevel() const { return membershipLevel; }

	void setMembershipLevel(int level);

	Member& operator++();

	virtual void printRole(std::ostream& os) const override;
	virtual void toOs(std::ostream& os) const override;
};

#endif
