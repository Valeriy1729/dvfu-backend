#ifndef BANK_ACCOUNTS_REPOSITORY_H
#define BANK_ACCOUNTS_REPOSITORY_H

#include "repositories/IRepository.hpp"

namespace service {


class BankAccountsRepository final : public IRepository {
public:
	BankAccountsRepository(postgres::ClusterPtr pgCluster)
		: IRepository(pgCluster) { }
	void reset(postgres::Transaction&) override;

	int64_t create(postgres::Transaction&, int64_t);
	int64_t getMoneyAmountByCustomerName(
		postgres::Transaction&, const std::string& name);
};


}  // service

#endif  // BANK_ACCOUNTS_REPOSITORY_H

