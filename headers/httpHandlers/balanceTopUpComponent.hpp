#ifndef BALANCE_TOP_UP_COMPONENT_H
#define BALANCE_TOP_UP_COMPONENT_H

#include "httpHandlers/IStorageComponent.hpp"
#include "helpers/_throwConflictError.hpp"
#include "helpers/_throwArgumentError.hpp"
#include "helpers/_processOperationInDatabase.hpp"
#include "helpers/_fromStringThrow.hpp"

namespace service::httpHandlers {


class BalanceTopUpComponent final : public IStorageComponent {
public:
	BalanceTopUpComponent(
		const userver::components::ComponentConfig& config,
		const userver::components::ComponentContext& context) 
	: IStorageComponent(config, context) { }

	static constexpr std::string_view kName = "balance-top-up-handler";
	std::string HandleRequestThrow(
		const userver::server::http::HttpRequest& request,
		userver::server::request::RequestContext& context) const override;
};


}  // service::httpHandlers

#endif  // BALANCE_TOP_UP_COMPONENT_H

