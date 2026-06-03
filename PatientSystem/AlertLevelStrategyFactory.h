#pragma once

#include <memory>
#include <string>

#include "AlertLevelStrategy.h"


std::unique_ptr<AlertLevelStrategy> makeAlertLevelStrategyFor(const std::string& diagnosis);