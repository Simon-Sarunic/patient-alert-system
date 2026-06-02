#pragma once

#include "AlertLevelStrategy.h"

class AndromedaStrainStrategy : public AlertLevelStrategy {
public:
	AlertLevel calculateAlertLevel(const Patient& patient, const Vitals& latest) const override;
};