#include "databaseComponent.hpp"

namespace service {


void DatabaseComponent::updateCustomer(const std::string& oldName,
	const std::string& newName, const std::string& errorPrefix)
{
	postgres::Transaction transaction = pgCluster_->Begin(
		"customer_update_transaction",
		postgres::ClusterHostType::kMaster,
		postgres::Transaction::RW
	);

	if(customersRepository_.doesCustomerExist(transaction, oldName) == false)
		helpers::_throwNoSuchCustomer(oldName, errorPrefix);

	if(customersRepository_.doesCustomerExist(transaction, newName) == true)
		helpers::_throwCustomerAlreadyExists(newName, errorPrefix);
	
	customersRepository_.update(transaction, oldName, newName);
	transaction.Commit();
}


}  // service
