#ifndef BANK_ACCOUNTS_REPOSITORY_H
#define BANK_ACCOUNTS_REPOSITORY_H

#include "aliases.hpp"
#include "repositories/IRepository.hpp"
#include "models/balanceDTO.hpp"

namespace service {


class BankAccountsRepository final : public IRepository {
public:
	BankAccountsRepository(postgres::ClusterPtr pgCluster)
		: IRepository(pgCluster) { }
	void reset(postgres::Transaction&) override;

	Id_t create(postgres::Transaction&, Id_t customerId);

	Money_t getMoneyAmountByCustomerName(
		postgres::Transaction&, const std::string& name);

	Money_t addMoneyToCustomer(postgres::Transaction&,
		const std::string& name, Money_t moneyAmount);

	Money_t withdrawMoneyToCustomer(postgres::Transaction&,
		const std::string& name, Money_t moneyAmount);

	std::vector<models::BalanceDTO> getCustomersBalances();
};


}  // service

#endif  // BANK_ACCOUNTS_REPOSITORY_H

