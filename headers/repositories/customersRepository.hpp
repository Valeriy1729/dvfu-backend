#ifndef CUSTOMERS_REPOSITORY_H
#define CUSTOMERS_REPOSITORY_H

#include <optional>
#include <userver/utils/rand.hpp>
#include "repositories/IRepository.hpp"
#include "models/customer.hpp"
#include "aliases.hpp"

namespace service {


class CustomersRepository final : public IRepository {
public:
	CustomersRepository(postgres::ClusterPtr pgCluster)
		: IRepository(pgCluster) { }
	void reset(postgres::Transaction&) override;

	Id_t create(postgres::Transaction&, std::string_view, bool);
	bool doesCustomerExist(postgres::Transaction&, const std::string& customerName);
	int deleteByName(postgres::Transaction&, const std::string& customerName);
	int update(postgres::Transaction&, const std::string& oldName, const std::string& newName);
	std::optional<models::Customer> getByName(const std::string& name);
	std::optional<models::Customer> getByName(postgres::Transaction&, const std::string& name);
};


}  // service

#endif  // CUSTOMERS_REPOSITORY_H
