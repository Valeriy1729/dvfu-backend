#include "databaseComponent.hpp"

namespace service {


void DatabaseComponent::createCustomer(const std::string& name, const std::string& errorPrefix)
{
	postgres::Transaction transaction = pgCluster_->Begin(
		"customer_creation_transaction",
		postgres::ClusterHostType::kMaster,
		postgres::Transaction::RW
	);

	if(customersRepository_.doesCustomerExist(transaction, name) == true)
		helpers::_throwCustomerAlreadyExists(name, errorPrefix);
	
	// discount probability 0.5
	bool hasDiscount = (userver::utils::RandRange(0, 2) == 1);
	Id_t customerId = customersRepository_.create(transaction, name, hasDiscount);
	std::ignore = bankAccountsRepository_.create(transaction, customerId);

	transaction.Commit();
}


}  // service
