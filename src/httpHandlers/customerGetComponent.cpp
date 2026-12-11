#include "httpHandlers/customerGetComponent.hpp"

namespace service::httpHandlers {


std::string CustomerGetComponent::HandleRequestThrow(
	const userver::server::http::HttpRequest& request,
	userver::server::request::RequestContext&) const
{
	const std::string errorPrefix = "Error when getting customer";

	std::string responseBody;
	std::string customerName = request.GetArg("name");
	if(customerName.empty())
		helpers::_throwArgumentError("name", errorPrefix);

	responseBody = helpers::_processOperationInDatabase<std::string>(
		request, errorPrefix, [&] -> std::string {
			return dbComponent.getCustomer(customerName, errorPrefix);			
		}
	);

	return responseBody;
}


}  // service::httpHandlers

