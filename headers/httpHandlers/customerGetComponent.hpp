#ifndef CUSTOMER_GET_COMPONENT_H
#define CUSTOMER_GET_COMPONENT_H

#include <userver/server/handlers/http_handler_base.hpp>
#include <userver/server/http/http_request.hpp>
#include <userver/components/component_context.hpp>

#include "aliases.hpp"
#include "databaseComponent.hpp"
#include "helpers/_throwArgumentError.hpp"

namespace service::httpHandlers {


class CustomerGetComponent final : public userver::server::handlers::HttpHandlerBase {
private:
	DatabaseComponent& dbComponent;
public:
	CustomerGetComponent(
		const userver::components::ComponentConfig& config,
		const userver::components::ComponentContext& context) 
	: HttpHandlerBase(config, context), dbComponent(
		context.FindComponent<DatabaseComponent>("database-component"))
	{ }

	static constexpr std::string_view kName = "customer-get-handler";
	std::string HandleRequestThrow(
		const userver::server::http::HttpRequest& request,
		userver::server::request::RequestContext& context) const override;
};


}  // service::httpHandlers

#endif  // CUSTOMER_GET_COMPONENT_H
