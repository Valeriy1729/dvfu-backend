#include "databaseComponent.hpp"

namespace service {


std::string DatabaseComponent::topUpBalance(const std::string& name,
	Money_t moneyAmount, const std::string& errorPrefix)
{
	if(moneyAmount <= 0)
		helpers::_throwBadRequestError("Money amount must be positive", errorPrefix);

	postgres::Transaction transaction = pgCluster_->Begin(
		"customer_creation_transaction",
		postgres::ClusterHostType::kMaster,
		postgres::Transaction::RW
	);

	int countWithName = customersRepository_.getCountWithName(transaction, name);
	if(countWithName == 0)
		helpers::_throwBadRequestError(
			fmt::format("No such customer with name '{}'", name), errorPrefix
		);
	
	Money_t currMoneyAmount = bankAccountsRepository_.getMoneyAmountByCustomerName(
		transaction, name);
	if(moneyAmount > std::numeric_limits<Money_t>::max() - currMoneyAmount)
		helpers::_throwConflictError("Maximum balance exceeded", errorPrefix);

	Money_t newMoneyAmount = bankAccountsRepository_.addMoneyToCustomer(
		transaction, name, moneyAmount);

	json::ValueBuilder builder;
	builder["name"] = name;
	builder["new_balance"] = newMoneyAmount;
	json::Value jsonValue = builder.ExtractValue();

	transaction.Commit();
	return json::ToString(jsonValue);
}


}  // service
