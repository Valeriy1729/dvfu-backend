#ifndef CUSTOMER_GET_COMPONENT_H
#define CUSTOMER_GET_COMPONENT_H

#include "httpHandlers/IStorageComponent.hpp"
#include "helpers/_throwConflictError.hpp"
#include "helpers/_throwArgumentError.hpp"
#include "helpers/_processOperationInDatabase.hpp"

namespace service::httpHandlers {


class CustomerGetComponent final : public IStorageComponent {
public:
	CustomerGetComponent(
		const userver::components::ComponentConfig& config,
		const userver::components::ComponentContext& context) 
	: IStorageComponent(config, context) { }

	static constexpr std::string_view kName = "customer-get-handler";
	std::string HandleRequestThrow(
		const userver::server::http::HttpRequest& request,
		userver::server::request::RequestContext& context) const override;
};


}  // service::httpHandlers

#endif  // CUSTOMER_GET_COMPONENT_H
