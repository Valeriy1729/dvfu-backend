#ifndef SEATS_REPOSITORY_H
#define SEATS_REPOSITORY_H

#include <vector>
#include "repositories/IRepository.hpp"
#include "models/seatDTO.hpp"
#include "models/reservationDTO.hpp"
#include "aliases.hpp"

namespace service {


class SeatsRepository final : public IRepository {
public:
	SeatsRepository(postgres::ClusterPtr pgCluster)
		: IRepository(pgCluster) { }
	void reset(postgres::Transaction&) override;

	bool isReserved(postgres::Transaction&, const std::string& date,
		SeatIndex_t row, SeatIndex_t column);
	size_t addReservationByCustomer(postgres::Transaction&, const std::string& name,
		const std::string& date, SeatIndex_t row, SeatIndex_t column);

	std::tuple<SeatIndex_t, SeatIndex_t> getMaxIndexes(postgres::Transaction&);
	Money_t getSeatCost(postgres::Transaction&, SeatIndex_t row, SeatIndex_t column);
	std::vector<models::SeatDTO> getAvaliableSeats(const std::string& date);
	std::vector<models::ReservationDTO> getReservations(
		postgres::Transaction&, const std::string& name);
};


}  // service

#endif  // SEATS_REPOSITORY_H
