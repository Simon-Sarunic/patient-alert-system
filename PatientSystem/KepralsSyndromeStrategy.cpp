#include "KepralsSyndromeStrategy.h"

#include "Patient.h"
#include "Vitals.h"

AlertLevel KepralsSyndromeStrategy::calculateAlertLevel(const Patient& patient, const Vitals& latest) const
{
	int hr = latest.HR();
	int age = patient.age();
	if (age < 12 && hr > 120) {
		return AlertLevel::Red;
	}
	if (age >= 12 && hr > 100) {
		return AlertLevel::Red;
	}
	return AlertLevel::Green;
}