#ifndef _FITNESSCLUB_H
#define _FITNESSCLUB_H

#include <iostream>
#include "Address.h"
#include "Facility.h"
#include "Person.h"
#include "TrainingSession.h"

class FitnessClub
{
public:
	static const int DEFAULT_FACILITY_CAP = 20;
	static const int DEFAULT_PEOPLE_CAP = 50;
	static const int DEFAULT_SESSION_CAP = 100;

private:
	char* clubName;
	Address location;
	Facility** facilities;  
	int facilityCount;
	int facilityCapacity;
	Person** people;
	int peopleCount;
	int peopleCapacity;
	TrainingSession** sessions;  
	int sessionCount;
	int sessionCapacity;

	FitnessClub(const FitnessClub& other) = delete;
	FitnessClub& operator=(const FitnessClub& other) = delete;

public:
	FitnessClub(const char* clubName, const Address& location,
				int facilityCapacity = DEFAULT_FACILITY_CAP,
				int peopleCapacity = DEFAULT_PEOPLE_CAP,
				int sessionCapacity = DEFAULT_SESSION_CAP);
	~FitnessClub();

	const char* getClubName() const { return clubName; }
	const Address& getLocation() const { return location; }
	int getFacilityCount() const { return facilityCount; }
	int getPeopleCount() const { return peopleCount; }
	int getSessionCount() const { return sessionCount; }

	void setClubName(const char* clubName);
	double calcTotalMaintenanceCost() const;
	Person* findPersonById(int id) const;

	FitnessClub& operator+=(Facility* newFacility);
	FitnessClub& operator+=(Person* newPerson);
	FitnessClub& operator+=(TrainingSession* newSession);
	const Facility* operator[](int index) const;

	friend std::ostream& operator<<(std::ostream& os, const FitnessClub& club);
};

#endif