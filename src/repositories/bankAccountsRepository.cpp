#include "repositories/bankAccountsRepository.hpp"

namespace service {

void BankAccountsRepository::reset(postgres::Transaction& transaction)
{
	std::ignore = transaction.Execute(sql::kResetBankAccounts);
}

int64_t BankAccountsRepository::create(postgres::Transaction& transaction, int64_t customerId)
{
	const auto result = transaction.Execute(sql::kCreateBankAccount, customerId);	
	return result.AsSingleRow<int64_t>();
}

int64_t BankAccountsRepository::getMoneyAmountByCustomerName(
	postgres::Transaction& transaction, const std::string& name)
{
	const auto result = transaction.Execute(sql::kGetMoneyAmountByCustomerName, name);		
	return result.AsSingleRow<int64_t>();
}


}  // service
