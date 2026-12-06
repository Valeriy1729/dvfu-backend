#include "httpHandlers/serviceResetComponent.hpp"

namespace service::httpHandlers {


std::string ServiceResetComponent::HandleRequestThrow(
	const userver::server::http::HttpRequest& request,
	userver::server::request::RequestContext& context) const
{
	request.GetHttpResponse().SetContentType(
		userver::http::content_type::kTextPlain );
	dbComponent.resetTransaction();

	return "Reset successfully\n";
}


}  // service::httpHandlers

