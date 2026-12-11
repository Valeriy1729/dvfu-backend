#ifndef MODEL_SEAT_H
#define MODEL_SEAT_H

#include "aliases.hpp"

namespace service::models {


struct Seat {
	SeatIndex_t row;
	SeatIndex_t column;
	Money_t cost;
};


}  // service::models

#endif  // MODEL_SEAT_H
