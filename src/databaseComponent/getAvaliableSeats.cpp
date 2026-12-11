#include "databaseComponent.hpp"

namespace service {


std::string DatabaseComponent::getAvaliableSeats(
	const std::string& date, const std::string&)
{
	std::vector<models::SeatDTO> seatDTOs = seatsRepository_.getAvaliableSeats(date);

	json::ValueBuilder builder;
	builder["date"] = date;
	builder["avaliable_seats"] = seatDTOs;
	json::Value jsonValue = builder.ExtractValue();

	return json::ToString(jsonValue);
}


}  // service
