#include "databaseComponent.hpp"

namespace service {


void DatabaseComponent::updateCustomer(const std::string& oldName,
	const std::string& newName, const std::string& errorPrefix)
{
	postgres::Transaction transaction = pgCluster_->Begin(
		"customer_creation_transaction",
		postgres::ClusterHostType::kMaster,
		postgres::Transaction::RW
	);

	int countWithOldName, countWithNewName;
	countWithOldName = customersRepository_.getCountWithName(transaction, oldName);
	countWithNewName = customersRepository_.getCountWithName(transaction, newName);

	if(countWithOldName == 0)
		helpers::_throwBadRequestError(
			fmt::format("No such customer with name '{}'", oldName), errorPrefix
		);

	if(countWithNewName > 0)
		helpers::_throwConflictError(
			fmt::format("Customer with name '{}' already exists", newName), errorPrefix
		);
	
	customersRepository_.update(transaction, oldName, newName);
	transaction.Commit();
}


}  // service
