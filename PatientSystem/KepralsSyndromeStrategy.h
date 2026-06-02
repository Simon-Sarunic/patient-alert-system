#pragma once

#include "AlertLevelStrategy.h"

class KepralsSyndromeStrategy : public AlertLevelStrategy {
public:
	AlertLevel calculateAlertLevel(const Patient& patient, const Vitals& latest) const override;
};