#include "DefaultAlertLevelStrategy.h"

AlertLevel DefaultAlertLevelStrategy::calculateAlertLevel(const Patient& patient, const Vitals& latest) const
{
	return AlertLevel::Green;
}