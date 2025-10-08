CREATE TABLE slots (
  slot_id INTEGER PRIMARY KEY AUTOINCREMENT,
  slot_label TEXT,
  slot_type TEXT,
  is_occupied INTEGER DEFAULT 0
);

CREATE TABLE vehicles (
  vehicle_id INTEGER PRIMARY KEY AUTOINCREMENT,
  plate TEXT,
  arrival_time INTEGER,
  expected_duration INTEGER,
  priority INTEGER
);

CREATE TABLE reservations (
  res_id INTEGER PRIMARY KEY AUTOINCREMENT,
  vehicle_id INTEGER,
  slot_id INTEGER,
  start_time INTEGER,
  end_time INTEGER,
  FOREIGN KEY(vehicle_id) REFERENCES vehicles(vehicle_id),
  FOREIGN KEY(slot_id) REFERENCES slots(slot_id)
);

INSERT INTO vehicles (plate, arrival_time, expected_duration, priority)
VALUES
('KA01AB1234', 0, 4, 2),
('MH09XY8765', 1, 3, 1),
('DL05ZZ9999', 2, 2, 3);
.exit

CREATE TABLE IF NOT EXISTS results (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    vehicle_id INTEGER,
    algorithm TEXT,
    start_time INTEGER,
    finish_time INTEGER,
    wait_time INTEGER,
    turnaround_time INTEGER,
    FOREIGN KEY (vehicle_id) REFERENCES vehicles(id)
);
