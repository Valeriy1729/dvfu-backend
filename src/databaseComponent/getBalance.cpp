#include "databaseComponent.hpp"

namespace service {


std::string DatabaseComponent::getBalance(
	const std::string& name, const std::string& errorPrefix)
{
	postgres::Transaction transaction = pgCluster_->Begin(
		"getting_balance_transaction",
		postgres::ClusterHostType::kSlave,
		postgres::Transaction::RO
	);

	if(customersRepository_.doesCustomerExist(transaction, name) == false)
		helpers::_throwNoSuchCustomer(name, errorPrefix);

	Money_t moneyAmount = bankAccountsRepository_.getMoneyAmountByCustomerName(
		transaction, name);

	json::ValueBuilder builder;
	builder["name"] = name;
	builder["balance"] = moneyAmount;
	json::Value jsonValue = builder.ExtractValue();

	transaction.Commit();
	return json::ToString(jsonValue);
}


}  // service
