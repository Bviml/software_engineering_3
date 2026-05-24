INSERT INTO users(login, first_name, last_name, email, password_hash) VALUES
('alice', 'Alice', 'Stone', 'alice@example.test', 'seed'),
('bob', 'Bob', 'River', 'bob@example.test', 'seed'),
('carol', 'Carol', 'Hill', 'carol@example.test', 'seed'),
('dave', 'Dave', 'Brooks', 'dave@example.test', 'seed'),
('eva', 'Eva', 'Ford', 'eva@example.test', 'seed'),
('frank', 'Frank', 'Miller', 'frank@example.test', 'seed'),
('gina', 'Gina', 'Clark', 'gina@example.test', 'seed'),
('henry', 'Henry', 'Young', 'henry@example.test', 'seed'),
('irina', 'Irina', 'Petrova', 'irina@example.test', 'seed'),
('jack', 'Jack', 'Smith', 'jack@example.test', 'seed')
ON CONFLICT (login) DO NOTHING;

INSERT INTO exercises(name, muscle_group, calories_per_hour) VALUES
('Running', 'legs', 600),
('Cycling', 'legs', 520),
('Swimming', 'full body', 700),
('Push ups', 'chest', 360),
('Pull ups', 'back', 420),
('Squats', 'legs', 430),
('Deadlift', 'back', 480),
('Bench press', 'chest', 400),
('Yoga', 'mobility', 220),
('Rowing', 'full body', 650);

INSERT INTO workouts(user_id, title, started_at, notes) VALUES
(1, 'Morning run', '2026-05-01T07:00:00Z', 'park'),
(1, 'Strength A', '2026-05-03T18:30:00Z', 'gym'),
(2, 'Bike commute', '2026-05-04T08:00:00Z', 'work'),
(3, 'Pool session', '2026-05-05T19:00:00Z', 'easy'),
(4, 'Upper body', '2026-05-06T18:00:00Z', ''),
(5, 'Leg day', '2026-05-07T17:30:00Z', ''),
(6, 'Yoga recovery', '2026-05-08T09:30:00Z', ''),
(7, 'Rowing intervals', '2026-05-09T07:20:00Z', ''),
(8, 'Pull workout', '2026-05-10T20:00:00Z', ''),
(9, 'Full body', '2026-05-11T18:15:00Z', '');

INSERT INTO workout_exercises(workout_id, exercise_id, exercise_name, duration_minutes, sets, reps, weight_kg, distance_km, calories) VALUES
(1, 1, 'Running', 40, 0, 0, 0, 7.5, 400),
(2, 4, 'Push ups', 15, 4, 12, 0, 0, 90),
(2, 6, 'Squats', 20, 5, 10, 40, 0, 143),
(3, 2, 'Cycling', 35, 0, 0, 0, 12, 303),
(4, 3, 'Swimming', 45, 0, 0, 0, 1.2, 525),
(5, 8, 'Bench press', 30, 5, 8, 60, 0, 200),
(6, 6, 'Squats', 35, 5, 8, 55, 0, 250),
(7, 9, 'Yoga', 50, 0, 0, 0, 0, 183),
(8, 10, 'Rowing', 30, 0, 0, 0, 6, 325),
(9, 5, 'Pull ups', 20, 5, 6, 0, 0, 140),
(10, 7, 'Deadlift', 25, 5, 5, 90, 0, 200);

