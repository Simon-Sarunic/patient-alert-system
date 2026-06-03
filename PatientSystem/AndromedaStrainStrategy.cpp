#include "AndromedaStrainStrategy.h"

#include "Vitals.h"

AlertLevel AndromedaStrainStrategy::calculateAlertLevel(const Patient& patient, const Vitals& latest) const
{
	int bp = latest.BP();
	if (bp > 140) {
		return AlertLevel::Red;
	}
	if (bp > 130) {
		return AlertLevel::Orange;
	}
	if (bp > 110) {
		return AlertLevel::Yellow;
	}
	return AlertLevel::Green;
}