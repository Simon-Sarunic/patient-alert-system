#include "HospitalAlertObserver.h"

#include "HospitalAlertSystemFacade.h"

HospitalAlertObserver::HospitalAlertObserver(HospitalAlertSystemFacade* facade) :
	_facade(facade)
{
}

void HospitalAlertObserver::onAlertLevelChanged(Patient& patient)
{
	// the facade only sends if the level is Red
	_facade->sendAlertForPatient(&patient);
}