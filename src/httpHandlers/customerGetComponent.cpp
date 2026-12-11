#include "httpHandlers/customerGetComponent.hpp"

namespace service::httpHandlers {


std::string CustomerGetComponent::HandleRequestThrow(
	const userver::server::http::HttpRequest& request,
	userver::server::request::RequestContext& context) const
{
	const std::string errorPrefix = "Error when getting customer";

	request.GetHttpResponse().SetContentType(
		userver::http::content_type::kTextPlain );

	std::string responseBody;
	std::string customerName = request.GetArg("name");
	if(customerName.empty())
		helpers::_throwArgumentError("name", errorPrefix);

	try {
		responseBody = dbComponent.getCustomer(customerName, errorPrefix);
	} catch(const postgres::Error& ex) {
		helpers::_throwBadRequestError("Could not process request", errorPrefix);
	}

	return responseBody;
}


}  // service::httpHandlers

