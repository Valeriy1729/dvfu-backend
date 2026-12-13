#ifndef IREPOSITORY_H
#define IREPOSITORY_H

#include <userver/storages/postgres/cluster.hpp>
#include <service/sql_queries.hpp>
#include "aliases.hpp"  // for postgres:: ...

namespace service {


class IRepository {
protected:
	postgres::ClusterPtr pgCluster_;
public:
	using ClusterHostType = postgres::ClusterHostType;

	IRepository(postgres::ClusterPtr pgCluster)
		: pgCluster_(pgCluster) { }
	IRepository(const IRepository&) = delete;
	IRepository(IRepository&&) = delete;

	virtual void reset(postgres::Transaction&) = 0;
	virtual ~IRepository() { }
};


}  // service

#endif  // IREPOSITORY_H

