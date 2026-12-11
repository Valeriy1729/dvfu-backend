#ifndef MODEL_CUSTOMER_H
#define MODEL_CUSTOMER_H

#include "aliases.hpp"

namespace service::models {


struct Customer {
	Id_t id;
	std::string name;
	bool hasDiscount;	
};


}  // service::models

#endif  // MODEL_CUSTOMER_H
