cmake_minimum_required(VERSION 3.14)
project(cinema_booking_service CXX)


find_package(
    userver
    COMPONENTS core postgresql
    REQUIRED
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


userver_add_sql_library(
    ${PROJECT_NAME}_sql
    NAMESPACE service
    SOURCE_DIR queries
    OUTPUT_DIR ${CMAKE_CURRENT_BINARY_DIR}
    SQL_FILES

   	read/get_customers_balances.sql
   	read/get_avaliable_seats.sql
    	read/get_money_amount_by_customer_name.sql
	read/get_customer_reservations.sql
	read/get_customer_by_name.sql
	read/get_max_seat_indexes.sql
	read/get_seat_cost.sql
	read/is_seat_reserved.sql
	read/does_customer_exist.sql

    	write/reset_bank_accounts.sql	
    	write/reset_customers.sql	
    	write/reset_reservations.sql	
    	write/create_customer.sql	
    	write/create_bank_account.sql	
	write/delete_customer.sql
	write/update_customer_name.sql
	write/add_money_to_customer.sql
	write/add_reservation_by_customer.sql
	write/withdraw_money_to_customer.sql
)


add_library(${PROJECT_NAME}_objs OBJECT
	src/httpHandlers/customersBalancesGetComponent.cpp
	src/httpHandlers/balanceTopUpComponent.cpp
	src/httpHandlers/balanceGetComponent.cpp
	src/httpHandlers/customerUpdationComponent.cpp
	src/httpHandlers/customerDeletionComponent.cpp
	src/httpHandlers/customerGetComponent.cpp
	src/httpHandlers/customerCreationComponent.cpp
	src/httpHandlers/serviceResetComponent.cpp
	src/httpHandlers/seatReservationComponent.cpp
	src/httpHandlers/avaliableSeatsGetComponent.cpp
	src/httpHandlers/reservationsGetComponent.cpp

	src/databaseComponent/getCustomersBalances.cpp
	src/databaseComponent/getReservations.cpp
	src/databaseComponent/getAvaliableSeats.cpp
	src/databaseComponent/topUpBalance.cpp
	src/databaseComponent/getBalance.cpp
	src/databaseComponent/updateCustomer.cpp
	src/databaseComponent/deleteCustomer.cpp
	src/databaseComponent/getCustomer.cpp
	src/databaseComponent/createCustomer.cpp
	src/databaseComponent/resetAll.cpp
	src/databaseComponent/reserveSeat.cpp

	src/repositories/customersRepository.cpp
	src/repositories/bankAccountsRepository.cpp
	src/repositories/seatsRepository.cpp
)

target_link_libraries(${PROJECT_NAME}_objs
	userver::core
	userver::postgresql
	${PROJECT_NAME}_sql
)
target_include_directories(${PROJECT_NAME}_objs PUBLIC src headers)


# service
add_executable(${PROJECT_NAME} src/main.cpp)
target_link_libraries(${PROJECT_NAME} ${PROJECT_NAME}_objs)


# unittests
add_executable(${PROJECT_NAME}-unittest
	unittests/_fromStringThrow_test.cpp
	unittests/_throwArgumentError_test.cpp
	unittests/_throwBadRequestErorr_test.cpp
	unittests/_throwConflictError_test.cpp
	unittests/_throwCustomerAlreadyExists_test.cpp
	unittests/_throwNoSuchCustomer_test.cpp
	unittests/_validateDateThrow_test.cpp
)
target_link_libraries(${PROJECT_NAME}-unittest ${PROJECT_NAME}_objs userver::utest)
add_google_tests(${PROJECT_NAME}-unittest)


# testsuite
userver_testsuite_add_simple(SQL_LIBRARY ${PROJECT_NAME}_sql)

