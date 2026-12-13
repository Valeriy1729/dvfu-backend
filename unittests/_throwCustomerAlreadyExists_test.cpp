#include <userver/utest/utest.hpp>
#include "helpers/_throwCustomerAlreadyExists.hpp"

namespace helpers = service::helpers;


UTEST(throwCustomerAlreadyExists_test, Basic) {
	UEXPECT_THROW_MSG(
		helpers::_throwCustomerAlreadyExists("Bob", "Error when creating customer"),
		userver::server::handlers::ConflictError,
		"Error when creating customer: Customer with name 'Bob' already exists\n"
	);
}
