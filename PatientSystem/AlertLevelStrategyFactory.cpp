#include "AlertLevelStrategyFactory.h"

#include "Patient.h"   // for the Diagnosis string constants

#include "CordycepsBrainInfectionStrategy.h"
#include "KepralsSyndromeStrategy.h"
#include "AndromedaStrainStrategy.h"
#include "DefaultAlertLevelStrategy.h"

using namespace std;


std::unique_ptr<AlertLevelStrategy> makeAlertLevelStrategyFor(const std::string& diagnosis)
{
	if (diagnosis == Diagnosis::CORDYCEPS_BRAIN_INFECTION) {
		return make_unique<CordycepsBrainInfectionStrategy>();
	}
	if (diagnosis == Diagnosis::KEPRALS_SYNDROME) {
		return make_unique<KepralsSyndromeStrategy>();
	}
	if (diagnosis == Diagnosis::ANDROMEDA_STRAIN) {
		return make_unique<AndromedaStrainStrategy>();
	}
	return make_unique<DefaultAlertLevelStrategy>();
}