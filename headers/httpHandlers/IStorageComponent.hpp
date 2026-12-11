#ifndef ISTORAGE_COMPONENT_H
#define ISTORAGE_COMPONENT_H

#include <userver/server/handlers/http_handler_base.hpp>
#include <userver/server/http/http_request.hpp>
#include <userver/components/component_context.hpp>

#include "aliases.hpp"
#include "databaseComponent.hpp"

namespace service::httpHandlers {


class IStorageComponent : public userver::server::handlers::HttpHandlerBase {
protected:
	DatabaseComponent& dbComponent;
public:
	IStorageComponent(
		const userver::components::ComponentConfig& config,
		const userver::components::ComponentContext& context) 
	: HttpHandlerBase(config, context), dbComponent(
		context.FindComponent<DatabaseComponent>("database-component"))
	{ }

	virtual ~IStorageComponent() { }
};


}  // service::httpHandlers

#endif  // ISTORAGE_COMPONENT_H
