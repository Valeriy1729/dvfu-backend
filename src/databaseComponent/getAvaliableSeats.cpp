#include "databaseComponent.hpp"

namespace service {


std::string DatabaseComponent::getAvaliableSeats(
	const std::string& date, const std::string&)
{
	std::vector<models::Seat> seats = seatsRepository_.getAvaliableSeats(date);
	std::vector<models::SeatDTO> seatsDTOs;
	seatsDTOs.reserve(seats.size());

	std::for_each(seats.begin(), seats.end(),
		[&seatsDTOs](const models::Seat& seat) {
			seatsDTOs.emplace_back(seat.row, seat.column, seat.cost);			
		}
	);

	json::ValueBuilder builder;
	builder["date"] = date;
	builder["avaliable_seats"] = seatsDTOs;
	json::Value jsonValue = builder.ExtractValue();

	return json::ToString(jsonValue);
}


}  // service
