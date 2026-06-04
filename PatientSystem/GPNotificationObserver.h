#pragma once

#include "PatientObserver.h"

class GPNotificationSystemFacade;


class GPNotificationObserver : public PatientObserver {
public:
	GPNotificationObserver(GPNotificationSystemFacade* facade);

	void onAlertLevelChanged(Patient& patient) override;

protected:
	GPNotificationSystemFacade* _facade;
};