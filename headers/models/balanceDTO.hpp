#ifndef MODEL_BALANCE_DTO_H
#define MODEL_BALANCE_DTO_H

#include <userver/formats/json/value.hpp>
#include <userver/formats/json/value_builder.hpp>
#include <userver/formats/json/serialize.hpp>

#include "aliases.hpp"

namespace service::models {


struct BalanceDTO {
	std::string customerName;
	Money_t balance;
};


// for json serialization
inline json::Value Serialize(
	const BalanceDTO& balanceDTO,
	userver::formats::serialize::To<json::Value>)
{
	json::ValueBuilder builder;
	builder["customer_name"] = balanceDTO.customerName;
	builder["balance"] = balanceDTO.balance;
	return builder.ExtractValue();
}


}  // service::models

#endif  // MODEL_BALANCE_DTO_H
