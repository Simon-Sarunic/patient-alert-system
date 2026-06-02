#pragma once

#include "AlertLevelStrategy.h"

class DefaultAlertLevelStrategy : public AlertLevelStrategy {
public:
	AlertLevel calculateAlertLevel(const Patient& patient, const Vitals& latest) const override;
};