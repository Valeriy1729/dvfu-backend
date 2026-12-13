WITH reserved_seats AS (
	SELECT * FROM reservations WHERE reservation_date = DATE($1)
)
SELECT s.seat_row, s.seat_column, s.seat_cost
	FROM seats s LEFT JOIN reserved_seats rs
	ON s.seat_row=rs.seat_row AND s.seat_column=rs.seat_column
	WHERE rs.seat_column IS NULL AND rs.seat_row IS NULL;
