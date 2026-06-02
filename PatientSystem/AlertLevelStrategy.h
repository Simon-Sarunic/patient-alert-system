#pragma once

#include "PatientAlertLevels.h"


class Patient;
class Vitals;


class AlertLevelStrategy {
public:
	virtual ~AlertLevelStrategy() = default;

	virtual AlertLevel calculateAlertLevel(const Patient& patient, const Vitals& latest) const = 0;
};