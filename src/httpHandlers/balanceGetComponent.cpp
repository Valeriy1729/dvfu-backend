#include "httpHandlers/balanceGetComponent.hpp"

namespace service::httpHandlers {


std::string BalanceGetComponent::HandleRequestThrow(
	const userver::server::http::HttpRequest& request,
	userver::server::request::RequestContext&) const
{
	const std::string errorPrefix = "Error when getting balance";

	std::string responseBody;
	std::string customerName = request.GetArg("name");
	if(customerName.empty())
		helpers::_throwArgumentError("name", errorPrefix);

	responseBody = helpers::_processOperationInDatabase<std::string>(
		request, errorPrefix, [&] -> std::string {
			return dbComponent.getBalance(customerName, errorPrefix);			
		}
	);

	request.GetHttpResponse().SetStatus(
		userver::server::http::HttpStatus::kCreated);

	return responseBody;
}


}  // service::httpHandlers

