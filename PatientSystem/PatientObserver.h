#pragma once

class Patient;


class PatientObserver {
public:
	virtual ~PatientObserver() = default;

	virtual void onAlertLevelChanged(Patient& patient) = 0;
};