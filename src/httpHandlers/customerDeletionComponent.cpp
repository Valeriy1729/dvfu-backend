#include "httpHandlers/customerDeletionComponent.hpp"

namespace service::httpHandlers {


std::string CustomerDeletionComponent::HandleRequestThrow(
	const userver::server::http::HttpRequest& request,
	userver::server::request::RequestContext&) const
{
	const std::string errorPrefix = "Error when deleting customer";

	std::string customerName = request.GetArg("name");
	if(customerName.empty())
		helpers::_throwArgumentError("name", errorPrefix);

	helpers::_processOperationInDatabase<void>(request, errorPrefix, [&]->void {
		dbComponent.deleteCustomer(customerName, errorPrefix);			
	});

	return "Customer deleted successfully\n";
}


}  // service::httpHandlers

