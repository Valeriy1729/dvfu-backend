#include "databaseComponent.hpp"

namespace service {


void DatabaseComponent::createCustomer(const std::string& name, const std::string& errorPrefix)
{
	postgres::Transaction transaction = pgCluster_->Begin(
		"customer_creation_transaction",
		postgres::ClusterHostType::kMaster,
		postgres::Transaction::RW
	);

	int countWithName = customersRepository_.getCountWithName(transaction, name);

	if(countWithName > 0)
		helpers::_throwConflictError(
			fmt::format("Customer with name {} already exists", name),
			errorPrefix
		);
	
	bool hasDiscount = (userver::utils::RandRange(0, 2) == 1);
	int64_t customerId = customersRepository_.create(transaction, name, hasDiscount);
	std::ignore = bankAccountsRepository_.create(transaction, customerId);

	transaction.Commit();
}


}  // service
