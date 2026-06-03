#include "CordycepsBrainInfectionStrategy.h"

#include "Vitals.h"

AlertLevel CordycepsBrainInfectionStrategy::calculateAlertLevel(const Patient& patient, const Vitals& latest) const
{
	int rr = latest.RR();
	if (rr > 40) {
		return AlertLevel::Red;
	}
	if (rr > 30) {
		return AlertLevel::Orange;
	}
	if (rr > 20) {
		return AlertLevel::Yellow;
	}
	return AlertLevel::Green;
}