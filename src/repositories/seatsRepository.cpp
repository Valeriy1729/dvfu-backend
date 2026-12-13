#include "repositories/seatsRepository.hpp"

namespace service {


void SeatsRepository::reset(postgres::Transaction& transaction)
{
	std::ignore = transaction.Execute( sql::kResetReservations );
}

bool SeatsRepository::isReserved(postgres::Transaction& transaction,
	const std::string& date, SeatIndex_t row, SeatIndex_t column)
{
	const auto result = transaction.Execute(sql::kIsSeatReserved, date, row, column);	
	return result.AsSingleRow<bool>();
}

std::tuple<SeatIndex_t, SeatIndex_t> SeatsRepository::getMaxIndexes(
	postgres::Transaction& transaction)
{
	const auto result = transaction.Execute(sql::kGetMaxSeatIndexes);	
	return result.AsSingleRow<std::tuple<SeatIndex_t, SeatIndex_t>>(postgres::kRowTag);
}

Money_t SeatsRepository::getSeatCost(
	postgres::Transaction& transaction, SeatIndex_t row, SeatIndex_t column)
{
	const auto result = transaction.Execute(sql::kGetSeatCost, row, column);	
	return result.AsSingleRow<Money_t>();
}

size_t SeatsRepository::addReservationByCustomer(
	postgres::Transaction& transaction, const std::string& name,
	const std::string& date, SeatIndex_t row, SeatIndex_t column)
{
	const auto result = transaction.Execute(sql::kAddReservationByCustomer, name, date, row, column);
	return result.RowsAffected();
}

std::vector<models::SeatDTO> SeatsRepository::getAvaliableSeats(const std::string& date)
{
	const auto result = pgCluster_->Execute(
		postgres::ClusterHostType::kSlave, sql::kGetAvaliableSeats, date);		
	return result.AsContainer<std::vector<models::SeatDTO>>(postgres::kRowTag);
}

std::vector<models::ReservationDTO> SeatsRepository::getReservations(
	postgres::Transaction& transaction, const std::string& name)
{
	const auto result = transaction.Execute(sql::kGetCustomerReservations, name);		
	return result.AsContainer<std::vector<models::ReservationDTO>>(postgres::kRowTag);
}


}  // service
