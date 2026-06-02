#include "KepralsSyndromeStrategy.h"

#include "Patient.h"
#include "Vitals.h"

AlertLevel KepralsSyndromeStrategy::calculateAlertLevel(const Patient& patient, const Vitals& latest) const
{
	// TODO: implement Kepral's algorithm
	return AlertLevel::Green;
}