#include "httpHandlers/avaliableSeatsGetComponent.hpp"

namespace service::httpHandlers {


std::string AvaliableSeatsGetComponent::HandleRequestThrow(
	const userver::server::http::HttpRequest& request,
	userver::server::request::RequestContext&) const
{
	const std::string errorPrefix = "Error when getting avaliable seats";

	std::string responseBody;
	std::string date = request.GetArg("date");
	if(date.empty())
		helpers::_throwArgumentError("date", errorPrefix);

	helpers::_validateDateThrow(date, errorPrefix);

	responseBody = helpers::_processOperationInDatabase<std::string>(
		request, errorPrefix, [&] -> std::string {
			return dbComponent.getAvaliableSeats(date, errorPrefix);			
		}
	);

	return responseBody;
}


}  // service::httpHandlers

