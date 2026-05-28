#pragma once

#include <string>
#include <vector>

#include "AbstractPatientDatabaseLoader.h"
#include "PatientFileLoader.h"


class PatientFileLoaderAdapter : public AbstractPatientDatabaseLoader {
public:
	PatientFileLoaderAdapter(const std::string& file = "patients.txt");

	void initialiseConnection() override;
	void loadPatients(std::vector<Patient*>& patientIn) override;
	void closeConnection() override;

protected:
	PatientFileLoader _fileLoader;
	std::string _file;
};