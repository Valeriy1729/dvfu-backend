#include "serviceLogic.hpp"

namespace service {

namespace logic {


userver::engine::Mutex resetServiceMutex;

ResponsePair resetService(const HttpRequest&)
{
	std::lock_guard<userver::engine::Mutex> lock(resetServiceMutex);

	BankAccountsRepository::get().reset();
	CustomersRepository::get().reset();
	SeatsRepository::get().reset();

	return {"Reset successfully\n", HttpStatus::kOk};	
}


}  // logic

}  // service

