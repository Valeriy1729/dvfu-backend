#include "httpHandlers/serviceResetComponent.hpp"

namespace service::httpHandlers {


std::string ServiceResetComponent::HandleRequestThrow(
	const userver::server::http::HttpRequest& request,
	userver::server::request::RequestContext&) const
{
	const std::string errorPrefix = "Error when reseting";

	helpers::_processOperationInDatabase<void>(request, errorPrefix, [&]->void {
		dbComponent.resetAll(errorPrefix);			
	});

	return "Reset successfully\n";
}


}  // service::httpHandlers

