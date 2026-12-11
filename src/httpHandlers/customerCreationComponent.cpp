#include "httpHandlers/customerCreationComponent.hpp"

namespace service::httpHandlers {


std::string CustomerCreationComponent::HandleRequestThrow(
	const userver::server::http::HttpRequest& request,
	userver::server::request::RequestContext&) const
{
	const std::string errorPrefix = "Error when creating customer";

	std::string customerName = request.GetArg("name");
	if(customerName.empty())
		helpers::_throwArgumentError("name", errorPrefix);

	helpers::_processOperationInDatabase<void>(request, errorPrefix, [&]->void {
		dbComponent.createCustomer(customerName, errorPrefix);			
	});

	request.GetHttpResponse().SetStatus(
		userver::server::http::HttpStatus::kCreated);

	return "Customer created successfully\n";
}


}  // service::httpHandlers

