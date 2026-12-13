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

	if(customersRepository_.doesCustomerExist(transaction, name) == false)
		helpers::_throwNoSuchCustomer(name, errorPrefix);

	// bankAccount deletes on cascade
	customersRepository_.deleteByName(transaction, name);

	transaction.Commit();
}


}  // service
