#include "GPNotificationObserver.h"

#include "GPNotificationSystemFacade.h"

GPNotificationObserver::GPNotificationObserver(GPNotificationSystemFacade* facade) :
	_facade(facade)
{
}

void GPNotificationObserver::onAlertLevelChanged(Patient& patient)
{
	// the facade only notifies if the level is Red
	_facade->sendGPNotificationForPatient(&patient);
}