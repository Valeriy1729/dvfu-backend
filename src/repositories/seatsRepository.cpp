#include "repositories/seatsRepository.hpp"

namespace service {

void SeatsRepository::reset(postgres::Transaction& transaction)
{
	std::ignore = transaction.Execute( sql::kResetSeats );
}


}  // service
