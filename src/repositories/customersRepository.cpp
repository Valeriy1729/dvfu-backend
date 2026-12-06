#include "repositories/customersRepository.hpp"

namespace service {

void CustomersRepository::reset(postgres::Transaction& transaction)
{
	std::ignore = transaction.Execute( sql::kResetCustomers );
}


}  // service
