#ifndef _TRAININGSESSION_H
#define _TRAININGSESSION_H

#include <iostream>
#include "Member.h"
#include "Date.h"

class Trainer;

class TrainingSession
{
private:
	Member& trainee; 
	Trainer* coach; 
	Date sessionDate;
	int durationMin;

public:
	TrainingSession(Member& trainee, Trainer* coach, const Date& sessionDate, int durationMin = 60);

	const Member& getTrainee() const { return trainee; }
	const Trainer* getCoach() const { return coach; }
	const Date& getSessionDate() const { return sessionDate; }
	int getDurationMin() const { return durationMin; }

	void setCoach(Trainer* coach);
	void setDurationMin(int durationMin);

	friend std::ostream& operator<<(std::ostream& os, const TrainingSession& ts);
};

#endif