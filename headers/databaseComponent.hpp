#ifndef DATABASE_COMPONENT_H
#define DATABASE_COMPONENT_H

#include <userver/components/component_base.hpp>
#include <userver/components/component_context.hpp>
#include <userver/storages/postgres/component.hpp>

#include <userver/formats/json/value.hpp>
#include <userver/formats/json/value_builder.hpp>
#include <userver/formats/serialize/common_containers.hpp>
#include <userver/formats/json/serialize.hpp>

#include "repositories/customersRepository.hpp"
#include "repositories/bankAccountsRepository.hpp"
#include "repositories/seatsRepository.hpp"

#include "helpers/_throwCustomerAlreadyExists.hpp"
#include "helpers/_throwNoSuchCustomer.hpp"
#include "helpers/_throwArgumentError.hpp"

#include "models/customerDTO.hpp"
#include "models/seatDTO.hpp"
#include "models/balanceDTO.hpp"

#include "aliases.hpp"


namespace service {


class DatabaseComponent final : public userver::components::ComponentBase {
private:
	postgres::ClusterPtr pgCluster_;

	CustomersRepository customersRepository_;
	BankAccountsRepository bankAccountsRepository_;
	SeatsRepository seatsRepository_;

public:
	DatabaseComponent(
		const userver::components::ComponentConfig& config,
		const userver::components::ComponentContext& context)
	: ComponentBase(config, context),
		pgCluster_(
			context.FindComponent<userver::components::Postgres>("postgres-database")
		.GetCluster()),
		customersRepository_(pgCluster_),
       		bankAccountsRepository_(pgCluster_),
       		seatsRepository_(pgCluster_) { }

	static constexpr std::string_view kName = "database-component";

	void resetAll(const std::string& errorPrefix);
	void createCustomer(const std::string& name, const std::string& errorPrefix);
	void deleteCustomer(const std::string& name, const std::string& errorPrefix);
	void updateCustomer(const std::string& oldName,
		const std::string& newName, const std::string& errorPrefix);
	void reserveSeat(const std::string& name, const std::string& date, SeatIndex_t row,
		SeatIndex_t column, Money_t discount, const std::string& errorPrefix);

	std::string topUpBalance(const std::string& name,
		Money_t moneyAmount, const std::string& errorPrefix);
	std::string getBalance(const std::string& name, const std::string& errorPrefix);
	std::string getCustomer(const std::string& name, const std::string& errorPrefix);
	std::string getAvaliableSeats(const std::string& date, const std::string& errorPrefix);
	std::string getReservations(const std::string& name, const std::string& errorPrefix);
	std::string getCustomersBalances(const std::string& errorPrefix);
};


}  // service

#endif  // DATABASE_COMPONENT_H


