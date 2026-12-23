#ifndef _TRAINER_H
#define _TRAINER_H

#include "Employee.h"
#include "Member.h"
#include "Certificate.h"

class TrainingSession;

class Trainer : public Employee, public Member
{
public:
	static const int DEFAULT_MAX_SESSIONS = 10;

private:
	Certificate cert;
	TrainingSession** schedule;
	int sessionCount;
	int maxSessions;

public:
	Trainer(const char* name, int id, const Address& address, double hourlyWage,
		const Date& joinDate, int membershipLevel, const Certificate& cert,
		int maxSessions = DEFAULT_MAX_SESSIONS);
	Trainer(const Trainer& other);
	Trainer& operator=(const Trainer& other);
	~Trainer();

	const Certificate& getCertificate() const { return cert; }
	int getSessionCount() const { return sessionCount; }
	int getMaxSessions() const { return maxSessions; }

	void setCertificate(const Certificate& cert);

	Trainer& operator+=(TrainingSession* session);
	const TrainingSession* operator[](int index) const;

	virtual void printRole(std::ostream& os) const override;
	virtual void toOs(std::ostream& os) const override;
};

#endif