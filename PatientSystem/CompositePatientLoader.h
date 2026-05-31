#pragma once

#include <memory>
#include <vector>

#include "AbstractPatientDatabaseLoader.h"


class CompositePatientLoader : public AbstractPatientDatabaseLoader {
public:
	void addLoader(std::unique_ptr<AbstractPatientDatabaseLoader> loader);

	void initialiseConnection() override;
	void loadPatients(std::vector<Patient*>& patientIn) override;
	void closeConnection() override;

protected:
	std::vector<std::unique_ptr<AbstractPatientDatabaseLoader>> _loaders;
};