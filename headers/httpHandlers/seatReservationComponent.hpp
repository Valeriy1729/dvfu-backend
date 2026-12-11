#ifndef SEAT_RESERVE_COMPONENT_H
#define SEAT_RESERVE_COMPONENT_H

#include <userver/components/component_config.hpp>
#include <userver/yaml_config/schema.hpp>
#include <userver/yaml_config/merge_schemas.hpp>

#include "httpHandlers/IStorageComponent.hpp"
#include "helpers/_throwConflictError.hpp"
#include "helpers/_throwArgumentError.hpp"
#include "helpers/_processOperationInDatabase.hpp"
#include "helpers/_fromStringThrow.hpp"
#include "helpers/_validateDateThrow.hpp"

namespace service::httpHandlers {


class SeatReservationComponent final : public IStorageComponent {
	Money_t discount_;
public:
	SeatReservationComponent(
		const userver::components::ComponentConfig& config,
		const userver::components::ComponentContext& context) 
	: IStorageComponent(config, context),
	discount_(config["discount"].As<Money_t>()) { }

	static constexpr std::string_view kName = "seat-reservation-handler";

	static userver::yaml_config::Schema GetStaticConfigSchema();

	std::string HandleRequestThrow(
		const userver::server::http::HttpRequest& request,
		userver::server::request::RequestContext& context) const override;
};


}  // service::httpHandlers

#endif  // SEAT_RESERVE_COMPONENT_H

