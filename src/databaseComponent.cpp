#include "databaseComponent.hpp"

namespace service {


void DatabaseComponent::resetTransaction()
{
	postgres::Transaction transaction = pgCluster_->Begin(
		"service_reset_transaction",
		postgres::ClusterHostType::kMaster,
		postgres::Transaction::RW );

	customersRepository_.reset(transaction);
	bankAccountsRepository_.reset(transaction);
	seatsRepository_.reset(transaction);
	
	transaction.Commit();	
}

	
}  // service
