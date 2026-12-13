#include "repositories/bankAccountsRepository.hpp"

namespace service {


void BankAccountsRepository::reset(postgres::Transaction& transaction)
{
	std::ignore = transaction.Execute(sql::kResetBankAccounts);
}

Id_t BankAccountsRepository::create(postgres::Transaction& transaction, Id_t customerId)
{
	const auto result = transaction.Execute(sql::kCreateBankAccount, customerId);	
	return result.AsSingleRow<Id_t>();
}

Money_t BankAccountsRepository::getMoneyAmountByCustomerName(
	postgres::Transaction& transaction, const std::string& name)
{
	const auto result = transaction.Execute(sql::kGetMoneyAmountByCustomerName, name);		
	return result.AsSingleRow<Money_t>();
}

Money_t BankAccountsRepository::addMoneyToCustomer(
	postgres::Transaction& transaction, const std::string& name, Money_t moneyAmount)
{
	const auto result = transaction.Execute(sql::kAddMoneyToCustomer, name, moneyAmount);		
	return result.AsSingleRow<Money_t>();
}

Money_t BankAccountsRepository::withdrawMoneyToCustomer(
	postgres::Transaction& transaction, const std::string& name, Money_t moneyAmount)
{
	const auto result = transaction.Execute(sql::kWithdrawMoneyToCustomer, name, moneyAmount);		
	return result.AsSingleRow<Money_t>();
}

std::vector<models::BalanceDTO> BankAccountsRepository::getCustomersBalances()
{
	const auto result = pgCluster_->Execute(postgres::ClusterHostType::kSlave, sql::kGetCustomersBalances);	
	return result.AsContainer<std::vector<models::BalanceDTO>>(postgres::kRowTag);
}


}  // service
