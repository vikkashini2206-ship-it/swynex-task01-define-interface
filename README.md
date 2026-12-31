# Swynex Technologies — Embedded Systems Internship: Task 01 (Define Interfaces)

Simulated sensor monitor interface specification and C validation workflow (synthetic practice data only; no credentials or personal data).

## Virtual Sensor Interface & Units

| Field | Type | Unit / Format | Notes |
| :--- | :--- | :--- | :--- |
| `sample_id` | string | ID text | Example: `SAMPLE-0001` |
| `timestamp` | string | ISO-8601 UTC | Example: `2026-01-01T08:00:00Z` |
| `sensor` | enum / string | `V`, `A`, `degC` | `voltage` (V), `current` (A), `temperature` (degC) |
| `value` | number | Matches `sensor` unit | Must be non-negative and present |
| `threshold` | number | Matches `sensor` unit | Must be greater than `0` |
| `status` | string | State label | Example: `open`, `pending`, `closed` |

Missing required fields are rejected rather than silently replaced.

## Project Structure

- `src/sensor_validator.c` — C implementation of the interface struct, unit mapping, and validation checks
- `data/` — Original synthetic inputs (`practice-data.csv`, `mock-input.json`, `data-dictionary (1).csv`)
- `validation/validation-template.csv` — Recorded validation cases and evidence references
- `outputs/` — Saved validation text logs
- `Evidence/` — Output screenshots and test logs

## How to Build & Run

### Local (GCC via MSYS2 UCRT64 on Windows)

```powershell
gcc -Wall -Wextra -std=c11 src\sensor_validator.c -o sensor_validator.exe
.\sensor_validator.exe | Tee-Object -FilePath outputs\validation_output.txt