#include "databaseComponent.hpp"

namespace service {


void DatabaseComponent::resetAll(const std::string&)
{
	postgres::Transaction transaction = pgCluster_->Begin(
		"service_reset_transaction",
		postgres::ClusterHostType::kMaster,
		postgres::Transaction::RW
	);

	customersRepository_.reset(transaction);
	bankAccountsRepository_.reset(transaction);
	seatsRepository_.reset(transaction);
	
	transaction.Commit();	
}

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

void DatabaseComponent::deleteCustomer(
	const std::string& name, const std::string& errorPrefix)
{
	postgres::Transaction transaction = pgCluster_->Begin(
		"customer_creation_transaction",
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

std::string DatabaseComponent::getCustomer(const std::string& name, const std::string& errorPrefix)
{
	models::Customer customer = customersRepository_.getByName(name);
	models::CustomerDTO customerDTO {customer.name, customer.hasDiscount};
	auto json_value = userver::formats::json::ValueBuilder{customerDTO}.ExtractValue();
	return userver::formats::json::ToString(json_value);
}

	
}  // service
