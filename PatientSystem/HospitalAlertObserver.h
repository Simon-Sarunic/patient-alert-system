#pragma once

#include "PatientObserver.h"

class HospitalAlertSystemFacade;


class HospitalAlertObserver : public PatientObserver {
public:
	HospitalAlertObserver(HospitalAlertSystemFacade* facade);

	void onAlertLevelChanged(Patient& patient) override;

protected:
	HospitalAlertSystemFacade* _facade;
};