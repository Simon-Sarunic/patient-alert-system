#include "CordycepsBrainInfectionStrategy.h"

#include "Vitals.h"

AlertLevel CordycepsBrainInfectionStrategy::calculateAlertLevel(const Patient& patient, const Vitals& latest) const
{
	// TODO: implement Cordyceps algorithm
	return AlertLevel::Green;
}