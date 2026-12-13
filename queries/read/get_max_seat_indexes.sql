SELECT COALESCE(MAX(seat_row), -1), COALESCE(MAX(seat_column), -1) FROM seats;
