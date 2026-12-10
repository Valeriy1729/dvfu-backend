#include "httpHandlers/customerDeletionComponent.hpp"

namespace service::httpHandlers {


std::string CustomerDeletionComponent::HandleRequestThrow(
	const userver::server::http::HttpRequest& request,
	userver::server::request::RequestContext& context) const
{
	const std::string errorPrefix = "Error when deleting customer";

	request.GetHttpResponse().SetContentType(
		userver::http::content_type::kTextPlain );

	std::string customerName = request.GetArg("name");
	if(customerName.empty())
		helpers::_throwArgumentError("name", errorPrefix);

	try {
		dbComponent.deleteCustomer(customerName, errorPrefix);
	} catch(const postgres::Error&) {
		helpers::_throwBadRequestError("Could not process request", errorPrefix);
	}

	return "Customer deleted successfully\n";
}


}  // service::httpHandlers

