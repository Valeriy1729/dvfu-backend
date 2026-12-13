#!/usr/bin/bash

echo "Создание нового покупателя. Случайному покупателю присваивается скидка"
curl "http://localhost:8080/cinema-service/customers" -X POST -d "name=Bob" --verbose
printf "\n\n\n"

echo "Пополнение баланса покупателя на 1000"
curl "http://localhost:8080/cinema-service/balance?name=Bob" -X PATCH -d "amount=1000" --verbose
printf "\n\n\n"

echo "Вывод всех свободных мест на 13.12.2026 c ценами"
curl "http://localhost:8080/cinema-service/seats" -X GET -d "date=2026-12-13" --verbose
printf "\n\n\n"

echo "Покупка свободного места на 13.12.2026"
curl "http://localhost:8080/cinema-service/reservations" -X POST -d "name=Bob&row=0&column=0&date=2026-12-13" --verbose
printf "\n\n\n"

echo "Вывод баланса"
curl "http://localhost:8080/cinema-service/balance?name=Bob" -X GET --verbose
printf "\n\n\n"

echo "Изменение имени пользователя"
curl "http://localhost:8080/cinema-service/customers" -X PATCH -d "name=Bob&new_name=Alex" --verbose
printf "\n\n\n"

echo "Получение пользователя"
curl "http://localhost:8080/cinema-service/customers?name=Alex" -X GET --verbose
printf "\n\n\n"

echo "Получение балансов пользователей"
curl "http://localhost:8080/cinema-service/balances" -X GET --verbose
printf "\n\n\n"

echo "Получение броней пользователя"
curl "http://localhost:8080/cinema-service/reservations" -X GET -d "name=Alex" --verbose
printf "\n\n\n"

echo "Удаление пользователя"
curl "http://localhost:8080/cinema-service/customers?name=Alex" -X DELETE --verbose
printf "\n\n\n"

echo "Рестарт сервиса"
curl "http://localhost:8080/cinema-service/reset" -X DELETE --verbose
printf "\n\n\n"
