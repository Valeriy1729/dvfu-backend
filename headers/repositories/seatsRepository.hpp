#ifndef SEATS_REPOSITORY_H
#define SEATS_REPOSITORY_H

#include <vector>
#include "repositories/IRepository.hpp"
#include "models/seat.hpp"
#include "aliases.hpp"

namespace service {


class SeatsRepository final : public IRepository {
public:
	SeatsRepository(postgres::ClusterPtr pgCluster)
		: IRepository(pgCluster) { }
	void reset(postgres::Transaction&) override;

	bool isReserved(postgres::Transaction&, const std::string& date,
		SeatIndex_t row, SeatIndex_t column);
	void addReservationByCustomer(postgres::Transaction&, const std::string& name,
		const std::string& date, SeatIndex_t row, SeatIndex_t column);

	std::tuple<SeatIndex_t, SeatIndex_t> getMaxIndexes(postgres::Transaction&);
	Money_t getSeatCost(postgres::Transaction&, SeatIndex_t row, SeatIndex_t column);
	std::vector<models::Seat> getAvaliableSeats(const std::string& date);
};


}  // service

#endif  // SEATS_REPOSITORY_H
