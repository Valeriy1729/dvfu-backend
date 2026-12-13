INSERT INTO reservations (customer_id, reservation_date, seat_row, seat_column)
VALUES ((SELECT id FROM customers WHERE name = $1), DATE($2), $3, $4)
ON CONFLICT (reservation_date, seat_row, seat_column) DO NOTHING;
