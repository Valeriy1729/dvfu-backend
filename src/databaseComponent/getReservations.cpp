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

	int countWithName = customersRepository_.getCountWithName(transaction, name);
	if(countWithName == 0)
		helpers::_throwBadRequestError(
			fmt::format("No such customer with name '{}'", name), errorPrefix
		);

	std::vector<models::ReservationDTO> reservationDTOs = seatsRepository_.getReservations(
		transaction, name);

	json::ValueBuilder builder;
	builder["name"] = name;
	builder["reservations"] = reservationDTOs;
	json::Value jsonValue = builder.ExtractValue();

	return json::ToString(jsonValue);
}


}  // service
