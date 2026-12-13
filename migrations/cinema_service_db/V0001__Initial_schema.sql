CREATE TABLE IF NOT EXISTS customers (
	id SERIAL PRIMARY KEY,
	name TEXT UNIQUE NOT NULL,
	has_discount BOOLEAN NOT NULL
);

CREATE TABLE IF NOT EXISTS bank_accounts (
	id SERIAL PRIMARY KEY,
	customer_id INTEGER UNIQUE NOT NULL REFERENCES customers(id) ON DELETE CASCADE,
	money_amount INTEGER DEFAULT 0 
);


CREATE TABLE IF NOT EXISTS seats (
	seat_row INTEGER NOT NULL,
	seat_column INTEGER NOT NULL,
	seat_cost INTEGER NOT NULL,

	CONSTRAINT pk_seats PRIMARY KEY (seat_row, seat_column)	
);

CREATE TABLE IF NOT EXISTS reservations (
	id SERIAL PRIMARY KEY,
	customer_id INTEGER NOT NULL REFERENCES customers(id) ON DELETE CASCADE,
	reservation_date DATE NOT NULL,
	seat_row INTEGER NOT NULL,
	seat_column INTEGER NOT NULL,

	CONSTRAINT fk_seat_cusotomer
		FOREIGN KEY (seat_row, seat_column)
		REFERENCES seats(seat_row, seat_column)
		ON DELETE CASCADE
);

