#pragma once

#include "AlertLevelStrategy.h"

class CordycepsBrainInfectionStrategy : public AlertLevelStrategy {
public:
	AlertLevel calculateAlertLevel(const Patient& patient, const Vitals& latest) const override;
};