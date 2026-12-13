#ifndef CUSTOMER_CREATION_COMPONENT_H
#define CUSTOMER_CREATION_COMPONENT_H

#include "httpHandlers/IStorageComponent.hpp"
#include "helpers/_throwConflictError.hpp"
#include "helpers/_throwArgumentError.hpp"
#include "helpers/_processOperationInDatabase.hpp"

namespace service::httpHandlers {


class CustomerCreationComponent final : public IStorageComponent {
public:
	CustomerCreationComponent(
		const userver::components::ComponentConfig& config,
		const userver::components::ComponentContext& context) 
	: IStorageComponent(config, context) { }

	static constexpr std::string_view kName = "customer-creation-handler";
	std::string HandleRequestThrow(
		const userver::server::http::HttpRequest& request,
		userver::server::request::RequestContext& context) const override;
};


}  // service::httpHandlers

#endif  // CUSTOMER_CREATION_COMPONENT_H
