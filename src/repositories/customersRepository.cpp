#include "repositories/customersRepository.hpp"

namespace service {


void CustomersRepository::reset(postgres::Transaction& transaction)
{
	std::ignore = transaction.Execute(sql::kResetCustomers);
}

Id_t CustomersRepository::create(postgres::Transaction& transaction,
	std::string_view name, bool hasDiscount)
{
	const auto result = transaction.Execute(sql::kCreateCustomer, name, hasDiscount);
	return result.AsSingleRow<Id_t>();
}

int CustomersRepository::getCountWithName(
	postgres::Transaction& transaction, const std::string& customerName)
{
	const auto result = transaction.Execute(sql::kGetCustomersCountByName, customerName);
	return result.AsSingleRow<int>();
}

int CustomersRepository::deleteByName(
	postgres::Transaction& transaction, const std::string& customerName)
{
	const auto result = transaction.Execute(sql::kDeleteCustomer, customerName);	
	return result.RowsAffected();
}

int CustomersRepository::update(postgres::Transaction& transaction,
	const std::string& oldName, const std::string& newName)
{
	const auto result = transaction.Execute(sql::kUpdateCustomerName, oldName, newName);		
	return result.RowsAffected();
}

std::optional<models::Customer> CustomersRepository::getByName(const std::string& name)
{
	const auto result = pgCluster_->Execute(
		postgres::ClusterHostType::kSlave, sql::kGetCustomerByName, name);
	if(result.IsEmpty()) return std::nullopt;
	return result.AsSingleRow<models::Customer>(postgres::kRowTag); 
}

std::optional<models::Customer> CustomersRepository::getByName(
	postgres::Transaction& transaction, const std::string& name)
{
	const auto result = transaction.Execute(sql::kGetCustomerByName, name);
	if(result.IsEmpty()) return std::nullopt;
	return result.AsSingleRow<models::Customer>(postgres::kRowTag); 
}

}  // service
