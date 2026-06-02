#include "AndromedaStrainStrategy.h"

#include "Vitals.h"

AlertLevel AndromedaStrainStrategy::calculateAlertLevel(const Patient& patient, const Vitals& latest) const
{
	// TODO: implement Andromeda algorithm
	return AlertLevel::Green;
}