#include "PatientManagementSystem.h"

#include <iostream>
#include <map>
#include <tuple>

#include "Patient.h"
#include "CompositePatientLoader.h"
#include "PatientDatabaseLoader.h"
#include "Vitals.h"

#include "GPNotificationSystemFacade.h"
#include "HospitalAlertSystemFacade.h"

#include "PatientFileLoaderAdapter.h"

#include "AlertLevelStrategyFactory.h"

#include "HospitalAlertObserver.h"
#include "GPNotificationObserver.h"

using namespace std;


PatientManagementSystem::PatientManagementSystem() :
	_hospitalAlertSystem(std::make_unique<HospitalAlertSystemFacade>()),
	_gpNotificationSystem(std::make_unique<GPNotificationSystemFacade>())
{
	// default to loading from the database and the file (database first)
	auto composite = std::make_unique<CompositePatientLoader>();
	composite->addLoader(std::make_unique<PatientDatabaseLoader>());
	composite->addLoader(std::make_unique<PatientFileLoaderAdapter>("patients.txt"));
	_patientDatabaseLoader = std::move(composite);

	// to switch loaders, replace the block above with one of these:
	//   _patientDatabaseLoader = std::make_unique<PatientDatabaseLoader>();                    // database only
	//   _patientDatabaseLoader = std::make_unique<PatientFileLoaderAdapter>("patients.txt");   // file only

	_patientDatabaseLoader->initialiseConnection();
}

PatientManagementSystem::~PatientManagementSystem()
{
	_patientDatabaseLoader->closeConnection();

	// clear patient memory
	for (Patient* p : _patients) {
		delete p;
	}
}

void PatientManagementSystem::init()
{
	_patientDatabaseLoader->loadPatients(_patients);
	// create observer wrappers around the existing facades
	_hospitalObserver = std::make_unique<HospitalAlertObserver>(_hospitalAlertSystem.get());
	_gpObserver = std::make_unique<GPNotificationObserver>(_gpNotificationSystem.get());
	for (Patient* p : _patients) {
		_patientLookup[p->uid()] = p;
		// give each patient the alert strategy for their disease
		p->setAlertLevelStrategy(makeAlertLevelStrategyFor(p->primaryDiagnosis()));
		// register the hospital and GP observers (hospital first then GP)
		p->addObserver(_hospitalObserver.get());
		p->addObserver(_gpObserver.get());
	}
}

void PatientManagementSystem::run()
{
	printWelcomeMessage();

	bool running = true;
	while (running) {
		printMainMenu();
		int option = 0;
		cin >> option;

		// handle basic errors
		if (cin.bad()) {
			cin.clear();
			cin.ignore();
			continue;
		}

		// switch based on the selected option
		switch (option) {
		case 1:
			printPatients();
			break;
		case 2:
			addVitalsRecord();
			break;
		case 3:
			running = false;
			break;
		}
	}
}

void PatientManagementSystem::addVitalsRecord()
{
	cout << "Patients" << endl;
	printPatients();
	cout << endl;
	cout << "Enter the patient ID to declare vitals for > ";

	string pid{ "" };
	cin >> pid;
	if (_patientLookup.count(pid)) {
		float bodyTemperature;
		int bloodPressure;
		int heartRate;
		int respitoryRate;

		cout << "enter body temperature: ";
		cin >> bodyTemperature;
		cout << "enter blood pressure: ";
		cin >> bloodPressure;
		cout << "enter heart rate: ";
		cin >> heartRate;
		cout << "enter respitory rate: ";
		cin >> respitoryRate;

		Vitals* v = new Vitals(bodyTemperature, bloodPressure, heartRate, respitoryRate);
		_patientLookup[pid]->recordNewVitals(v);
	}
	else {
		cout << "Patient not found" << endl;
	}
}

void PatientManagementSystem::printWelcomeMessage() const
{
	cout << "WELCOME TO HEALTHCO 3000" << endl;
	cout << "------------------------" << endl;
}

void PatientManagementSystem::printMainMenu() const
{
	cout << endl << "Select an option:" << endl;
	cout << "1. List patients" << endl;
	cout << "2. Add vitals record" << endl;
	cout << "3. Quit" << endl;
	cout << "> ";
}

void PatientManagementSystem::printPatients() const
{
	for (Patient* p : _patients) {
		std::cout << *p << std::endl;
	}
}