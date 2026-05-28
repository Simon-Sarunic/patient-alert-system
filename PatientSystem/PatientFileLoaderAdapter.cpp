#include "PatientFileLoaderAdapter.h"

#include "Patient.h"

using namespace std;


PatientFileLoaderAdapter::PatientFileLoaderAdapter(const std::string& file) :
	_file(file)
{
}

void PatientFileLoaderAdapter::initialiseConnection()
{
}

void PatientFileLoaderAdapter::loadPatients(std::vector<Patient*>& patientIn)
{
	// run the file loader and copy its patients into the vector
	vector<Patient*> loaded = _fileLoader.loadPatientFile(_file);
	for (Patient* p : loaded) {
		patientIn.push_back(p);
	}
}

void PatientFileLoaderAdapter::closeConnection()
{
}