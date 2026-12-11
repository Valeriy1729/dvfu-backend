#include "databaseComponent.hpp"

namespace service {


std::string DatabaseComponent::getCustomer(const std::string& name, const std::string& errorPrefix)
{
	std::optional<models::Customer> customer = customersRepository_.getByName(name);
	if(!customer.has_value())
		helpers::_throwBadRequestError(
			fmt::format("No such customer with name '{}'", name), errorPrefix
		);

	models::CustomerDTO customerDTO {customer.value().name, customer.value().hasDiscount};
	auto json_value = userver::formats::json::ValueBuilder{customerDTO}.ExtractValue();
	return userver::formats::json::ToString(json_value);
}

	
}  // service
