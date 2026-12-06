#ifndef CUSTOMERS_REPOSITORY_H
#define CUSTOMERS_REPOSITORY_H

#include "repositories/IRepository.hpp"

namespace service {


class CustomersRepository final : public IRepository {
public:
	CustomersRepository(postgres::ClusterPtr pgCluster)
		: IRepository(pgCluster) { }
	void reset(postgres::Transaction&) override;
};


}  // service

#endif  // CUSTOMERS_REPOSITORY_H
