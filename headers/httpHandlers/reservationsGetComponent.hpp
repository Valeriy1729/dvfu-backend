#ifndef RESERVATIONS_GET_COMPONENT_H
#define RESERVATIONS_GET_COMPONENT_H

#include "httpHandlers/IStorageComponent.hpp"
#include "helpers/_throwConflictError.hpp"
#include "helpers/_throwArgumentError.hpp"
#include "helpers/_processOperationInDatabase.hpp"
#include "helpers/_validateDateThrow.hpp"

namespace service::httpHandlers {


class ReservationsGetComponent final : public IStorageComponent {
public:
	ReservationsGetComponent(
		const userver::components::ComponentConfig& config,
		const userver::components::ComponentContext& context) 
	: IStorageComponent(config, context) { }

	static constexpr std::string_view kName = "reservations-get-handler";
	std::string HandleRequestThrow(
		const userver::server::http::HttpRequest& request,
		userver::server::request::RequestContext& context) const override;
};


}  // service::httpHandlers

#endif  // RESERVATIONS_GET_COMPONENT_H

