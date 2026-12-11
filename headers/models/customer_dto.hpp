#ifndef MODEL_CUSTOMER_DTO_H
#define MODEL_CUSTOMER_DTO_H

#include <userver/formats/json/value.hpp>
#include <userver/formats/json/value_builder.hpp>
#include <userver/formats/json/serialize.hpp>

#include "aliases.hpp"

namespace service::models {


struct CustomerDTO {
	std::string name;
	bool hasDiscount;	
};


// for json serialization
inline json::Value Serialize(
	const CustomerDTO& customerDTO,
	userver::formats::serialize::To<json::Value>)
{
	json::ValueBuilder builder;
	builder["name"] = customerDTO.name;
	builder["has_discount"] = customerDTO.hasDiscount;
	return builder.ExtractValue();
}


}  // service::models

#endif  // MODEL_CUSTOMER_DTO_H
