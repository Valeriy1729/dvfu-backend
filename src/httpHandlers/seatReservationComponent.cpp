#include "httpHandlers/seatReservationComponent.hpp"

namespace service::httpHandlers {


std::string SeatReservationComponent::HandleRequestThrow(
	const userver::server::http::HttpRequest& request,
	userver::server::request::RequestContext&) const
{
	const std::string errorPrefix = "Error when reserving seat";

	std::string customerName = request.GetArg("name");
	if(customerName.empty())
		helpers::_throwArgumentError("name", errorPrefix);

	std::string date = request.GetArg("date");
	if(date.empty())
		helpers::_throwArgumentError("date", errorPrefix);

	helpers::_validateDateThrow(date, errorPrefix);

	std::string seatRowStr = request.GetArg("row");
	if(seatRowStr.empty())
		helpers::_throwArgumentError("row", errorPrefix);
	SeatIndex_t seatRow = helpers::_fromStringThrow<SeatIndex_t>(
		seatRowStr, errorPrefix);

	std::string seatColumnStr = request.GetArg("column");
	if(seatColumnStr.empty())
		helpers::_throwArgumentError("column", errorPrefix);
	SeatIndex_t seatColumn = helpers::_fromStringThrow<SeatIndex_t>(
		seatColumnStr, errorPrefix);

	helpers::_processOperationInDatabase<void>(request, errorPrefix, [&]->void {
		dbComponent.reserveSeat(
			customerName, date, seatRow, seatColumn, discount_, errorPrefix);			
	});

	return "Seat reserved successfully\n";
}


userver::yaml_config::Schema SeatReservationComponent::GetStaticConfigSchema()
{
	return userver::yaml_config::MergeSchemas<IStorageComponent>(R"(
type: object
description: Seat reservation handler config
additionalProperties: false
properties:
    discount:
        type: number
        description: Discount value for seat reservation
)");
}


}  // service::httpHandlers

