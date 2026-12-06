#include "repositories/bankAccountsRepository.hpp"

namespace service {

void BankAccountsRepository::reset(postgres::Transaction& transaction)
{
	std::ignore = transaction.Execute( sql::kResetBankAccounts );
}


}  // service
