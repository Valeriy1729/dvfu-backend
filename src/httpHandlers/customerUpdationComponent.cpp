#include "httpHandlers/customerUpdationComponent.hpp"

namespace service::httpHandlers {


std::string CustomerUpdationComponent::HandleRequestThrow(
	const userver::server::http::HttpRequest& request,
	userver::server::request::RequestContext& context) const
{
	const std::string errorPrefix = "Error when updating customer";

	request.GetHttpResponse().SetContentType(
		userver::http::content_type::kTextPlain );

	std::string customerName = request.GetArg("name");
	if(customerName.empty())
		helpers::_throwArgumentError("name", errorPrefix);

	std::string newCustomerName = request.GetArg("new_name");
	if(customerName.empty())
		helpers::_throwArgumentError("new_name", errorPrefix);

	try {
		dbComponent.updateCustomer(customerName, newCustomerName, errorPrefix);
	} catch(const postgres::Error&) {
		helpers::_throwBadRequestError("Could not process request", errorPrefix);
	}

	return "Customer updated successfully\n";
}


}  // service::httpHandlers

