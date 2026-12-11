#ifndef HTTP_HANDLERS_ALIASES_H
#define HTTP_HANDLERS_ALIASES_H

#include <userver/storages/postgres/cluster.hpp>
#include <userver/formats/json/value.hpp>

namespace service {


namespace postgres = userver::storages::postgres;
namespace json = userver::formats::json;

using Money_t = int32_t;
using Id_t = int32_t;
using SeatIndex_t = int32_t;


}  // service

#endif  // HTTP_HANDLERS_ALIASES_H
