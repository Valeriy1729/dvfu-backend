#ifndef SEATS_REPOSITORY_H
#define SEATS_REPOSITORY_H

#include "repositories/IRepository.hpp"

namespace service {


class SeatsRepository final : public IRepository {
public:
	SeatsRepository(postgres::ClusterPtr pgCluster)
		: IRepository(pgCluster) { }
	void reset(postgres::Transaction&) override;
};


}  // service

#endif  // SEATS_REPOSITORY_H
