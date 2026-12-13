#include "databaseComponent.hpp"

namespace service {


std::string DatabaseComponent::getCustomersBalances(const std::string& errorPrefix)
{
	std::vector<models::BalanceDTO> balanceDTOs = bankAccountsRepository_.getCustomersBalances();

	json::ValueBuilder builder;
	builder["customers_balances"] = balanceDTOs;
	json::Value jsonValue = builder.ExtractValue();

	return userver::formats::json::ToString(jsonValue);
}

	
}  // service
