SELECT EXISTS (
	SELECT 1 FROM reservations r JOIN customers c ON r.customer_id = c.id
	WHERE r.reservation_date=DATE($1) AND r.seat_row=$2 AND r.seat_column=$3
);
