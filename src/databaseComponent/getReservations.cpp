#include "databaseComponent.hpp"

namespace service {


std::string DatabaseComponent::getReservations(
	const std::string& name, const std::string& errorPrefix)
{
	postgres::Transaction transaction = pgCluster_->Begin(
		"reservations_get_transaction",
		postgres::ClusterHostType::kSlave,
		postgres::Transaction::RO
	);

	if(customersRepository_.doesCustomerExist(transaction, name) == false)
		helpers::_throwNoSuchCustomer(name, errorPrefix);

	std::vector<models::ReservationDTO> reservationDTOs = seatsRepository_.getReservations(
		transaction, name);

	json::ValueBuilder builder;
	builder["name"] = name;
	builder["reservations"] = reservationDTOs;
	json::Value jsonValue = builder.ExtractValue();

	transaction.Commit();
	return json::ToString(jsonValue);
}


}  // service
