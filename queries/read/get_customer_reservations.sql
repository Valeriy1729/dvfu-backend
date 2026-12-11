SELECT r.reservation_date::TEXT, r.seat_row, r.seat_column
FROM reservations r JOIN customers c ON r.customer_id=c.id
WHERE c.name = $1;
