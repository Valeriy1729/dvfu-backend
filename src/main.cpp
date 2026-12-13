#include <userver/components/minimal_server_component_list.hpp>
#include <userver/utils/daemon_run.hpp>

#include <userver/storages/postgres/component.hpp>
#include <userver/testsuite/testsuite_support.hpp>
#include <userver/server/handlers/tests_control.hpp>
#include <userver/clients/dns/component.hpp>
#include <userver/clients/http/component_list.hpp>

#include "httpHandlers/serviceResetComponent.hpp"
#include "httpHandlers/customerCreationComponent.hpp"
#include "httpHandlers/customerDeletionComponent.hpp"
#include "httpHandlers/customerUpdationComponent.hpp"
#include "httpHandlers/customerGetComponent.hpp"
#include "httpHandlers/balanceGetComponent.hpp"
#include "httpHandlers/balanceTopUpComponent.hpp"
#include "httpHandlers/seatReservationComponent.hpp"
#include "httpHandlers/avaliableSeatsGetComponent.hpp"
#include "httpHandlers/reservationsGetComponent.hpp"
#include "httpHandlers/customersBalancesGetComponent.hpp"

#include "databaseComponent.hpp"


int main(int argc, char* argv[])
{
	auto components_list = userver::components::MinimalServerComponentList()
		.AppendComponentList(userver::clients::http::ComponentList())
		.Append<userver::components::TestsuiteSupport>()
		.Append<userver::clients::dns::Component>()
            	.Append<userver::components::Postgres>("postgres-database")
		.Append<userver::server::handlers::TestsControl>()

		.Append<service::httpHandlers::ServiceResetComponent>()
		.Append<service::httpHandlers::CustomerCreationComponent>()
		.Append<service::httpHandlers::CustomerDeletionComponent>()
		.Append<service::httpHandlers::CustomerUpdationComponent>()
		.Append<service::httpHandlers::CustomerGetComponent>()
		.Append<service::httpHandlers::BalanceGetComponent>()
		.Append<service::httpHandlers::BalanceTopUpComponent>()
		.Append<service::httpHandlers::SeatReservationComponent>()
		.Append<service::httpHandlers::AvaliableSeatsGetComponent>()
		.Append<service::httpHandlers::ReservationsGetComponent>()
		.Append<service::httpHandlers::CustomersBalancesGetComponent>()

            	.Append<service::DatabaseComponent>("database-component")
	;
	return userver::utils::DaemonMain(argc, argv, components_list);	
}
