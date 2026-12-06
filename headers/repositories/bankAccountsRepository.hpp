#ifndef BANK_ACCOUNTS_REPOSITORY_H
#define BANK_ACCOUNTS_REPOSITORY_H

#include "repositories/IRepository.hpp"

namespace service {


class BankAccountsRepository final : public IRepository {
public:
	BankAccountsRepository(postgres::ClusterPtr pgCluster)
		: IRepository(pgCluster) { }
	void reset(postgres::Transaction&) override;
};


}  // service

#endif  // BANK_ACCOUNTS_REPOSITORY_H

