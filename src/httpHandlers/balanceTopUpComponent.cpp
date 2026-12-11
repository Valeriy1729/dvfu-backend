#include "httpHandlers/balanceTopUpComponent.hpp"

namespace service::httpHandlers {


std::string BalanceTopUpComponent::HandleRequestThrow(
	const userver::server::http::HttpRequest& request,
	userver::server::request::RequestContext&) const
{
	const std::string errorPrefix = "Error when topping up balance";

	std::string responseBody;
	std::string customerName = request.GetArg("name");
	if(customerName.empty())
		helpers::_throwArgumentError("name", errorPrefix);

	std::string moneyAmountStr = request.GetArg("amount");
	if(moneyAmountStr.empty())
		helpers::_throwArgumentError("amount", errorPrefix);

	Money_t moneyAmount = helpers::_fromStringThrow<Money_t>(
		moneyAmountStr, errorPrefix);

	responseBody = helpers::_processOperationInDatabase<std::string>(
		request, errorPrefix, [&] -> std::string {
			return dbComponent.topUpBalance(customerName, moneyAmount, errorPrefix);			
		}
	);

	return responseBody;
}


}  // service::httpHandlers

