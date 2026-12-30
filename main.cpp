#include <iostream>
#include <cstdio>
#include <exception>
#include "FitnessClub.h"
#include "Address.h"
#include "Date.h"
#include "Certificate.h"
#include "GymHall.h"
#include "SwimmingPool.h"
#include "Member.h"
#include "Employee.h"
#include "Trainer.h"
#include "TrainingSession.h"

using namespace std;

// Input helpers
void clearInputLine();
bool hasOnlyWhitespaceLeft();
void readLine(const char* prompt, char* buffer, int bufferSize);
int readInt(const char* prompt);
double readDouble(const char* prompt);
bool readYesNo(const char* prompt);
Date readDate(const char* label);
Address readAddress(const char* label);
Certificate readCertificate();
int readMembershipLevel();
Employee::eRole readEmployeeRole();
bool isIdAvailable(const FitnessClub& club, int id);

// Menu actions
void showMenu();
void handleAddFacility(FitnessClub& club);
void handleAddMember(FitnessClub& club);
void handleAddEmployeeOrTrainer(FitnessClub& club);
void handleAddSession(FitnessClub& club);
void handleShowFacilities(const FitnessClub& club);
void handleShowPeopleAndSessions(const FitnessClub& club);
void handleOperatorActions(FitnessClub& club);

int main()
{
	const int MAX_CLUB_NAME_LEN = 100;
	const int ACTION_ADD_FACILITY = 1;
	const int ACTION_ADD_MEMBER = 2;
	const int ACTION_ADD_STAFF = 3;
	const int ACTION_ADD_SESSION = 4;
	const int ACTION_SHOW_FACILITIES = 5;
	const int ACTION_SHOW_PEOPLE = 6;
	const int ACTION_OPERATORS = 7;
	const int ACTION_EXIT = 8;

	try
	{
		char clubName[MAX_CLUB_NAME_LEN];
		cout << "=== FitnessClub System Setup ===\n";
		readLine("Enter club name: ", clubName, MAX_CLUB_NAME_LEN);
		Address clubAddress = readAddress("Club Branch Address");

		FitnessClub club(clubName, clubAddress);
		bool running = true;

		while (running)
		{
			showMenu();
			int choice = readInt("Choose action (1-8): ");

			try
			{
				switch (choice)
				{
				case ACTION_ADD_FACILITY:
					handleAddFacility(club);
					break;
				case ACTION_ADD_MEMBER:
					handleAddMember(club);
					break;
				case ACTION_ADD_STAFF:
					handleAddEmployeeOrTrainer(club);
					break;
				case ACTION_ADD_SESSION:
					handleAddSession(club);
					break;
				case ACTION_SHOW_FACILITIES:
					handleShowFacilities(club);
					break;
				case ACTION_SHOW_PEOPLE:
					handleShowPeopleAndSessions(club);
					break;
				case ACTION_OPERATORS:
					handleOperatorActions(club);
					break;
				case ACTION_EXIT:
					running = false;
					cout << "Exiting system and releasing all memory...\n";
					break;
				default:
					cout << "Invalid choice. Please enter a number between 1 and 8.\n";
					break;
				}
			}
			catch (const char* errorMsg)
			{
				cout << "Error: " << errorMsg << "\n";
			}
			catch (const exception& e)
			{
				cout << "Error: " << e.what() << "\n";
			}
			catch (...)
			{
				cout << "An unexpected error occurred during this operation.\n";
			}
		}
	}
	catch (const char* errorMsg)
	{
		cout << "Initialization error: " << errorMsg << "\n";
		return 1;
	}
	catch (const exception& e)
	{
		cout << "Initialization error: " << e.what() << "\n";
		return 1;
	}
	catch (...)
	{
		cout << "Unexpected initialization error.\n";
		return 1;
	}

	return 0;
}

// ==================== Input Helper Functions ====================

void clearInputLine()
{
	int ch = 0;
	while ((ch = cin.get()) != '\n' && ch != EOF)
	{
	}
}

bool hasOnlyWhitespaceLeft()
{
	int ch = cin.peek();
	while (ch == ' ' || ch == '\t' || ch == '\r')
	{
		cin.get();
		ch = cin.peek();
	}
	return ch == '\n' || ch == EOF;
}

void readLine(const char* prompt, char* buffer, int bufferSize)
{
	while (true)
	{
		cout << prompt;
		cin.getline(buffer, bufferSize);

		if (cin.eof())
		{
			throw "Input stream ended unexpectedly.";
		}

		if (cin.fail())
		{
			cin.clear();
			clearInputLine();
			cout << "Input is too long (max " << (bufferSize - 1) << " chars). Please try again.\n";
			continue;
		}

		if (buffer[0] == '\0')
		{
			cout << "Input cannot be empty. Please try again.\n";
			continue;
		}

		return;
	}
}

int readInt(const char* prompt)
{
	int value = 0;
	while (true)
	{
		cout << prompt;
		if ((cin >> value) && hasOnlyWhitespaceLeft())
		{
			clearInputLine();
			return value;
		}

		if (cin.eof())
		{
			throw "Input stream ended unexpectedly.";
		}

		cin.clear();
		clearInputLine();
		cout << "Invalid integer input. Please try again.\n";
	}
}

double readDouble(const char* prompt)
{
	double value = 0.0;
	while (true)
	{
		cout << prompt;
		if ((cin >> value) && hasOnlyWhitespaceLeft())
		{
			clearInputLine();
			return value;
		}

		if (cin.eof())
		{
			throw "Input stream ended unexpectedly.";
		}

		cin.clear();
		clearInputLine();
		cout << "Invalid decimal input. Please try again.\n";
	}
}

bool readYesNo(const char* prompt)
{
	const int ANSWER_BUF_SIZE = 16;
	char answer[ANSWER_BUF_SIZE];

	while (true)
	{
		readLine(prompt, answer, ANSWER_BUF_SIZE);
		if ((answer[0] == 'y' || answer[0] == 'Y') && answer[1] == '\0')
		{
			return true;
		}
		if ((answer[0] == 'n' || answer[0] == 'N') && answer[1] == '\0')
		{
			return false;
		}
		cout << "Please enter y or n.\n";
	}
}

Date readDate(const char* label)
{
	cout << "--- " << label << " ---\n";
	int day = readInt("Day: ");
	int month = readInt("Month: ");
	int year = readInt("Year: ");
	return Date(day, month, year);
}

Address readAddress(const char* label)
{
	const int MAX_TEXT_LEN = 100;
	char city[MAX_TEXT_LEN];
	char street[MAX_TEXT_LEN];

	cout << "--- " << label << " ---\n";
	readLine("City: ", city, MAX_TEXT_LEN);
	readLine("Street: ", street, MAX_TEXT_LEN);
	int houseNumber = readInt("House number: ");
	return Address(city, street, houseNumber);
}

Certificate readCertificate()
{
	const int MAX_TEXT_LEN = 100;
	char certName[MAX_TEXT_LEN];

	cout << "--- Trainer Certificate ---\n";
	readLine("Certificate name: ", certName, MAX_TEXT_LEN);
	int certYear = readInt("Certificate year: ");
	return Certificate(certName, certYear);
}

int readMembershipLevel()
{
	cout << "Membership level (" << Member::MIN_LEVEL << "=Basic, 2=Premium, "
		 << Member::MAX_LEVEL << "=VIP)\n";
	return readInt("Level: ");
}

Employee::eRole readEmployeeRole()
{
	const int CHOICE_RECEPTION = 1;
	const int CHOICE_MAINTENANCE = 2;
	const int CHOICE_CLEANING = 3;

	while (true)
	{
		cout << "Select employee role:\n";
		cout << "  " << CHOICE_RECEPTION << ". Reception\n";
		cout << "  " << CHOICE_MAINTENANCE << ". Maintenance\n";
		cout << "  " << CHOICE_CLEANING << ". Cleaning\n";
		int choice = readInt("Choice: ");

		switch (choice)
		{
		case CHOICE_RECEPTION:
			return Employee::RECEPTION;
		case CHOICE_MAINTENANCE:
			return Employee::MAINTENANCE;
		case CHOICE_CLEANING:
			return Employee::CLEANING;
		default:
			cout << "Invalid role choice. Please try again.\n";
			break;
		}
	}
}

bool isIdAvailable(const FitnessClub& club, int id)
{
	return club.findPersonById(id) == nullptr;
}

// ==================== Menu Display & Action Handlers ====================

void showMenu()
{
	cout << "\n========================================\n";
	cout << "      FitnessClub Management Menu\n";
	cout << "========================================\n";
	cout << "1. Add facility (GymHall / SwimmingPool)\n";
	cout << "2. Register new member\n";
	cout << "3. Add employee or certified trainer\n";
	cout << "4. Schedule personal training session\n";
	cout << "5. Show facilities & maintenance costs\n";
	cout << "6. Show people & training sessions\n";
	cout << "7. Compare facilities / people / upgrade member\n";
	cout << "8. Exit\n";
	cout << "========================================\n";
}

void handleAddFacility(FitnessClub& club)
{
	const int TYPE_GYM_HALL = 1;
	const int TYPE_POOL = 2;

	cout << "\n[1] Add Facility\n";
	cout << "  " << TYPE_GYM_HALL << ". Gym Hall\n";
	cout << "  " << TYPE_POOL << ". Swimming Pool\n";
	int typeChoice = readInt("Facility type: ");

	if (typeChoice != TYPE_GYM_HALL && typeChoice != TYPE_POOL)
	{
		throw "Invalid facility type selected.";
	}

	int areaSqm = readInt("Area (sqm): ");
	Facility* newFacility = nullptr;

	if (typeChoice == TYPE_GYM_HALL)
	{
		int numMachines = readInt("Number of machines: ");
		newFacility = new GymHall(areaSqm, numMachines);
	}
	else
	{
		double waterTemp = readDouble("Water temperature (C): ");
		bool isIndoor = readYesNo("Is indoor? (y/n): ");
		newFacility = new SwimmingPool(areaSqm, waterTemp, isIndoor);
	}

	try
	{
		club += newFacility;
		cout << "Facility added successfully.\n";
	}
	catch (...)
	{
		delete newFacility;
		throw;
	}
}

void handleAddMember(FitnessClub& club)
{
	const int MAX_NAME_LEN = 100;
	char name[MAX_NAME_LEN];

	cout << "\n[2] Register Member\n";
	readLine("Full name: ", name, MAX_NAME_LEN);
	int id = readInt("ID number: ");
	if (!isIdAvailable(club, id))
	{
		throw "A person with this ID already exists in the club.";
	}

	Address address = readAddress("Member Address");
	Date joinDate = readDate("Join Date");
	int level = readMembershipLevel();

	Person* newMember = new Member(name, id, address, joinDate, level);

	try
	{
		club += newMember;
		cout << "Member registered successfully.\n";
	}
	catch (...)
	{
		delete newMember;
		throw;
	}
}

void handleAddEmployeeOrTrainer(FitnessClub& club)
{
	const int TYPE_EMPLOYEE = 1;
	const int TYPE_TRAINER = 2;
	const int MAX_NAME_LEN = 100;
	char name[MAX_NAME_LEN];

	cout << "\n[3] Add Employee / Trainer\n";
	cout << "  " << TYPE_EMPLOYEE << ". Regular Employee\n";
	cout << "  " << TYPE_TRAINER << ". Certified Trainer\n";
	int typeChoice = readInt("Choice: ");

	if (typeChoice != TYPE_EMPLOYEE && typeChoice != TYPE_TRAINER)
	{
		throw "Invalid staff type selected.";
	}

	readLine("Full name: ", name, MAX_NAME_LEN);
	int id = readInt("ID number: ");
	if (!isIdAvailable(club, id))
	{
		throw "A person with this ID already exists in the club.";
	}

	Address address = readAddress("Address");
	double hourlyWage = readDouble("Hourly wage (NIS): ");

	Person* newPerson = nullptr;

	if (typeChoice == TYPE_EMPLOYEE)
	{
		Employee::eRole role = readEmployeeRole();
		newPerson = new Employee(name, id, address, hourlyWage, role);
	}
	else
	{
		Date joinDate = readDate("Membership Join Date");
		int level = readMembershipLevel();
		Certificate cert = readCertificate();
		int maxSessions = readInt("Max personal training sessions: ");
		newPerson = new Trainer(name, id, address, hourlyWage, joinDate, level, cert, maxSessions);
	}

	try
	{
		club += newPerson;
		cout << "Staff member added successfully.\n";
	}
	catch (...)
	{
		delete newPerson;
		throw;
	}
}

void handleAddSession(FitnessClub& club)
{
	cout << "\n[4] Schedule Personal Training Session\n";
	int traineeId = readInt("Trainee ID: ");
	Member* trainee = dynamic_cast<Member*>(club.findPersonById(traineeId));

	if (trainee == nullptr)
	{
		throw "No member (or trainer with membership) found with this ID.";
	}

	Trainer* coach = nullptr;
	if (readYesNo("Assign a trainer now? (y/n): "))
	{
		int coachId = readInt("Trainer ID: ");
		coach = dynamic_cast<Trainer*>(club.findPersonById(coachId));

		if (coach == nullptr)
		{
			throw "No trainer found with this ID.";
		}
		if (coach->getSessionCount() >= coach->getMaxSessions())
		{
			throw "Selected trainer has reached maximum scheduled sessions.";
		}
	}

	Date sessionDate = readDate("Session Date");
	int durationMin = readInt("Duration (minutes): ");

	TrainingSession* session = new TrainingSession(*trainee, coach, sessionDate, durationMin);

	try
	{
		club += session;
	}
	catch (...)
	{
		delete session;
		throw;
	}

	if (coach != nullptr)
	{
		*coach += session;
	}

	cout << "Training session scheduled successfully.\n";
}

void handleShowFacilities(const FitnessClub& club)
{
	cout << "\n[5] Club Facilities & Maintenance Costs\n";
	int count = club.getFacilityCount();

	if (count == 0)
	{
		cout << "No facilities registered in the club.\n";
		return;
	}

	for (int i = 0; i < count; i++)
	{
		const Facility* facility = club[i];
		if (facility != nullptr)
		{
			cout << "  [" << i << "] " << *facility
				 << " | Monthly Cost: " << facility->calcMaintenanceCost() << " NIS\n";
		}
	}
	cout << "Total monthly maintenance cost: " << club.calcTotalMaintenanceCost() << " NIS\n";
}

void handleShowPeopleAndSessions(const FitnessClub& club)
{
	cout << "\n[6] Club Snapshot (People & Sessions)\n";
	cout << club << "\n";

	if (readYesNo("Inspect a specific person's role / trainer schedule by ID? (y/n): "))
	{
		int id = readInt("Enter ID: ");
		const Person* person = club.findPersonById(id);

		if (person == nullptr)
		{
			throw "No person found with this ID.";
		}

		cout << *person << "\n";
		person->printRole(cout);
		cout << "\n";

		const Trainer* trainer = dynamic_cast<const Trainer*>(person);
		if (trainer != nullptr)
		{
			int sessionCount = trainer->getSessionCount();
			cout << "Scheduled sessions (" << sessionCount << "/" << trainer->getMaxSessions() << "):\n";
			for (int i = 0; i < sessionCount; i++)
			{
				const TrainingSession* session = (*trainer)[i];
				if (session != nullptr)
				{
					cout << "  " << (i + 1) << ". " << *session << "\n";
				}
			}
		}
	}
}

void handleOperatorActions(FitnessClub& club)
{
	const int OP_COMPARE_FACILITIES = 1;
	const int OP_UPGRADE_MEMBER = 2;
	const int OP_COMPARE_PEOPLE = 3;

	cout << "\n[7] Operator Actions\n";
	cout << "  " << OP_COMPARE_FACILITIES << ". Compare two facilities' maintenance cost ([] and <)\n";
	cout << "  " << OP_UPGRADE_MEMBER << ". Upgrade member level by ID (++)\n";
	cout << "  " << OP_COMPARE_PEOPLE << ". Compare two people by ID (==)\n";
	int subChoice = readInt("Choice: ");

	if (subChoice == OP_COMPARE_FACILITIES)
	{
		if (club.getFacilityCount() < 2)
		{
			throw "At least two facilities are required for comparison.";
		}

		int firstIndex = readInt("First facility index: ");
		int secondIndex = readInt("Second facility index: ");
		const Facility* first = club[firstIndex];
		const Facility* second = club[secondIndex];

		if (first == nullptr || second == nullptr)
		{
			throw "Invalid facility index.";
		}

		if (*first < *second)
		{
			cout << "Facility [" << firstIndex << "] is cheaper to maintain than facility ["
				 << secondIndex << "].\n";
		}
		else if (*second < *first)
		{
			cout << "Facility [" << secondIndex << "] is cheaper to maintain than facility ["
				 << firstIndex << "].\n";
		}
		else
		{
			cout << "Both facilities have the same monthly maintenance cost.\n";
		}
	}
	else if (subChoice == OP_UPGRADE_MEMBER)
	{
		int id = readInt("Member ID to upgrade: ");
		Member* member = dynamic_cast<Member*>(club.findPersonById(id));

		if (member == nullptr)
		{
			throw "No member found with this ID.";
		}

		++(*member);
		cout << "Membership upgraded! New level: " << member->getMembershipLevel() << "\n";
	}
	else if (subChoice == OP_COMPARE_PEOPLE)
	{
		int firstId = readInt("First person ID: ");
		int secondId = readInt("Second person ID: ");
		const Person* first = club.findPersonById(firstId);
		const Person* second = club.findPersonById(secondId);

		if (first == nullptr || second == nullptr)
		{
			throw "One or both IDs were not found in the club.";
		}

		if (*first == *second)
		{
			cout << "Both entries represent the same person.\n";
		}
		else
		{
			cout << "The two entries represent different people.\n";
		}
	}
	else
	{
		throw "Invalid operator action choice.";
	}
}
