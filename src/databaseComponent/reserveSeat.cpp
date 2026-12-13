#include "databaseComponent.hpp"

namespace service {


void DatabaseComponent::reserveSeat(const std::string& name, const std::string& date,
	SeatIndex_t row, SeatIndex_t column, Money_t discount, const std::string& errorPrefix)
{
	postgres::Transaction transaction = pgCluster_->Begin(
		"seat_reservation_transaction",
		postgres::ClusterHostType::kMaster,
		postgres::Transaction::RW
	);

	std::optional<models::Customer> customer = customersRepository_.getByName(transaction, name);
	if(customer.has_value() == false)
		helpers::_throwNoSuchCustomer(name, errorPrefix);

	auto [maxRowIndex, maxColumnIndex] = seatsRepository_.getMaxIndexes(transaction);
	if(row > maxRowIndex || row < 0)
		helpers::_throwBadRequestError(
			fmt::format("Row must be in range 0,...,{}", maxRowIndex), errorPrefix);
	if(column > maxColumnIndex || column < 0)
		helpers::_throwBadRequestError(
			fmt::format("Column must be in range 0,...,{}", maxColumnIndex), errorPrefix);

	bool isReserved = seatsRepository_.isReserved(transaction, date, row, column);
	if(isReserved)
		helpers::_throwConflictError(
			fmt::format("Seat ({}, {}) already reserved on date '{}'", row, column, date),
			errorPrefix);

	Money_t moneyAmount = bankAccountsRepository_.getMoneyAmountByCustomerName(
		transaction, name);
	Money_t seatCost = seatsRepository_.getSeatCost(transaction, row, column);
	if(customer.value().hasDiscount) seatCost = std::max(0, seatCost - discount);

	if(moneyAmount < seatCost)
		helpers::_throwConflictError(
			"Insufficient funds. Balance is too low", errorPrefix);

	size_t rowsAffected;

	rowsAffected = seatsRepository_.addReservationByCustomer(
		transaction, name, date, row, column);
	if(rowsAffected == 0)
		helpers::_throwConflictError(
			fmt::format("Seat ({}, {}) already reserved on date '{}'", row, column, date),
			errorPrefix);

	rowsAffected = bankAccountsRepository_.withdrawMoneyToCustomer(transaction, name, seatCost);
	if(rowsAffected == 0)
		helpers::_throwConflictError(
			fmt::format("Insufficient funds. Balance is too low"),
			errorPrefix);

	transaction.Commit();
}

	
}  // service
