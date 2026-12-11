#include "httpHandlers/reservationsGetComponent.hpp"

namespace service::httpHandlers {


std::string ReservationsGetComponent::HandleRequestThrow(
	const userver::server::http::HttpRequest& request,
	userver::server::request::RequestContext&) const
{
	const std::string errorPrefix = "Error when getting reservations";

	std::string responseBody;
	std::string customerName = request.GetArg("name");
	if(customerName.empty())
		helpers::_throwArgumentError("name", errorPrefix);

	responseBody = helpers::_processOperationInDatabase<std::string>(
		request, errorPrefix, [&] -> std::string {
			return dbComponent.getReservations(customerName, errorPrefix);			
		}
	);

	return responseBody;
}


}  // service::httpHandlers

