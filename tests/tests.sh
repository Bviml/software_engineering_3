#!/usr/bin/env bash
set -euo pipefail

BASE_URL="${BASE_URL:-http://localhost:8080}"
RUN_ID="${RUN_ID:-$(date +%s)}"
LOGIN="alex_${RUN_ID}"
EXERCISE_NAME="Running ${RUN_ID}"

echo "register"
REGISTER_RESPONSE="$(curl -sS -X POST "$BASE_URL/api/v1/auth/register" \
  -H 'Content-Type: application/json' \
  -d "{\"login\":\"$LOGIN\",\"first_name\":\"Alex\",\"last_name\":\"Stone\",\"email\":\"$LOGIN@example.test\",\"password\":\"secret\"}")"
TOKEN="$(printf '%s' "$REGISTER_RESPONSE" | sed -n 's/.*"token":"\([^"]*\)".*/\1/p')"
USER_ID="$(printf '%s' "$REGISTER_RESPONSE" | sed -n 's/.*"id":\([0-9]*\).*/\1/p')"
test -n "$TOKEN"
test -n "$USER_ID"

echo "create exercise"
EXERCISE_RESPONSE="$(curl -sS -X POST "$BASE_URL/api/v1/exercises" \
  -H 'Content-Type: application/json' \
  -d "{\"name\":\"$EXERCISE_NAME\",\"muscle_group\":\"legs\",\"calories_per_hour\":600}")"
EXERCISE_ID="$(printf '%s' "$EXERCISE_RESPONSE" | sed -n 's/.*"id":\([0-9]*\).*/\1/p')"
test -n "$EXERCISE_ID"

echo "create workout"
WORKOUT_RESPONSE="$(curl -sS -X POST "$BASE_URL/api/v1/workouts" \
  -H "Authorization: Bearer $TOKEN" \
  -H 'Content-Type: application/json' \
  -d "{\"user_id\":$USER_ID,\"title\":\"Morning cardio\",\"started_at\":\"2026-05-24T08:00:00Z\",\"notes\":\"easy\"}")"
WORKOUT_ID="$(printf '%s' "$WORKOUT_RESPONSE" | sed -n 's/.*"id":\([0-9]*\).*/\1/p')"
test -n "$WORKOUT_ID"

echo "add exercise"
curl -sS -X POST "$BASE_URL/api/v1/workouts/$WORKOUT_ID/exercises" \
  -H "Authorization: Bearer $TOKEN" \
  -H 'Content-Type: application/json' \
  -d "{\"exercise_id\":$EXERCISE_ID,\"duration_minutes\":30,\"sets\":0,\"reps\":0,\"weight_kg\":0,\"distance_km\":5}" >/dev/null

echo "stats"
curl -sS "$BASE_URL/api/v1/users/$USER_ID/workout-stats?date_from=2026-05-01&date_to=2026-05-31" \
  -H "Authorization: Bearer $TOKEN" | grep -q '"total_duration_minutes":30'

echo "401 check"
STATUS="$(curl -sS -o /dev/null -w '%{http_code}' "$BASE_URL/api/v1/users/$USER_ID/workouts")"
test "$STATUS" = "401"

echo "ok"
