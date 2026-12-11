#include "databaseComponent.hpp"

namespace service {


void DatabaseComponent::deleteCustomer(
	const std::string& name, const std::string& errorPrefix)
{
	postgres::Transaction transaction = pgCluster_->Begin(
		"customer_deletion_transaction",
		postgres::ClusterHostType::kMaster,
		postgres::Transaction::RW
	);

	int countWithName = customersRepository_.getCountWithName(transaction, name);

	if(countWithName == 0)
		helpers::_throwBadRequestError(
			fmt::format("Customer with name {} does not exist", name),
			errorPrefix
		);

	// bankAccount deletes on cascade
	customersRepository_.deleteByName(transaction, name);

	transaction.Commit();
}


}  // service
