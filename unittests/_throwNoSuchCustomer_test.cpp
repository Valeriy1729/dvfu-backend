#include <userver/utest/utest.hpp>
#include "helpers/_throwNoSuchCustomer.hpp"

namespace helpers = service::helpers;


UTEST(throwNoSuchCustomer_test, Basic) {
	UEXPECT_THROW_MSG(
		helpers::_throwNoSuchCustomer("Bob", "Error when deleting customer"),
		userver::server::handlers::ClientError,
		"Error when deleting customer: No such customer with name 'Bob'\n"
	);
}
