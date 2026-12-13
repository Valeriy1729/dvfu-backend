CREATE UNIQUE INDEX IF NOT EXISTS idx_reservations_row_column ON reservations (
	reservation_date, seat_row, seat_column); 

CREATE UNIQUE INDEX IF NOT EXISTS idx_customers_name ON customers (name);

CREATE INDEX IF NOT EXISTS idx_reservations_date ON reservations (reservation_date); 

CREATE INDEX IF NOT EXISTS idx_customer_id ON reservations (customer_id); 
