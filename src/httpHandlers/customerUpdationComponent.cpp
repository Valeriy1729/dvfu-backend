#include "httpHandlers/customerUpdationComponent.hpp"

namespace service::httpHandlers {


std::string CustomerUpdationComponent::HandleRequestThrow(
	const userver::server::http::HttpRequest& request,
	userver::server::request::RequestContext&) const
{
	const std::string errorPrefix = "Error when updating customer";

	std::string customerName = request.GetArg("name");
	if(customerName.empty())
		helpers::_throwArgumentError("name", errorPrefix);

	std::string newCustomerName = request.GetArg("new_name");
	if(newCustomerName.empty())
		helpers::_throwArgumentError("new_name", errorPrefix);

	helpers::_processOperationInDatabase<void>(request, errorPrefix, [&]->void {
		dbComponent.updateCustomer(customerName, newCustomerName, errorPrefix);			
	});

	return "Customer updated successfully\n";
}


}  // service::httpHandlers

