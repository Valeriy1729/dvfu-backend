#include <userver/utest/utest.hpp>
#include "helpers/_fromStringThrow.hpp"

namespace helpers = service::helpers;


UTEST(fromStringThrow_test, Basic) {

	UEXPECT_NO_THROW( helpers::_fromStringThrow<int>("10", "Error ocurred") );

	UEXPECT_THROW_MSG(
		helpers::_fromStringThrow<int>("ten", "Error ocurred"),
		userver::server::handlers::ClientError,
		"Error ocurred: Could not convert value 'ten' to integral\n"
	);

	EXPECT_EQ( helpers::_fromStringThrow<int>("10", "Error ocurred"), 10 );
	EXPECT_EQ( helpers::_fromStringThrow<long>("10", "Error ocurred"), 10l );
	EXPECT_EQ( helpers::_fromStringThrow<long long>("10", "Error ocurred"), 10LL );
	EXPECT_EQ( helpers::_fromStringThrow<unsigned>("10", "Error ocurred"), 10U );
	EXPECT_EQ( helpers::_fromStringThrow<size_t>("10", "Error ocurred"), 10UZ );
}

