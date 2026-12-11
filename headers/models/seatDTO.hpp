#ifndef MODEL_SEAT_DTO_H
#define MODEL_SEAT_DTO_H

#include <userver/formats/json/value.hpp>
#include <userver/formats/json/value_builder.hpp>
#include <userver/formats/json/serialize.hpp>

#include "aliases.hpp"

namespace service::models {


struct SeatDTO {
	SeatIndex_t row;
	SeatIndex_t column;
	Money_t cost;
};


// for json serialization
inline json::Value Serialize(
	const SeatDTO& seatDTO,
	userver::formats::serialize::To<json::Value>)
{
	json::ValueBuilder builder;
	builder["row"] = seatDTO.row;
	builder["column"] = seatDTO.column;
	builder["cost"] = seatDTO.cost;
	return builder.ExtractValue();
}


}  // service::models

#endif  // MODEL_SEAT_DTO_H
