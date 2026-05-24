-- create user
INSERT INTO users(login, first_name, last_name, email, password_hash)
VALUES ($1, $2, $3, $4, $5)
RETURNING id, login, first_name, last_name, email, created_at, updated_at;

-- find user by login
SELECT id, login, first_name, last_name, email, created_at, updated_at
FROM users
WHERE login = $1;

-- search user by first_name/last_name mask
SELECT id, login, first_name, last_name, email, created_at, updated_at
FROM users
WHERE first_name ILIKE '%' || $1 || '%'
  AND last_name ILIKE '%' || $2 || '%'
ORDER BY id;

-- create exercise
INSERT INTO exercises(name, muscle_group, calories_per_hour)
VALUES ($1, $2, $3)
RETURNING id, name, muscle_group, calories_per_hour, created_at, updated_at;

-- list exercises
SELECT id, name, muscle_group, calories_per_hour, created_at, updated_at
FROM exercises
ORDER BY id;

-- create workout
INSERT INTO workouts(user_id, title, started_at, notes)
VALUES ($1, $2, $3::timestamptz, $4)
RETURNING id, user_id, title, started_at, notes, created_at, updated_at;

-- add exercise to workout
INSERT INTO workout_exercises(
    workout_id, exercise_id, exercise_name, duration_minutes, sets, reps,
    weight_kg, distance_km, calories
)
SELECT $1, e.id, e.name, $3, $4, $5, $6, $7, (e.calories_per_hour * $3 / 60)
FROM exercises e
WHERE e.id = $2
RETURNING id, workout_id, exercise_id, exercise_name, duration_minutes, sets, reps,
          weight_kg, distance_km, calories;

-- workout history by user
SELECT w.id, w.user_id, w.title, w.started_at, w.notes,
       we.exercise_id, we.exercise_name, we.duration_minutes, we.sets, we.reps,
       we.weight_kg, we.distance_km, we.calories
FROM workouts w
LEFT JOIN workout_exercises we ON we.workout_id = w.id
WHERE w.user_id = $1
ORDER BY w.started_at, we.id;

-- workout statistics for period
SELECT COUNT(DISTINCT w.id)::int AS workouts_count,
       COUNT(we.id)::int AS exercises_count,
       COALESCE(SUM(we.duration_minutes), 0)::int AS total_duration_minutes,
       COALESCE(SUM(we.sets), 0)::int AS total_sets,
       COALESCE(SUM(we.reps), 0)::int AS total_reps,
       COALESCE(SUM(we.weight_kg), 0)::numeric(10,2) AS total_weight_kg,
       COALESCE(SUM(we.distance_km), 0)::numeric(10,2) AS total_distance_km,
       COALESCE(SUM(we.calories), 0)::int AS total_calories
FROM workouts w
LEFT JOIN workout_exercises we ON we.workout_id = w.id
WHERE w.user_id = $1
  AND w.started_at::date BETWEEN $2::date AND $3::date;

