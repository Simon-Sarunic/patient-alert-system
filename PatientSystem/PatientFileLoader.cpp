#include "PatientFileLoader.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

#include "Patient.h"
#include "Vitals.h"

using namespace std;


std::vector<Patient*> PatientFileLoader::loadPatientFile(const std::string& file)
{
	vector<Patient*> patients{};

	ifstream inFile(file);
	if (inFile.is_open()) {
		string line;
		while (getline(inFile, line)) {
			if (line.empty()) {
				continue;
			}

			// split the line into pipe delimited fields:
			// uid | Last,First | dd-mm-yyyy | Diagnosis | vitalsRecords
			vector<string> fields;
			stringstream lineStream(line);
			string field;
			while (getline(lineStream, field, '|')) {
				fields.push_back(field);
			}

			// we need at least uid, name, birthday, diagnosis
			if (fields.size() < 4) {
				continue;
			}

			// parse the name "Last,First"; skip the line if the name is malformed
			string lastName;
			string firstName;
			stringstream nameStream(fields[1]);
			getline(nameStream, lastName, ',');
			getline(nameStream, firstName, ',');
			if (lastName.empty() || firstName.empty()) {
				continue;
			}

			// parse the birthday (dd-mm-yyyy)
			tm birthday{ };
			istringstream dateStream(fields[2]);
			dateStream >> get_time(&birthday, "%d-%m-%Y");

			// create the patient and set their diagnosis
			Patient* patient = new Patient(firstName, lastName, birthday);
			patient->addDiagnosis(fields[3]);

			// parse any historical vitals records (field 5, optional)
			// these are historical, so we use addVitals (which does NOT recalculate the alert level)
			if (fields.size() >= 5 && !fields[4].empty()) {
				stringstream vitalsStream(fields[4]);
				string record;
				while (getline(vitalsStream, record, ';')) {
					if (record.empty()) {
						continue;
					}
					// record is "BT,BP,HR,RR"
					vector<string> values;
					stringstream recordStream(record);
					string value;
					while (getline(recordStream, value, ',')) {
						if (!value.empty()) {
							values.push_back(value);
						}
					}
					if (values.size() >= 4) {
						float bt = stof(values[0]);
						int bp = stoi(values[1]);
						int hr = stoi(values[2]);
						int rr = stoi(values[3]);
						patient->addVitals(new Vitals(bt, bp, hr, rr));
					}
				}
			}

			patients.push_back(patient);
		}
	}

	return patients;
}