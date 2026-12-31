# Sensor Interface Specification (Synthetic Mock)

- Source dataset: `data/mock-input.json` (labeled synthetic mock input)
- Fields: `sample_id`, `timestamp`, `sensor`, `value`, `threshold`, `status`
- Sensors & assumed units: `voltage` (V), `current` (A), `temperature` (°C) — raw JSON has no `unit` field
- Allowed status values: `open`, `pending`, `closed`
- Assumptions & limitations: threshold comparisons assume matching units; status semantics are not defined in the mock data.