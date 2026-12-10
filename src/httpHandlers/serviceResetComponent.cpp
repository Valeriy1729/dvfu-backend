#include "httpHandlers/serviceResetComponent.hpp"

namespace service::httpHandlers {


std::string ServiceResetComponent::HandleRequestThrow(
	const userver::server::http::HttpRequest& request,
	userver::server::request::RequestContext& context) const
{
	request.GetHttpResponse().SetContentType(
		userver::http::content_type::kTextPlain );

	const std::string errorPrefix = "Error when reseting";

	try {
		dbComponent.resetAll(errorPrefix);
	} catch(const postgres::Error&) {
		helpers::_throwBadRequestError("Could not process request", errorPrefix);
	}

	return "Reset successfully\n";
}


}  // service::httpHandlers

