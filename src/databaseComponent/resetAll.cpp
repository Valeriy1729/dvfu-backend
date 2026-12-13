#include "databaseComponent.hpp"

namespace service {


void DatabaseComponent::resetAll(const std::string&)
{
	postgres::Transaction transaction = pgCluster_->Begin(
		"service_reset_transaction",
		postgres::ClusterHostType::kMaster,
		postgres::Transaction::RW
	);

	bankAccountsRepository_.reset(transaction);
	seatsRepository_.reset(transaction);
	customersRepository_.reset(transaction);
	
	transaction.Commit();	
}


}  // service
