#include <userver/components/minimal_server_component_list.hpp>
#include <userver/utils/daemon_run.hpp>

#include <userver/storages/postgres/component.hpp>
#include <userver/testsuite/testsuite_support.hpp>
#include <userver/clients/dns/component.hpp>

#include "httpHandlers/serviceResetComponent.hpp"
#include "databaseComponent.hpp"


int main(int argc, char* argv[])
{
	auto components_list = userver::components::MinimalServerComponentList()
		.Append<userver::components::TestsuiteSupport>()
		.Append<userver::clients::dns::Component>()
            	.Append<userver::components::Postgres>("postgres-database")
		.Append<service::httpHandlers::ServiceResetComponent>()
            	.Append<service::DatabaseComponent>("database-component")
	;
	return userver::utils::DaemonMain(argc, argv, components_list);	
}
