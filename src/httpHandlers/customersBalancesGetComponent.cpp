#include "httpHandlers/customersBalancesGetComponent.hpp"

namespace service::httpHandlers {


std::string CustomersBalancesGetComponent::HandleRequestThrow(
	const userver::server::http::HttpRequest& request,
	userver::server::request::RequestContext&) const
{
	const std::string errorPrefix = "Error when getting customers balances";
	std::string responseBody;

	responseBody = helpers::_processOperationInDatabase<std::string>(
		request, errorPrefix, [&] -> std::string {
			return dbComponent.getCustomersBalances(errorPrefix);			
		}
	);

	return responseBody;
}


}  // service::httpHandlers

