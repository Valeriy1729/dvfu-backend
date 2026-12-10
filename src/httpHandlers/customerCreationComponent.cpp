#include "httpHandlers/customerCreationComponent.hpp"

namespace service::httpHandlers {


std::string CustomerCreationComponent::HandleRequestThrow(
	const userver::server::http::HttpRequest& request,
	userver::server::request::RequestContext& context) const
{
	const std::string errorPrefix = "Error when creating customer";

	request.GetHttpResponse().SetContentType(
		userver::http::content_type::kTextPlain );

	std::string customerName = request.GetArg("name");
	if(customerName.empty())
		helpers::_throwArgumentError("name", errorPrefix);

	try {
		dbComponent.createCustomer(customerName, errorPrefix);
	} catch(const postgres::Error&) {
		helpers::_throwBadRequestError("Could not process request", errorPrefix);
	}

	request.GetHttpResponse().SetStatus(
		userver::server::http::HttpStatus::kCreated);

	return "Customer created successfully\n";
}


}  // service::httpHandlers

