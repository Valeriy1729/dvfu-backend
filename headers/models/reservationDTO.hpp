#ifndef MODEL_RESERVATION_DTO_H
#define MODEL_RESERVATION_DTO_H

#include <userver/formats/json/value.hpp>
#include <userver/formats/json/value_builder.hpp>
#include <userver/formats/json/serialize.hpp>

#include "aliases.hpp"

namespace service::models {


struct ReservationDTO {
	std::string date;
	SeatIndex_t row;
	SeatIndex_t column;
};


// for json serialization
inline json::Value Serialize(
	const ReservationDTO& reservationDTO,
	userver::formats::serialize::To<json::Value>)
{
	json::ValueBuilder builder;
	builder["date"] = reservationDTO.date;
	builder["row"] = reservationDTO.row;
	builder["column"] = reservationDTO.column;
	return builder.ExtractValue();
}


}  // service::models

#endif  // MODEL_RESERVATION_DTO_H
